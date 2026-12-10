// snapshot.cpp - real-state snapshots at the sim step (see snapshot.h).
//
// The sim thread only copies: registers, FNSAVE, the stack window, the image pages that differ
// from the base and, on heap steps, every private read-write region. The copies go into one
// VirtualAlloc'd block per snapshot (so a later heap walk can tell them apart from the game's
// memory and leave them out); the writer thread compresses them (capz::zlib, hook/src/capture.h)
// and writes the file in the shared capture format.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include <algorithm>
#include <deque>
#include <string>
#include <vector>
#include "capture.h"
#include "measure.h"
#include "snapshot.h"

namespace {

const uint32_t PAGE = 0x1000;
const uint32_t STEP_COUNTER = 0x63b830;   // GP4's step counter, recorded in each header
const uint32_t HEAP_CHUNK = 0x8000;       // capz::zlib compresses at most 32 KB per stream
const uint32_t HEAP_REGION_MAX = 64u << 20;

snap::LogFn g_log = nullptr;
bool g_on = false;
std::string g_dir;                        // <hook dir>\captures\<session>
uint32_t g_lo = 0, g_hi = 0;              // writable image: first writable section .. image end
std::vector<uint8_t> g_readable;          // per image page: readable without a fault or a guard hit
uint8_t* g_base = nullptr;                // the writable image at the first snapshot
unsigned g_first = 200, g_every = 0, g_max = 2000, g_heap_every = 0;
std::vector<unsigned long> g_heap_ticks;
unsigned g_taken = 0, g_dropped = 0, g_heap_taken = 0, g_heap_skipped = 0;
volatile LONG g_written = 0;
std::vector<uint32_t> g_funcs;            // every function snapshotted so far (session.json)
unsigned long g_base_tick = 0;

struct Chunk {
    uint32_t va, len;                     // heap records: bit 0 of va = XOR against the heap base
    const uint8_t* raw;
};
enum Kind { kRaw, kBase, kCap };
struct Job {
    Kind kind = kRaw;
    std::string path;
    std::vector<uint8_t> head;            // kRaw: the file; kCap: header .. stack window
    std::vector<uint8_t> tail;            // kCap (format 2): heap base number + region list
    std::vector<Chunk> pages, heap;       // raw copies inside `block`
    std::string heap_base_path;           // kCap: write `heap` as this heap base file instead
    bool keep_block = false;              // the block is the in-process heap base: not freed
    uint8_t* block = nullptr;
    size_t block_size = 0;
};

// Format 2 heap (2026-12-10): the first heap snapshot, and any later one where more than
// heap_rebase percent of the heap pages changed, writes every heap page to heap_base_<k>.bin
// and keeps an in-process copy; the other heap snapshots store only the pages that differ from
// that copy, XORed against it (mostly zeros, so they compress well), plus the list of regions
// present. So every snapshot can afford the whole heap (t1r2 lost it: max ran out before the
// first heap_every step, and 0x004362cd replayed with no heap at all).
bool g_heap_delta = true;                 // [snapshot] heap_delta=0: every heap snapshot is a base
unsigned g_heap_rebase_pct = 50;
uint32_t g_hb_index = 0;                  // current heap base file (0: none yet)
std::vector<uint32_t> g_hb_va;            // its pages (ascending), byte copies in g_hb_block
uint8_t* g_hb_block = nullptr;            // inside g_hb_owner, the rebase snapshot's block
uint8_t* g_hb_owner = nullptr;
size_t g_last_heap_bytes = 0;             // the last heap snapshot's copy size: the room estimate
unsigned g_page_faults = 0, g_faults_logged = 0, g_rebases = 0;
volatile DWORD g_copy_tid = 0;            // the thread copying game memory (its faults are expected)
unsigned g_min_free_mb = 0;               // [snapshot] min_free_mb: no snapshot below this much free disk
DWORD g_disk_checked = 0;
bool g_disk_low = false;


CRITICAL_SECTION g_lock;
HANDLE g_wake = nullptr;
std::deque<Job> g_jobs;
size_t g_queued = 0;                      // bytes of raw copies waiting for the writer
const size_t kQueueLimit = 192u << 20;   // was 384 MB: see Out (GP4 has a 2 GB address space)
std::vector<uintptr_t> g_ours;            // allocation bases of our own blocks (under g_lock)

#define LOG(...) do { if (g_log) g_log(__VA_ARGS__); } while (0)

// Free address space of this 32-bit process. Below min_vm_mb (+ what a snapshot would copy) the
// snapshot - or its heap - is skipped: the game's own allocations must never fail because of us.
unsigned g_min_vm_mb = 600;
unsigned g_vm_skipped = 0;
size_t avail_vm() {
    MEMORYSTATUSEX ms = {sizeof ms};
    return GlobalMemoryStatusEx(&ms) ? (size_t)ms.ullAvailVirtual : 0;
}
bool vm_room(size_t bytes) { return avail_vm() >= bytes + ((size_t)g_min_vm_mb << 20); }

// Checked at most once a second; once low, snapshots stop for the rest of the session.
bool disk_low() {
    if (!g_min_free_mb || g_disk_low) return g_disk_low;
    DWORD now = GetTickCount();
    if (g_disk_checked && now - g_disk_checked < 1000) return false;
    g_disk_checked = now;
    ULARGE_INTEGER avail;
    if (GetDiskFreeSpaceExA(g_dir.c_str(), &avail, nullptr, nullptr) && avail.QuadPart / (1024 * 1024) < g_min_free_mb) {
        g_disk_low = true;
        LOG("snapshot: free disk %llu MB is below min_free_mb=%u: no more snapshots this session\n",
            avail.QuadPart / (1024 * 1024), g_min_free_mb);
    }
    return g_disk_low;
}

void put32(std::vector<uint8_t>& v, uint32_t x) { v.insert(v.end(), (uint8_t*)&x, (uint8_t*)&x + 4); }
void put64(std::vector<uint8_t>& v, uint64_t x) { v.insert(v.end(), (uint8_t*)&x, (uint8_t*)&x + 8); }

uint8_t* alloc_block(size_t n) {
    uint8_t* p = (uint8_t*)VirtualAlloc(nullptr, n ? n : 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (p) {
        EnterCriticalSection(&g_lock);
        g_ours.push_back((uintptr_t)p);
        LeaveCriticalSection(&g_lock);
    }
    return p;
}

// Released under g_lock: a heap walk that holds the lock never lists one of our blocks as the
// game's and then finds it gone while copying.
void free_block(uint8_t* p) {
    if (!p) return;
    EnterCriticalSection(&g_lock);
    g_ours.erase(std::remove(g_ours.begin(), g_ours.end(), (uintptr_t)p), g_ours.end());
    VirtualFree(p, 0, MEM_RELEASE);
    LeaveCriticalSection(&g_lock);
}

// Page-sized compare and copy of game memory that may be released, or turn unreadable, under us.
// The faults these catch were the "handled faults in the snapshot writer" of t1r1/t1r2: a whole
// region was copied in one memcpy and one bad page lost the region. Now only that page is lost.
int page_cmp(const void* game, const void* mine) {
    __try {
        return memcmp(game, mine, PAGE) != 0 ? 1 : 0;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER
                                                                  : EXCEPTION_CONTINUE_SEARCH) {
        return -1;
    }
}

bool page_copy(void* dst, const void* src) {
    __try {
        memcpy(dst, src, PAGE);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER
                                                                  : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}

// The first few unreadable pages are logged with what VirtualQuery says about them now.
void note_fault(uint32_t va) {
    ++g_page_faults;
    if (g_faults_logged >= 8) return;
    ++g_faults_logged;
    MEMORY_BASIC_INFORMATION mb = {};
    VirtualQuery((const void*)(uintptr_t)va, &mb, sizeof mb);
    LOG("snapshot: unreadable heap page %08x (region %08x+%lx state %lx protect %lx type %lx alloc %08x/%lx)\n", va,
        (uint32_t)(uintptr_t)mb.BaseAddress, (unsigned long)mb.RegionSize, mb.State, mb.Protect, mb.Type,
        (uint32_t)(uintptr_t)mb.AllocationBase, mb.AllocationProtect);
}

const uint8_t* hb_find(uint32_t va) {
    auto it = std::lower_bound(g_hb_va.begin(), g_hb_va.end(), va);
    if (it == g_hb_va.end() || *it != va) return nullptr;
    return g_hb_block + (size_t)(it - g_hb_va.begin()) * PAGE;
}

bool is_ours(uintptr_t allocation_base) {
    EnterCriticalSection(&g_lock);
    bool hit = std::find(g_ours.begin(), g_ours.end(), allocation_base) != g_ours.end();
    LeaveCriticalSection(&g_lock);
    return hit;
}

// The writer never touches the game's heap: a file is assembled in one of our own blocks (left out
// of every heap walk) and written with WriteFile, not a CRT FILE. In t1r1/t1r2 the writer's
// std::vector and stdio buffers lived in the process heap, and freeing them decommitted heap pages
// the sim thread was copying at that moment: the handled faults at eip 0x66897620 (memcpy in the
// DLL). The hook harness reproduced it (63 unreadable pages, all MEM_RESERVE by then).
// Files are streamed through one fixed 1 MB buffer of our own (run c1b, 2026-12-10: building
// whole files in memory - up to two heap-sized buffers per rebase - helped exhaust GP4's 2 GB
// address space and the game's own allocations failed).
const size_t kOutBuf = 1u << 20;
uint8_t* g_outbuf = nullptr;              // the writer thread's (and, at exit, shutdown's) buffer

struct Out {
    HANDLE h = INVALID_HANDLE_VALUE;
    size_t n = 0;
    bool ok = false;
    bool open(const std::string& path) {
        h = CreateFileA(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        n = 0;
        ok = h != INVALID_HANDLE_VALUE && g_outbuf;
        return ok;
    }
    void flush() {
        DWORD k = 0;
        if (ok && n) ok = WriteFile(h, g_outbuf, (DWORD)n, &k, nullptr) && k == n;
        n = 0;
    }
    void room(size_t k) { if (n + k > kOutBuf) flush(); }
    void put(const void* s, size_t k) {
        if (k > kOutBuf / 2) {                 // large: straight through
            flush();
            DWORD w = 0;
            if (ok) ok = WriteFile(h, s, (DWORD)k, &w, nullptr) && w == k;
            return;
        }
        room(k);
        memcpy(g_outbuf + n, s, k);
        n += k;
    }
    void put32(uint32_t x) { put(&x, 4); }
    bool close() {
        flush();
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
        h = INVALID_HANDLE_VALUE;
        return ok;
    }
};

// {u32 va, [u32 raw_len,] u32 comp_len, zlib}
void put_zlib(Out& out, const Chunk& c, bool with_raw_len) {
    size_t cap = capz::stored_size(c.len);
    out.room(12 + cap);
    out.put32(c.va);
    if (with_raw_len) out.put32(c.len);
    size_t at = out.n;
    out.put32(0);
    size_t n = capz::zlib(c.raw, c.len, g_outbuf + out.n, cap);
    out.n += n;
    uint32_t n32 = (uint32_t)n;
    memcpy(g_outbuf + at, &n32, 4);
}

volatile LONG g_base_writing = 0;         // the current heap base's file is still being written

void write_job(Job& j) {
    bool rebase = !j.heap_base_path.empty();
    if (rebase) {
        // a rebase: the heap pages become heap_base_<k>.bin, {va, raw_len, comp_len, zlib}
        Out base;
        if (base.open(j.heap_base_path)) for (const Chunk& c : j.heap) put_zlib(base, c, true);
        if (!base.close()) LOG("snapshot: cannot write %s\n", j.heap_base_path.c_str());
        InterlockedExchange(&g_base_writing, 0);
    }
    Out file;
    if (file.open(j.path)) {
        if (j.kind == kRaw) {
            file.put(j.head.data(), j.head.size());
        } else if (j.kind == kBase) {
            for (const Chunk& c : j.pages) put_zlib(file, c, true);
        } else {
            file.put(j.head.data(), j.head.size());
            file.put32((uint32_t)j.pages.size());
            for (const Chunk& c : j.pages) put_zlib(file, c, false);
            if (rebase) {
                file.put32(0);
            } else {
                file.put32((uint32_t)j.heap.size());
                for (const Chunk& c : j.heap) put_zlib(file, c, false);
            }
            file.put(j.tail.data(), j.tail.size());
        }
    }
    if (file.close()) InterlockedIncrement(&g_written);
    else LOG("snapshot: cannot write %s\n", j.path.c_str());
    if (!j.keep_block) free_block(j.block);    // a rebase's block lives on as the heap base
    j.block = nullptr;
}

// A finished job's CRT-heap memory (its vectors and strings) is released under g_lock, never
// while the sim thread walks and copies the heap.
void release_job(Job& j) {
    EnterCriticalSection(&g_lock);
    j = Job();                                 // the old buffers are freed here, under the lock
    LeaveCriticalSection(&g_lock);
}

// force: a heap rebase is never dropped (later snapshots refer to its base file).
bool enqueue(Job&& j, bool force = false) {
    EnterCriticalSection(&g_lock);
    if (!force && g_queued + j.block_size > kQueueLimit) {
        ++g_dropped;
        LeaveCriticalSection(&g_lock);
        free_block(j.block);
        return false;
    }
    g_queued += j.block_size;
    g_jobs.push_back(std::move(j));
    LeaveCriticalSection(&g_lock);
    SetEvent(g_wake);
    return true;
}

bool pop_job(Job& j) {
    EnterCriticalSection(&g_lock);
    bool have = !g_jobs.empty();
    if (have) {
        j = std::move(g_jobs.front());
        g_jobs.pop_front();
        g_queued -= j.block_size;
    }
    LeaveCriticalSection(&g_lock);
    return have;
}

DWORD WINAPI writer_thread(void*) {
    for (;;) {
        WaitForSingleObject(g_wake, 500);
        Job j;
        while (pop_job(j)) {
            write_job(j);
            release_job(j);
        }
    }
}

// First writable section of the main module .. the end of the image ([0x601000, 0xb52000) for
// GP4.exe): everything GP4 can write at a fixed address.
bool image_range(uint32_t& lo, uint32_t& hi) {
    const uint8_t* base = (const uint8_t*)GetModuleHandleA(nullptr);
    const IMAGE_NT_HEADERS32* nt = (const IMAGE_NT_HEADERS32*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
    const IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s)
        if (s->Characteristics & IMAGE_SCN_MEM_WRITE) {
            lo = (uint32_t)(uintptr_t)base + s->VirtualAddress;
            hi = (uint32_t)(uintptr_t)base + nt->OptionalHeader.SizeOfImage;
            return true;
        }
    return false;
}

bool readable(const MEMORY_BASIC_INFORMATION& mb) {
    DWORD p = mb.Protect & 0xff;
    return mb.State == MEM_COMMIT && !(mb.Protect & PAGE_GUARD) && p != PAGE_NOACCESS && p != 0;
}

// Readable now and not a guard page (the stxt guard of [measure] would report our read).
void map_readable() {
    uint32_t n = (g_hi - g_lo) / PAGE;
    g_readable.assign(n, 0);
    for (uint32_t k = 0; k < n; ++k) {
        MEMORY_BASIC_INFORMATION mb;
        if (VirtualQuery((const void*)(uintptr_t)(g_lo + k * PAGE), &mb, sizeof mb)) g_readable[k] = readable(mb) ? 1 : 0;
    }
}

// Rewritten whenever a new function is snapshotted, so the list is complete at any time.
void write_session(unsigned long tick) {
    std::string funcs;
    for (uint32_t f : g_funcs) {
        char one[16];
        snprintf(one, sizeof one, "%s\"0x%08x\"", funcs.empty() ? "" : ", ", f);
        funcs += one;
    }
    char head[256], tail[1024];
    SYSTEMTIME t;
    GetLocalTime(&t);
    snprintf(head, sizeof head, "{\n \"exe_sha256\": \"%s\",\n \"created\": \"%04u-%02u-%02uT%02u:%02u:%02u\",\n"
             " \"functions\": [", m0::exe_file_sha256().c_str(), t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute,
             t.wSecond);
    snprintf(tail, sizeof tail,
             "],\n \"base\": \"base.bin\",\n \"range\": [\"0x%08x\", \"0x%08x\"],\n \"stack_max\": 4096,\n"
             " \"format\": 2,\n \"heap_base\": \"heap_base_<k>.bin\",\n"
             " \"notes\": \"gp4hook snapshots at the sim step entry (telemetry call site) and at the "
             "[snapshot_sites] calls; base taken at step %lu (0: at a site call); heap (private read-write "
             "regions, <= 64 MB each) on heap snapshots: changed pages XORed against heap_base_<k>.bin "
             "plus the region list\"\n}\n", g_lo, g_hi, tick);
    std::string text = std::string(head) + funcs + tail;    // any number of functions
    Job j;
    j.kind = kRaw;
    j.path = g_dir + "\\session.json";
    j.head.assign(text.begin(), text.end());
    enqueue(std::move(j));
}

void take_base(unsigned long tick) {
    uint32_t n = (g_hi - g_lo) / PAGE;
    g_base = alloc_block((size_t)n * PAGE);
    Job j;
    j.kind = kBase;
    j.path = g_dir + "\\base.bin";
    j.block_size = (size_t)n * PAGE;
    j.block = alloc_block(j.block_size);
    if (!g_base || !j.block) {
        LOG("snapshot: out of memory for the base\n");
        g_on = false;
        return;
    }
    for (uint32_t k = 0; k < n; ++k) {
        uint32_t va = g_lo + k * PAGE;
        uint8_t* dst = j.block + (size_t)k * PAGE;
        if (g_readable[k]) memcpy(dst, (const void*)(uintptr_t)va, PAGE);
        else memset(dst, 0, PAGE);
        memcpy(g_base + (size_t)k * PAGE, dst, PAGE);
        j.pages.push_back(Chunk{va, PAGE, dst});
    }
    write_session(tick);
    enqueue(std::move(j));
}

void note_func(uint32_t func) {
    if (std::find(g_funcs.begin(), g_funcs.end(), func) != g_funcs.end()) return;
    g_funcs.push_back(func);
    if (g_base) write_session(g_base_tick);
}

bool queue_has_room(size_t bytes) {
    EnterCriticalSection(&g_lock);
    bool room = g_queued + bytes <= kQueueLimit;
    LeaveCriticalSection(&g_lock);
    return room;
}

bool heap_step(unsigned long tick) {
    if (std::find(g_heap_ticks.begin(), g_heap_ticks.end(), tick) != g_heap_ticks.end()) return true;
    return g_heap_every && tick % g_heap_every == 0;
}

struct Region {
    uint32_t va, size;
};

// The game's private read-write memory (heaps, VirtualAlloc'd buffers, stacks), without our
// own blocks, the image and anything write-combined, uncached or larger than 64 MB.
std::vector<Region> heap_regions() {
    std::vector<Region> out;
    for (uintptr_t a = 0x10000; a < 0x7fff0000;) {
        MEMORY_BASIC_INFORMATION mb;
        if (!VirtualQuery((const void*)a, &mb, sizeof mb)) break;
        uintptr_t base = (uintptr_t)mb.BaseAddress, size = mb.RegionSize;
        bool ok = mb.State == MEM_COMMIT && mb.Type == MEM_PRIVATE && (mb.Protect & 0xff) == PAGE_READWRITE &&
                  !(mb.Protect & (PAGE_GUARD | PAGE_NOCACHE | PAGE_WRITECOMBINE)) && size <= HEAP_REGION_MAX &&
                  !(base >= g_lo && base < g_hi) && !is_ours((uintptr_t)mb.AllocationBase);
        if (ok) out.push_back(Region{(uint32_t)base, (uint32_t)size});
        a = base + size;
    }
    return out;
}

void parse_ticks(const char* ini) {
    char buf[512];
    GetPrivateProfileStringA("snapshot", "heap_ticks", "", buf, sizeof buf, ini);
    for (char* p = buf; *p;) {
        char* end;
        unsigned long v = strtoul(p, &end, 0);
        if (end == p) { ++p; continue; }
        g_heap_ticks.push_back(v);
        p = end;
    }
}

// One snapshot of the state right before `func` runs (snap::before_step describes `frame`).
void take(const uint32_t* frame, uint32_t func, uint32_t ret, unsigned long tick, bool heap, bool wait) {
    if (!vm_room(g_base ? 0 : (size_t)(g_hi - g_lo) * 2)) {   // not even the image pages fit safely
        ++g_vm_skipped;
        return;
    }
    // x87 first, before any C code could touch the FPU: FNSAVE re-initialises it, FRSTOR puts
    // the entry state back exactly.
    uint8_t fpu[108];
    __asm {
        lea eax, fpu
        fnsave [eax]
        frstor [eax]
    }
    uint32_t mxcsr = _mm_getcsr();
    LARGE_INTEGER qpc;
    QueryPerformanceCounter(&qpc);
    if (!g_base) {
        g_funcs.push_back(func);
        g_base_tick = tick;
        map_readable();
        take_base(tick);
        if (!g_on) return;
    } else {
        note_func(func);
    }
    // the callee's view: esp points at the return address the original call pushed
    const uint32_t eflags = frame[0], edi = frame[1], esi = frame[2], ebp = frame[3], caller_esp = frame[4],
                   ebx = frame[5], edx = frame[6], ecx = frame[7], eax = frame[8];
    const uint32_t esp = caller_esp - 4;
    const uint32_t top = (uint32_t)(uintptr_t)((NT_TIB*)NtCurrentTeb())->StackBase;
    uint32_t n = top > esp ? top - esp : 0;
    if (n > 4096) n = 4096;
    uint32_t step = 0;
    if (STEP_COUNTER >= g_lo && STEP_COUNTER + 4 <= g_hi && g_readable[(STEP_COUNTER - g_lo) / PAGE])
        step = *(const uint32_t*)(uintptr_t)STEP_COUNTER;

    Job j;
    j.kind = kCap;
    char name[64];
    snprintf(name, sizeof name, "\\%08x_%06u.cap", func, g_taken);
    j.path = g_dir + name;
    std::vector<uint8_t>& h = j.head;
    h.reserve(256 + n);
    h.insert(h.end(), {'G', 'P', '4', 'C'});
    put32(h, 2);                                     // version (2: heap base + region list)
    put32(h, func);
    put32(h, g_taken);                               // seq
    put32(h, GetCurrentThreadId());
    put32(h, step);
    put64(h, (uint64_t)qpc.QuadPart);
    for (uint32_t r : {eax, ecx, edx, ebx, esp, ebp, esi, edi, eflags}) put32(h, r);
    h.insert(h.end(), fpu, fpu + sizeof fpu);
    put32(h, mxcsr);
    put32(h, n);
    size_t at = h.size();
    h.insert(h.end(), (const uint8_t*)(uintptr_t)esp, (const uint8_t*)(uintptr_t)esp + n);
    if (n >= 4) memcpy(&h[at], &ret, 4);             // the original return address, not our stub's

    // which image pages differ from the base, and the heap regions on heap steps
    std::vector<uint32_t> diff;
    for (uint32_t k = 0, total = (g_hi - g_lo) / PAGE; k < total; ++k) {
        if (!g_readable[k]) continue;
        uint32_t va = g_lo + k * PAGE;
        if (memcmp((const void*)(uintptr_t)va, g_base + (size_t)k * PAGE, PAGE) != 0) diff.push_back(va);
    }
    // Heap (format 2): plan which pages to copy, then copy them, under g_lock (our blocks are
    // released under it, see free_block). With wait, first wait for room for about as much as
    // the last heap snapshot took; without it, a full queue drops the heap and keeps the step.
    bool with_heap = heap;
    if (with_heap) {
        size_t est = g_last_heap_bytes + diff.size() * PAGE;
        for (unsigned k = 0; !queue_has_room(est); ++k) {
            if (!wait || k >= 1200) {
                with_heap = false;
                ++g_heap_skipped;
                break;
            }
            SetEvent(g_wake);
            Sleep(50);
        }
    }
    g_copy_tid = GetCurrentThreadId();
    EnterCriticalSection(&g_lock);
    std::vector<Region> regions;
    std::vector<uint32_t> copy;               // heap pages to copy
    bool rebase = false;
    std::vector<uint32_t> changed;
    if (with_heap) {
        // every container that grows below is sized first: a reallocation frees CRT-heap memory,
        // which can decommit pages of the heap being walked
        regions = heap_regions();
        size_t total = 0, pages = 0;
        for (const Region& r : regions) pages += r.size / PAGE;
        changed.reserve(pages);
        copy.reserve(pages);
        j.heap.reserve(pages);
        for (const Region& r : regions)
            for (uint32_t va = r.va; va < r.va + r.size; va += PAGE) {
                ++total;
                const uint8_t* b = g_heap_delta ? hb_find(va) : nullptr;
                if (b) {
                    int c = page_cmp((const void*)(uintptr_t)va, b);
                    if (c < 0) { note_fault(va); continue; }
                    if (c == 0) continue;
                }
                changed.push_back(va);
            }
        rebase = !g_heap_delta || !g_hb_index || changed.size() * 100 > total * g_heap_rebase_pct;
        if (rebase) {
            for (const Region& r : regions)
                for (uint32_t va = r.va; va < r.va + r.size; va += PAGE) copy.push_back(va);
        } else {
            copy.swap(changed);
        }
        if (!vm_room((copy.size() + diff.size()) * PAGE)) {   // the heap would squeeze the game: skip it
            copy.clear();
            regions.clear();
            with_heap = rebase = false;
            ++g_vm_skipped;
            ++g_heap_skipped;
        }
    }
    j.block_size = (diff.size() + copy.size()) * PAGE;
    j.block = alloc_block(j.block_size);
    if (!j.block) {
        LeaveCriticalSection(&g_lock);
        g_copy_tid = 0;
        ++g_dropped;
        return;
    }
    uint8_t* p = j.block;
    j.pages.reserve(diff.size());
    std::vector<uint32_t> copied;             // rebase: the pages that made it into the new base
    if (rebase) copied.reserve(copy.size());
    for (uint32_t va : diff) {
        memcpy(p, (const void*)(uintptr_t)va, PAGE);
        j.pages.push_back(Chunk{va, PAGE, p});
        p += PAGE;
    }
    for (uint32_t va : copy) {
        if (!page_copy(p, (const void*)(uintptr_t)va)) {
            note_fault(va);
            continue;                          // p stays: the next page reuses the slot
        }
        uint32_t tag = va;
        if (!rebase) {
            const uint8_t* b = hb_find(va);
            if (b) {                           // XOR against the base copy: mostly zeros
                uint32_t* d = (uint32_t*)p;
                const uint32_t* s = (const uint32_t*)b;
                for (unsigned k = 0; k < PAGE / 4; ++k) d[k] ^= s[k];
                tag = va | 1;
            }
        } else {
            copied.push_back(va);
        }
        // contiguous pages with the same tag share a record of up to 32 KB (one zlib stream)
        Chunk* last = j.heap.empty() ? nullptr : &j.heap.back();
        if (last && (last->va & 1) == (tag & 1) && (last->va & ~1u) + last->len == va &&
            last->raw + last->len == p && last->len + PAGE <= HEAP_CHUNK)
            last->len += PAGE;
        else
            j.heap.push_back(Chunk{tag, PAGE, p});
        p += PAGE;
    }
    LeaveCriticalSection(&g_lock);
    g_copy_tid = 0;
    if (with_heap) g_last_heap_bytes = copy.size() * PAGE;
    // The plan can find more than the estimate allowed for: a waiting snapshot waits for room here
    // too. A rebase is never dropped (enqueue force), so only a delta can still lose its heap.
    for (unsigned k = 0; wait && !rebase && !queue_has_room(j.block_size) && k < 1200; ++k) {
        SetEvent(g_wake);
        Sleep(50);
    }
    if (with_heap && !rebase && !queue_has_room(j.block_size)) {
        // still no room: keep the step, drop the heap - the image pages move to a block of their
        // own and the big one is released
        size_t image = j.pages.size() * PAGE;
        uint8_t* small = alloc_block(image);
        if (small) {
            for (size_t k = 0; k < j.pages.size(); ++k) {
                memcpy(small + k * PAGE, j.pages[k].raw, PAGE);
                j.pages[k].raw = small + k * PAGE;
            }
            free_block(j.block);
            j.block = small;
            j.block_size = image;
            j.heap.clear();
            regions.clear();
            with_heap = false;
            ++g_heap_skipped;
        }
    }
    if (with_heap && rebase) {
        // The job's own copy becomes the in-process base (no second copy): its heap pages sit in
        // `copied` order right after the image pages. The old base is released once the writer is
        // done with its file.
        for (unsigned k = 0; g_base_writing && k < 2400; ++k) {
            SetEvent(g_wake);
            Sleep(50);
        }
        free_block(g_hb_owner);
        g_hb_owner = j.block;
        g_hb_block = j.block + diff.size() * PAGE;
        g_hb_va.swap(copied);
        ++g_hb_index;
        ++g_rebases;
        char name[48];
        snprintf(name, sizeof name, "\\heap_base_%u.bin", g_hb_index);
        j.heap_base_path = g_dir + name;
        j.keep_block = true;
        InterlockedExchange(&g_base_writing, 1);
    }
    // format 2 trailer: heap base number (0: none) and the regions present
    put32(j.tail, with_heap ? g_hb_index : 0);
    put32(j.tail, with_heap ? (uint32_t)regions.size() : 0);
    if (with_heap)
        for (const Region& r : regions) { put32(j.tail, r.va); put32(j.tail, r.size); }
    if (with_heap) ++g_heap_taken;
    ++g_taken;
    enqueue(std::move(j), with_heap && rebase);
}

}  // namespace

namespace snap {

bool install(const char* dir, const char* ini, LogFn log) {
    g_log = log;
    if (GetPrivateProfileIntA("snapshot", "enabled", 0, ini) != 1) return false;
    char session[64];
    GetPrivateProfileStringA("snapshot", "session", "s1", session, sizeof session, ini);
    g_first = GetPrivateProfileIntA("snapshot", "first", 200, ini);
    g_every = GetPrivateProfileIntA("snapshot", "every", 0, ini);
    g_max = GetPrivateProfileIntA("snapshot", "max", 2000, ini);
    g_heap_every = GetPrivateProfileIntA("snapshot", "heap_every", 0, ini);
    g_heap_delta = GetPrivateProfileIntA("snapshot", "heap_delta", 1, ini) == 1;
    g_heap_rebase_pct = GetPrivateProfileIntA("snapshot", "heap_rebase", 50, ini);
    g_min_free_mb = GetPrivateProfileIntA("snapshot", "min_free_mb", 0, ini);
    g_min_vm_mb = GetPrivateProfileIntA("snapshot", "min_vm_mb", 600, ini);
    parse_ticks(ini);
    if (!image_range(g_lo, g_hi)) {
        LOG("snapshot: no writable section in the main module\n");
        return false;
    }
    std::string root = std::string(dir) + "\\captures";
    CreateDirectoryA(root.c_str(), nullptr);
    // A session directory from an earlier run is never mixed into: its .cap files belong to another
    // base.bin. Use <session>_2, _3, ... instead.
    g_dir = root + "\\" + session;
    for (int k = 2; GetFileAttributesA((g_dir + "\\session.json").c_str()) != INVALID_FILE_ATTRIBUTES && k < 1000; ++k) {
        char alt[96];
        snprintf(alt, sizeof alt, "%s_%d", session, k);
        g_dir = root + "\\" + alt;
    }
    CreateDirectoryA(g_dir.c_str(), nullptr);
    InitializeCriticalSection(&g_lock);
    g_wake = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    g_outbuf = alloc_block(kOutBuf);
    CreateThread(nullptr, 0, writer_thread, nullptr, 0, nullptr);
    g_on = true;
    LOG("snapshot: session %s range 0x%08x-0x%08x (%u pages) first=%u every=%u max=%u heap_ticks=%u heap_every=%u\n",
        g_dir.substr(g_dir.find_last_of('\\') + 1).c_str(), g_lo, g_hi, (g_hi - g_lo) / PAGE, g_first, g_every, g_max,
        (unsigned)g_heap_ticks.size(), g_heap_every);
    return true;
}

void before_step(const uint32_t* frame, uint32_t func, uint32_t ret, unsigned long tick) {
    if (!g_on || g_taken >= g_max || disk_low()) return;
    bool heap = heap_step(tick);
    if (!(heap || tick <= g_first || (g_every && tick % g_every == 0))) return;
    take(frame, func, ret, tick, heap, false);
}

void before_call(const uint32_t* frame, uint32_t func, uint32_t ret, bool heap, bool wait) {
    if (!g_on || g_taken >= g_max || disk_low()) return;
    take(frame, func, ret, 0, heap, wait);
}

bool copying() { return g_copy_tid && g_copy_tid == GetCurrentThreadId(); }

void shutdown() {
    if (!g_on) return;
    g_on = false;
    // At process exit the writer thread is gone: finish the queue here. It may have died
    // holding the lock, so only try it.
    if (TryEnterCriticalSection(&g_lock)) {
        std::deque<Job> left;
        left.swap(g_jobs);
        g_queued = 0;
        LeaveCriticalSection(&g_lock);
        for (Job& j : left) write_job(j);
    }
    LOG("snapshot-summary taken=%u written=%ld dropped=%u heap=%u heap_skipped=%u heap_bases=%u page_faults=%u "
        "vm_skipped=%u dir=%s\n", g_taken, g_written, g_dropped, g_heap_taken, g_heap_skipped, g_rebases, g_page_faults,
        g_vm_skipped,
        g_dir.c_str());
}

}  // namespace snap
