// gp4hook - in-game verification harness (tier T2), loaded as dinput8.dll from a
// COPY of the game (runtime/GP4, prepared by `gp4re runtime install`). The original
// install in Grand-Prix-4/ is never touched. It is a measurement tool: with every
// [hooks] entry at 0 the game runs its own code everywhere.
//
// What it does, driven by gp4hook.ini (written by gp4re):
//   [hooks]      0x00401d80=1     -> run the reconstruction instead of the original
//                                    (jmp patch; "regs" functions go through an adapter)
//   [coverage]   enabled=1        -> one-shot INT3 on every game function start; logs the
//                                    first hit of each to coverage.log, plus automatic
//                                    "--- event dinput|first-tick ---" phase lines.
//   [marks]      key=0x78         -> virtual key (default F9) that writes a phase marker
//                                    ("--- mark N ---" in coverage.log, `mark` column in
//                                    telemetry.csv) so boot/menu/session/race can be told
//                                    apart (gp4re runtime coverage-import, tools/m0_report.py)
//   [telemetry]  entry=0x4362cd   -> wraps one function's entry (Sim_Step) with a stub that
//                                    calls it - the reconstruction when [hooks] replaces it,
//                                    else the original through a trampoline - and then
//                                    samples one row into telemetry.csv. It fires whoever
//                                    calls the function, the original caller or a
//                                    reconstruction of it (the old tap, callsite=0x40f960
//                                    inside Sim_Tick 0x40f943, went silent when Sim_Tick was
//                                    hooked). callsite=0x... (a `call rel32`) still works:
//                                    tick (row number = calls through the site, from 1),
//                                    ms, qpc_us, tid, fpucw, fpusw, mxcsr, mark, [watch]...
//   [snapshot]   enabled=1 ...    -> entry-state snapshots of the telemetry call's target
//                                    (snapshot.h), for the oracle's replay of real states
//   [snapshot_sites] 0x...=first=1 max=4 heap=4 wait=1  -> the same at more `call rel32` sites
//   [watch]      name=f32@0x6a1234 or name=f64@[0x6a1234]+0x2c  (pointer deref then offset)
//                types: i8 u8 i16 u16 i32 u32 x8 x16 x32 (hex) f32 f64
//   [determinism] pin_seed=1 seed=game|0x...  -> pin the race-sim random generators at every
//                                    Session_Start (0x4084e4); off by default (M3, see install_pin)
//   [measure]    integrity=1 vmmap=1 threads=1 (default on) stxt_guard=0|1 toolhelp=0|1
//                -> M0 probes (measure.cpp): in-memory .text/.rdata/.rsrc/stxt* vs the exe
//                   on disk at attach, at the first DirectInput8Create and at tick 1;
//                   VirtualQuery map at attach and tick 1000 (gp4hook_vm.log); thread list
//                   at attach and ticks 1, 100, 1000; PAGE_GUARD trap on the stxt* sections.
//                test_host=1 lets the probes, coverage and telemetry run in a process that
//                is not GP4.exe (hook/test harness only; [hooks] never apply there).
//
// Everything is installed from DllMain(PROCESS_ATTACH): GP4.exe imports dinput8.dll
// statically, so that is before GP4's entry point and coverage includes the boot path.
//
// Patterned on re3/gta-reversed incremental replacement: the game keeps running
// on original code everywhere a reconstruction is not enabled.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include <vector>
#include <string>
#include <unordered_map>

#include <gp4/gp4.h>
#include "d3dlog.h"
#include "adapter.h"
#include "measure.h"
#include "snapshot.h"

extern "C" const gp4::ImplRecord gp4_impl_begin;
extern "C" const gp4::ImplRecord gp4_impl_end;

namespace {

char g_dir[MAX_PATH];
FILE* g_log = nullptr;
bool g_gp4 = false;          // the host process is GP4.exe (PE header check)
bool g_active = false;       // patches allowed: GP4, or [measure] test_host=1
bool g_opt_integrity = true, g_opt_threads = true, g_opt_vmmap = true;   // [measure], read at attach
LARGE_INTEGER g_qpf, g_qpc0;

void logf(const char* fmt, ...) {
    if (!g_log) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(g_log, fmt, ap);
    va_end(ap);
    fflush(g_log);
}

std::string ini_path() { return std::string(g_dir) + "\\gp4hook.ini"; }

std::vector<std::pair<std::string, std::string>> ini_section(const char* sec) {
    std::vector<std::pair<std::string, std::string>> out;
    std::vector<char> buf(1 << 20);
    DWORD n = GetPrivateProfileSectionA(sec, buf.data(), (DWORD)buf.size(), ini_path().c_str());
    for (const char* p = buf.data(); p < buf.data() + n && *p; p += strlen(p) + 1) {
        std::string line(p);
        size_t eq = line.find('=');
        if (eq == std::string::npos || line[0] == ';') continue;
        std::string v = line.substr(eq + 1);
        size_t sc = v.find(';');
        if (sc != std::string::npos) v = v.substr(0, sc);
        while (!v.empty() && (v.back() == ' ' || v.back() == '\t')) v.pop_back();
        out.emplace_back(line.substr(0, eq), v);
    }
    return out;
}

// Integer option; accepts decimal or 0x-hex and ignores a trailing "; comment".
uint32_t ini_u32(const char* sec, const char* key, uint32_t def) {
    char buf[64];
    GetPrivateProfileStringA(sec, key, "", buf, sizeof buf, ini_path().c_str());
    char* end;
    unsigned long v = strtoul(buf, &end, 0);
    return end == buf ? def : (uint32_t)v;
}

long long qpc_us() {
    LARGE_INTEGER q;
    QueryPerformanceCounter(&q);
    return g_qpf.QuadPart ? (q.QuadPart - g_qpc0.QuadPart) * 1000000 / g_qpf.QuadPart : 0;
}

bool write_code(uint32_t addr, const void* bytes, size_t n) {
    DWORD old;
    if (!VirtualProtect((void*)addr, n, PAGE_EXECUTE_READWRITE, &old)) return false;
    memcpy((void*)addr, bytes, n);
    VirtualProtect((void*)addr, n, old, &old);
    FlushInstructionCache(GetCurrentProcess(), (void*)addr, n);
    return true;
}

// Permanent patches (hooks, the telemetry call site), remembered with their original
// bytes so the integrity check can tell our own changes from anyone else's.
std::vector<m0::Patch> g_patches;

void patch_code(uint32_t addr, const uint8_t* bytes, uint32_t n) {
    m0::Patch p = {addr, n};
    memcpy(p.orig, (const void*)addr, n < sizeof p.orig ? n : sizeof p.orig);
    g_patches.push_back(p);
    write_code(addr, bytes, n);
}

void write_jmp(uint32_t from, uint32_t to) {
    uint8_t b[5] = {0xE9};
    int32_t rel = (int32_t)(to - (from + 5));
    memcpy(b + 1, &rel, 4);
    patch_code(from, b, 5);
}

// regs adapter lives in adapter.cpp (shared with tests/native)

// ------------------------------------------------------------------ flight recorder
// [trace] ring=1: every hook entry goes through a trampoline that records (original address, esp,
// caller, thread, tick) in a ring of 4096 entries in gp4hook.ring, a file mapping: Windows keeps
// the pages even when the process is killed without running any handler (fail-fast, stack
// overflow), so the last calls before a silent death survive. tools/hook_ring.py reads it.
struct RingEntry { uint32_t addr, esp, ret, tid; };
struct Ring { uint32_t magic, count, cap, pid; RingEntry e[4096]; };
Ring* g_ring = nullptr;

extern "C" void __cdecl ring_enter(uint32_t addr, uint32_t esp) {
    uint32_t i = (uint32_t)InterlockedIncrement((volatile LONG*)&g_ring->count) - 1;
    RingEntry& r = g_ring->e[i % 4096];
    r.addr = addr; r.esp = esp; r.ret = *(const uint32_t*)esp; r.tid = GetCurrentThreadId();
}

uint8_t* g_tramps = nullptr;
size_t g_tramp_used = 0;

// pushfd; pushad; lea eax,[esp+0x24]; push eax; push addr; call ring_enter; add esp,8; popad; popfd; jmp target
uint32_t make_ring_tramp(uint32_t addr, uint32_t target) {
    if (!g_tramps) g_tramps = (uint8_t*)VirtualAlloc(nullptr, 1 << 20, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    uint8_t* t = g_tramps + g_tramp_used;
    uint8_t* p = t;
    *p++ = 0x9C; *p++ = 0x60;                                   // pushfd; pushad
    *p++ = 0x8D; *p++ = 0x44; *p++ = 0x24; *p++ = 0x24;         // lea eax, [esp+0x24] (the caller's esp)
    *p++ = 0x50;                                                // push eax
    *p++ = 0x68; memcpy(p, &addr, 4); p += 4;                   // push addr
    *p++ = 0xE8; int32_t rel = (int32_t)((uint32_t)&ring_enter - ((uint32_t)p + 4)); memcpy(p, &rel, 4); p += 4;
    *p++ = 0x83; *p++ = 0xC4; *p++ = 0x08;                      // add esp, 8
    *p++ = 0x61; *p++ = 0x9D;                                   // popad; popfd
    *p++ = 0xE9; rel = (int32_t)(target - ((uint32_t)p + 4)); memcpy(p, &rel, 4); p += 4;
    g_tramp_used += 32;
    return (uint32_t)t;
}

// ------------------------------------------------------------------ ecx / edx preservation
// [preserve] 0x<addr>=ecx,edx,eax: some caller reads these after the call and the original provably
// never writes them (caller liveness, gp4re/liveness.py `compared`; the emu gate models the same
// restore): 0x0044d8b8 reuses ecx across two calls to 0x44d290. A C-convention
// reconstruction may clobber them, so its entry goes through a trampoline that records the
// caller's return address and ecx / edx on a per-thread stack and substitutes preserve_post as the
// return address; preserve_post puts the values back (after any `ret n`) and returns to the caller.
struct PreserveFrame { uint32_t ret, ecx, edx, eax, mask; };
const unsigned kPreserveDepth = 4096;
__declspec(thread) PreserveFrame t_pres[kPreserveDepth];
__declspec(thread) unsigned t_pres_depth = 0;
extern "C" void preserve_post();

// frame: [0..7] pushad (edi esi ebp esp ebx edx ecx eax), [8] eflags, [9] the caller's return address
extern "C" void __cdecl preserve_pre(uint32_t mask, uint32_t* frame) {
    if (t_pres_depth >= kPreserveDepth) return;          // too deep: run unwrapped
    t_pres[t_pres_depth++] = {frame[9], frame[6], frame[5], frame[7], mask};
    frame[9] = (uint32_t)&preserve_post;
}

// frame: [0..7] pushad, [8] eflags, [9] the slot that becomes the caller's return address
extern "C" void __cdecl preserve_back(uint32_t* frame) {
    const PreserveFrame& p = t_pres[--t_pres_depth];
    if (p.mask & 1) frame[6] = p.ecx;
    if (p.mask & 2) frame[5] = p.edx;
    if (p.mask & 4) frame[7] = p.eax;               // void functions only (liveness `compared`)
    frame[9] = p.ret;
}

extern "C" __declspec(naked) void preserve_post() {
    __asm {
        push 0                      // becomes the caller's return address
        pushfd
        pushad
        push esp
        call preserve_back
        add esp, 4
        popad
        popfd
        ret
    }
}

// pushfd; pushad; push esp; push mask; call preserve_pre; add esp,8; popad; popfd; jmp target
uint32_t make_preserve_tramp(uint32_t mask, uint32_t target) {
    if (!g_tramps) g_tramps = (uint8_t*)VirtualAlloc(nullptr, 1 << 20, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    uint8_t* t = g_tramps + g_tramp_used;
    uint8_t* p = t;
    *p++ = 0x9C; *p++ = 0x60;                                   // pushfd; pushad
    *p++ = 0x54;                                                // push esp
    *p++ = 0x68; memcpy(p, &mask, 4); p += 4;                   // push mask
    *p++ = 0xE8; int32_t rel = (int32_t)((uint32_t)&preserve_pre - ((uint32_t)p + 4)); memcpy(p, &rel, 4); p += 4;
    *p++ = 0x83; *p++ = 0xC4; *p++ = 0x08;                      // add esp, 8
    *p++ = 0x61; *p++ = 0x9D;                                   // popad; popfd
    *p++ = 0xE9; rel = (int32_t)(target - ((uint32_t)p + 4)); memcpy(p, &rel, 4); p += 4;
    g_tramp_used += 32;
    return (uint32_t)t;
}

bool open_ring() {
    if (GetPrivateProfileIntA("trace", "ring", 0, ini_path().c_str()) != 1) return false;
    std::string path = std::string(g_dir) + "\\gp4hook.ring";
    HANDLE f = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) { logf("trace: cannot create gp4hook.ring\n"); return false; }
    HANDLE m = CreateFileMappingA(f, nullptr, PAGE_READWRITE, 0, sizeof(Ring), nullptr);
    g_ring = m ? (Ring*)MapViewOfFile(m, FILE_MAP_WRITE, 0, 0, sizeof(Ring)) : nullptr;
    if (!g_ring) { logf("trace: cannot map gp4hook.ring\n"); return false; }
    g_ring->magic = 0x474E4952; g_ring->cap = 4096; g_ring->pid = GetCurrentProcessId(); g_ring->count = 0;
    logf("trace: flight recorder on (gp4hook.ring, 4096 entries)\n");
    return true;
}

void install_hooks() {
    bool ring = open_ring();
    std::unordered_map<uint32_t, const gp4::ImplRecord*> reg;
    for (const gp4::ImplRecord* r = &gp4_impl_begin; r < &gp4_impl_end; ++r)
        if (r->addr && r->impl) reg[r->addr] = r;
    std::unordered_map<uint32_t, uint32_t> keep;            // [preserve]: bit 0 ecx, bit 1 edx, bit 2 eax
    for (auto& kv : ini_section("preserve")) {
        uint32_t m = (strstr(kv.second.c_str(), "ecx") ? 1u : 0u) | (strstr(kv.second.c_str(), "edx") ? 2u : 0u) |
                     (strstr(kv.second.c_str(), "eax") ? 4u : 0u);
        if (m) keep[strtoul(kv.first.c_str(), nullptr, 16)] = m;
    }
    int n = 0, off = 0, kept = 0;
    for (auto& kv : ini_section("hooks")) {
        uint32_t addr = strtoul(kv.first.c_str(), nullptr, 16);
        if (atoi(kv.second.c_str()) != 1) { ++off; continue; }
        auto it = reg.find(addr);
        if (it == reg.end()) { logf("hook %08x: no reconstruction compiled in\n", addr); continue; }
        const gp4::ImplRecord* r = it->second;
        bool regs = strncmp(r->spec, "regs", 4) == 0;
        uint32_t target = regs ? make_regs_thunk(*r) : (uint32_t)r->impl;
        auto kp = keep.find(addr);
        if (!regs && kp != keep.end()) { target = make_preserve_tramp(kp->second, target); ++kept; }
        if (ring) target = make_ring_tramp(addr, target);
        write_jmp(addr, target);
        ++n;
        logf("hook %08x -> %s [%s]\n", addr, r->name, r->spec);
    }
    logf("%d hooks installed, %d listed off (%u reconstructions compiled in), %d keep ecx/edx\n", n, off,
         (unsigned)reg.size(), kept);
}

// ------------------------------------------------------------------ coverage
std::unordered_map<uint32_t, uint8_t> g_bp;     // addr -> original byte
CRITICAL_SECTION g_cov_lock;
FILE* g_cov = nullptr;
volatile LONG g_mark = 0;

LONG CALLBACK on_exception(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    uint32_t at = (uint32_t)e->ExceptionRecord->ExceptionAddress;
    EnterCriticalSection(&g_cov_lock);
    auto it = g_bp.find(at);
    if (it == g_bp.end()) { LeaveCriticalSection(&g_cov_lock); return EXCEPTION_CONTINUE_SEARCH; }
    write_code(at, &it->second, 1);
    g_bp.erase(it);
    if (g_cov) fprintf(g_cov, "0x%08x %lu\n", at, GetTickCount());
    LeaveCriticalSection(&g_cov_lock);
    e->ContextRecord->Eip = at;
    return EXCEPTION_CONTINUE_EXECUTION;
}

// ------------------------------------------------------------------ fault log
// First-chance faults (access violation, illegal instruction, divide, stack overflow, x87/SSE
// traps) are logged with registers and a stack scan before the game's own handlers see them, so a
// crash leaves its address behind. Return addresses into GP4's .text or this DLL are listed;
// build/hook/dinput8.map maps DLL addresses to reconstructions.
extern volatile unsigned long g_tick;   // telemetry tick, defined below
volatile LONG g_faults = 0;
uint32_t g_self_lo = 0, g_self_hi = 0;

static bool code_addr(uint32_t v) {
    return (v >= 0x00401000u && v < 0x005f0000u) || (v >= g_self_lo && v < g_self_hi);
}

__declspec(thread) int t_in_fault = 0;

LONG CALLBACK on_fault(EXCEPTION_POINTERS* e) {
    DWORD c = e->ExceptionRecord->ExceptionCode;
    switch (c) {
    case EXCEPTION_ACCESS_VIOLATION: case EXCEPTION_ILLEGAL_INSTRUCTION: case EXCEPTION_PRIV_INSTRUCTION:
    case EXCEPTION_INT_DIVIDE_BY_ZERO: case EXCEPTION_INT_OVERFLOW: case EXCEPTION_STACK_OVERFLOW:
    case EXCEPTION_FLT_DIVIDE_BY_ZERO: case EXCEPTION_FLT_INVALID_OPERATION: case EXCEPTION_FLT_OVERFLOW:
    case EXCEPTION_FLT_UNDERFLOW: case EXCEPTION_FLT_STACK_CHECK: case EXCEPTION_FLT_INEXACT_RESULT:
    case EXCEPTION_FLT_DENORMAL_OPERAND: case 0xC0000409: case EXCEPTION_IN_PAGE_ERROR:
        break;
    default:
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if (c == EXCEPTION_ACCESS_VIOLATION && snap::copying()) return EXCEPTION_CONTINUE_SEARCH;  // expected, skipped
    // The stack scan below probes with IsBadReadPtr, whose own access violations come back here:
    // they were logged as FAULT n=2.. of every real fault (run c1b). Not again.
    if (t_in_fault) return EXCEPTION_CONTINUE_SEARCH;
    struct InFault { InFault() { t_in_fault = 1; } ~InFault() { t_in_fault = 0; } } in_fault;
    LONG n = InterlockedIncrement(&g_faults);
    if (n > 20) return EXCEPTION_CONTINUE_SEARCH;
    const CONTEXT* x = e->ContextRecord;
    const EXCEPTION_RECORD* r = e->ExceptionRecord;
    logf("FAULT n=%ld code=%08lx eip=%08lx tid=%lu tick=%lu info=%08lx,%08lx eax=%08lx ebx=%08lx ecx=%08lx "
         "edx=%08lx esi=%08lx edi=%08lx ebp=%08lx esp=%08lx\n", n, c, x->Eip, GetCurrentThreadId(), g_tick,
         r->NumberParameters > 0 ? (unsigned long)r->ExceptionInformation[0] : 0ul,
         r->NumberParameters > 1 ? (unsigned long)r->ExceptionInformation[1] : 0ul,
         x->Eax, x->Ebx, x->Ecx, x->Edx, x->Esi, x->Edi, x->Ebp, x->Esp);
    char buf[512]; int k = 0, found = 0;
    const uint32_t* sp = (const uint32_t*)x->Esp;
    for (int i = 0; i < 4096 && found < 32; ++i) {
        uint32_t v;
        if (IsBadReadPtr(sp + i, 4)) break;
        v = sp[i];
        if (code_addr(v)) { k += _snprintf_s(buf + k, sizeof buf - k, _TRUNCATE, " %08x", v); ++found; }
    }
    buf[k] = 0;
    logf("FAULT n=%ld stack%s\n", n, buf);
    for (int row = 0; row < 16; ++row) {        // raw words from esp: frames, saved registers, arguments
        k = 0;
        for (int i = row * 8; i < row * 8 + 8; ++i) {
            if (IsBadReadPtr(sp + i, 4)) break;
            k += _snprintf_s(buf + k, sizeof buf - k, _TRUNCATE, " %08x", sp[i]);
        }
        buf[k] = 0;
        logf("FAULT n=%ld esp+%03x%s\n", n, row * 32, buf);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// First calls of every stack-argument regs hook (regs_adapter_args): caller, esp, arguments.
volatile LONG g_args_calls = 0;
void __cdecl trace_args(uint32_t addr, const uint32_t* frame) {
    LONG n = InterlockedIncrement(&g_args_calls);
    if (n <= 64)
        logf("args-hook n=%ld %08x from %08x esp=%08x args %08x %08x %08x tid=%lu\n", n, addr, frame[0x11C / 4],
             (uint32_t)(uintptr_t)(frame + 0x11C / 4), frame[0x120 / 4], frame[0x124 / 4], frame[0x128 / 4],
             GetCurrentThreadId());
}

void install_fault_log() {
    ULONG guarantee = 0x10000;                  // room for on_fault after a stack overflow (this thread)
    SetThreadStackGuarantee(&guarantee);
    g_adapter_trace = trace_args;
    HMODULE self = nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCSTR)&install_fault_log, &self);
    const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)((const uint8_t*)self + ((const IMAGE_DOS_HEADER*)self)->e_lfanew);
    g_self_lo = (uint32_t)(uintptr_t)self;
    g_self_hi = g_self_lo + nt->OptionalHeader.SizeOfImage;
    AddVectoredExceptionHandler(0, on_fault);   // last: coverage and stxt-guard traps are handled first
    logf("fault log: on (dll %08lx-%08lx)\n", (unsigned long)g_self_lo, (unsigned long)g_self_hi);
}

void install_coverage() {
    if (GetPrivateProfileIntA("coverage", "enabled", 0, ini_path().c_str()) != 1) return;
    std::string list = std::string(g_dir) + "\\coverage_funcs.txt";
    FILE* f = fopen(list.c_str(), "r");
    if (!f) { logf("coverage: %s missing\n", list.c_str()); return; }
    g_cov = fopen((std::string(g_dir) + "\\coverage.log").c_str(), "a");
    if (!g_cov) { fclose(f); logf("coverage: cannot open coverage.log\n"); return; }
    fprintf(g_cov, "--- session start %lu ---\n", GetTickCount());
    AddVectoredExceptionHandler(1, on_exception);
    char line[512];
    uint8_t cc = 0xCC;
    bool cont = false;              // inside the rest of a line longer than the buffer
    while (fgets(line, sizeof line, f)) {
        bool skip = cont;
        cont = strchr(line, '\n') == nullptr && !feof(f);
        // only a whole line that starts with 0x is an address: fragments of long '; ...' notes
        // were once parsed as 0xa, 0xca, ... and the read of such an address killed the process
        if (skip || line[0] != '0' || (line[1] != 'x' && line[1] != 'X')) continue;
        uint32_t a = strtoul(line, nullptr, 16);
        if (a < 0x00401000u || a >= 0x005f0000u) continue;   // GP4.exe .text only
        g_bp[a] = *(uint8_t*)a;
        write_code(a, &cc, 1);
    }
    fclose(f);
    logf("coverage: %u breakpoints armed\n", (unsigned)g_bp.size());
}

// Automatic phase boundary in coverage.log ("--- event NAME ... ---"), independent of
// the mark key: coverage-import ignores these lines, tools/m0_report.py splits on them.
void cov_event(const char* what, unsigned long tick) {
    if (!g_cov) return;
    EnterCriticalSection(&g_cov_lock);
    if (g_cov) { fprintf(g_cov, "--- event %s tick=%lu ms=%lu ---\n", what, tick, GetTickCount()); fflush(g_cov); }
    LeaveCriticalSection(&g_cov_lock);
}

// Our patches as the integrity check needs them: the permanent ones plus every
// breakpoint still armed. A breakpoint that fires meanwhile only restores the byte
// we would put back anyway, so the list may safely be a superset.
std::vector<m0::Patch> our_patches() {
    std::vector<m0::Patch> out(g_patches);
    if (g_cov) {
        EnterCriticalSection(&g_cov_lock);
        out.reserve(out.size() + g_bp.size());
        for (auto& kv : g_bp) {
            m0::Patch p = {kv.first, 1, {kv.second}};
            out.push_back(p);
        }
        LeaveCriticalSection(&g_cov_lock);
    }
    return out;
}

// ------------------------------------------------------------------ phase marks
FILE* g_tel = nullptr;
volatile unsigned long g_tick = 0;

// Polls the mark key's *current* state (high bit) with edge detection rather than the
// "pressed since last call" low bit, which is shared with the game's own
// GetAsyncKeyState callers and would be consumed by us.
DWORD WINAPI marker_thread(void* key_arg) {
    int key = (int)(uintptr_t)key_arg;
    bool was_down = false;
    for (unsigned n = 0;; ++n) {
        bool down = (GetAsyncKeyState(key) & 0x8000) != 0;
        if (down && !was_down) {
            LONG m = InterlockedIncrement(&g_mark);
            if (g_cov) {
                EnterCriticalSection(&g_cov_lock);
                if (g_cov) { fprintf(g_cov, "--- mark %ld ---\n", m); fflush(g_cov); }
                LeaveCriticalSection(&g_cov_lock);
            }
            logf("mark n=%ld tick=%lu ms=%lu qpc_us=%lld\n", m, g_tick, GetTickCount(), qpc_us());
        }
        was_down = down;
        Sleep(20);
        if (n % 3 == 0 && g_cov) { EnterCriticalSection(&g_cov_lock); if (g_cov) fflush(g_cov); LeaveCriticalSection(&g_cov_lock); }
        if (n % 50 == 0 && g_tel) fflush(g_tel);
    }
}

// ------------------------------------------------------------------ telemetry
struct Watch { std::string name, type; uint32_t addr; bool deref; uint32_t off; };
std::vector<Watch> g_watch;
uint32_t g_tick_target = 0;   // what the stub calls (the original, a trampoline or the reconstruction)
uint32_t g_tick_func = 0;     // the GP4 address it stands for (snapshots record this one)

bool known_type(const std::string& t) {
    static const char* types[] = {"i8", "u8", "i16", "u16", "i32", "u32", "x8", "x16", "x32", "f32", "f64"};
    for (const char* k : types)
        if (t == k) return true;
    return false;
}

void sample() {
    if (!g_tel) return;
    unsigned long tick = ++g_tick;
    m0::tick = tick;
    uint16_t cw, sw;
    __asm fnstcw cw
    __asm fnstsw sw
    unsigned mx = _mm_getcsr();
    fprintf(g_tel, "%lu,%lu,%lld,%lu,0x%04x,0x%04x,0x%08x,%ld", tick, GetTickCount(), qpc_us(), GetCurrentThreadId(),
            cw, sw, mx, g_mark);
    for (auto& w : g_watch) {
        uint32_t a = w.addr;
        if (w.deref) { a = *(uint32_t*)a; if (!a) { fprintf(g_tel, ","); continue; } a += w.off; }
        const std::string& t = w.type;
        if (t == "f32") fprintf(g_tel, ",%.9g", *(float*)a);
        else if (t == "f64") fprintf(g_tel, ",%.17g", *(double*)a);
        else if (t == "u8") fprintf(g_tel, ",%u", *(uint8_t*)a);
        else if (t == "i8") fprintf(g_tel, ",%d", *(int8_t*)a);
        else if (t == "u16") fprintf(g_tel, ",%u", *(uint16_t*)a);
        else if (t == "i16") fprintf(g_tel, ",%d", *(int16_t*)a);
        else if (t == "u32") fprintf(g_tel, ",%u", *(uint32_t*)a);
        else if (t == "x8") fprintf(g_tel, ",0x%02x", *(uint8_t*)a);
        else if (t == "x16") fprintf(g_tel, ",0x%04x", *(uint16_t*)a);
        else if (t == "x32") fprintf(g_tel, ",0x%08x", *(uint32_t*)a);
        else fprintf(g_tel, ",%d", *(int32_t*)a);
    }
    fprintf(g_tel, "\n");
    if ((tick & 63) == 0) fflush(g_tel);
    // M0 checkpoints, run on the sim thread between two ticks
    if (tick == 1) {
        cov_event("first-tick", tick);
        if (g_opt_integrity) m0::integrity("tick1", our_patches());
        if (g_opt_threads) m0::threads("tick1");
    } else if (tick == 100) {
        if (g_opt_threads) m0::threads("tick100");
    } else if (tick == 1000) {
        if (g_opt_threads) m0::threads("tick1000");
        if (g_opt_vmmap) m0::vmmap("tick1000");
    }
}

uint32_t g_saved_ret = 0;   // single level: the patched call site must not be re-entered

// Replaces the patched `call rel32`. Takes the caller's return address off the
// stack so the original sees an identical frame (correct for cdecl and stdcall
// targets), calls it, samples with all registers/flags preserved, then returns
// to the caller. A float returned in st0 survives: sample() leaves the x87
// stack balanced. cld: sample() is C code (the ABI wants DF=0); popfd restores it.
volatile uint8_t g_snap_on = 0;

// [snapshot]: the step's entry state (snapshot.h), taken on the sim thread before the step runs.
void __cdecl snapshot_hook(const uint32_t* frame) {
    snap::before_step(frame, g_tick_func, g_saved_ret, g_tick + 1);
}

__declspec(naked) void tick_stub() {
    __asm {
        pop g_saved_ret
        pushad                      // the step's entry registers and flags, untouched until popfd
        pushfd
        cld
        cmp g_snap_on, 0
        je no_snapshot
        mov eax, esp
        push eax
        call snapshot_hook
        add esp, 4
    no_snapshot:
        popfd
        popad
        call g_tick_target
        pushad
        pushfd
        cld
        call sample
        popfd
        popad
        push g_saved_ret
        ret
    }
}

// [telemetry] entry=: the function's own first bytes. Called after install_hooks, so a hooked
// function's entry already holds its `jmp` to the reconstruction (or its trampoline/adapter),
// and the stub calls that. Otherwise the first instruction moves into a trampoline: a `call rel32`
// or `jmp rel32` is re-encoded, anything else needs entry_len=<n> (whole instructions with no
// relative operand; gp4re runtime checks it) and is copied as it is; then `jmp entry+len`.
uint32_t entry_target(uint32_t entry, uint32_t copy_len) {
    const uint8_t* e = (const uint8_t*)entry;
    if (e[0] == 0xE9 && copy_len == 0) return entry + 5 + *(const int32_t*)(e + 1);   // a [hooks] jmp
    uint8_t* t = (uint8_t*)VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!t) return 0;
    uint32_t n;
    if (copy_len == 0 && e[0] == 0xE8) {
        uint32_t callee = entry + 5 + *(const int32_t*)(e + 1);
        t[0] = 0xE8;
        int32_t rel = (int32_t)(callee - ((uint32_t)(uintptr_t)t + 5));
        memcpy(t + 1, &rel, 4);
        n = 5;
    } else if (copy_len >= 5 && copy_len <= 32) {
        memcpy(t, e, copy_len);
        n = copy_len;
    } else {
        VirtualFree(t, 0, MEM_RELEASE);
        return 0;
    }
    t[n] = 0xE9;
    int32_t back = (int32_t)((entry + n) - ((uint32_t)(uintptr_t)t + n + 5));
    memcpy(t + n + 1, &back, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 64);
    return (uint32_t)(uintptr_t)t;
}

void install_telemetry() {
    char buf[64];
    GetPrivateProfileStringA("telemetry", "entry", "", buf, sizeof buf, ini_path().c_str());
    uint32_t entry = strtoul(buf, nullptr, 16);
    uint32_t site = 0;
    if (entry) {
        uint32_t len = ini_u32("telemetry", "entry_len", 0);
        g_tick_target = entry_target(entry, len);
        if (!g_tick_target) {
            logf("telemetry: entry %08x starts with %02x and no usable entry_len; tap not installed\n", entry,
                 *(uint8_t*)entry);
            return;
        }
        g_tick_func = entry;
    } else {
        GetPrivateProfileStringA("telemetry", "callsite", "", buf, sizeof buf, ini_path().c_str());
        site = strtoul(buf, nullptr, 16);
        if (!site) return;
        if (*(uint8_t*)site != 0xE8) { logf("telemetry: %08x is not a call rel32\n", site); return; }
        g_tick_target = g_tick_func = site + 5 + *(int32_t*)(site + 1);
    }
    for (auto& kv : ini_section("watch")) {
        Watch w{kv.first};
        const std::string& v = kv.second;           // type@addr | type@[addr]+off
        size_t at = v.find('@');
        if (at == std::string::npos) { logf("watch %s: no '@' in '%s', skipped\n", w.name.c_str(), v.c_str()); continue; }
        w.type = v.substr(0, at);
        if (!known_type(w.type)) { logf("watch %s: unknown type '%s', skipped\n", w.name.c_str(), w.type.c_str()); continue; }
        std::string rest = v.substr(at + 1);
        w.deref = !rest.empty() && rest[0] == '[';
        w.addr = strtoul(rest.c_str() + (w.deref ? 1 : 0), nullptr, 16);
        size_t plus = rest.find("]+");
        w.off = plus == std::string::npos ? 0 : strtoul(rest.c_str() + plus + 2, nullptr, 16);
        g_watch.push_back(w);
        logf("watch %s = %s @ %s0x%08x%s+0x%x\n", w.name.c_str(), w.type.c_str(), w.deref ? "[" : "", w.addr,
             w.deref ? "]" : "", w.off);
    }
    g_tel = fopen((std::string(g_dir) + "\\telemetry.csv").c_str(), "w");
    if (!g_tel) { logf("telemetry: cannot open telemetry.csv\n"); return; }
    fprintf(g_tel, "tick,ms,qpc_us,tid,fpucw,fpusw,mxcsr,mark");
    for (auto& w : g_watch) fprintf(g_tel, ",%s", w.name.c_str());
    fprintf(g_tel, "\n");
    fflush(g_tel);
    if (entry) {
        bool hooked = g_tick_target != 0 && *(const uint8_t*)entry == 0xE9;
        write_jmp(entry, (uint32_t)(uintptr_t)&tick_stub);
        logf("telemetry: entry %08x -> stub, calls %08x (%s), %u watches\n", entry, g_tick_target,
             hooked ? "the [hooks] reconstruction" : "trampoline to the original", (unsigned)g_watch.size());
        return;
    }
    uint8_t b[5] = {0xE8};
    int32_t rel = (int32_t)((uint32_t)&tick_stub - (site + 5));
    memcpy(b + 1, &rel, 4);
    patch_code(site, b, 5);
    logf("telemetry: call site %08x -> stub (original target %08x), %u watches\n", site, g_tick_target,
         (unsigned)g_watch.size());
}

// ------------------------------------------------------------------ determinism (M3)
// [determinism] pin_seed=1 seed=game|0x<u32>  (default pin_seed=0: nothing is patched, nothing logged)
// The race sim draws from two 5-byte shift-register generators: A (0x00401462, state bytes
// 0x0066d8bf..c3, saved as the words 0x66d8be/c0/c2) and B (0x004014ba, 0x0062d1b3..b7, words
// 0x62d1b2/b4/b6). Both are seeded only from the constant words at 0x00629bca (3b 17 84 89 3c da,
// never written) at track load (0x00408478 -> A, 0x00401530 -> B) or copied A -> B (0x004015e8,
// 0x004440be); nothing seeds them from a clock. Session_Start 0x004084e4 does not reseed, so A's state
// when the race's cars are initialised (0x0040dfb8 -> 0x00408d6d -> 0x00408c3e: per-car random factors
// 0x0043ced2/0x0043d008/0x00440b67) is the track-load seed advanced by every draw made since (menus,
// earlier sessions, however long they ran): it differs per run, and so does ccSpeed (+0xd8) from step 1.
// The pin wraps Session_Start's entry: a stub writes the seed into A and B, then runs the function
// (the original through a trampoline of its first 8 bytes, or the [hooks] reconstruction), so every
// session starts from the same generator state. Original bytes are checked before patching.
// test_host=1 (hook/test harness only) may name its own entry/expected bytes/state addresses.
constexpr uint32_t kPinEntry = 0x004084e4;                   // Session_Start
constexpr uint8_t kPinExpect[8] = {0x60, 0xC6, 0x05, 0x7F, 0xD8, 0x66, 0x00, 0x00};   // pushad; mov byte [0x66d87f],0
constexpr uint32_t kRngA = 0x0066d8be, kRngB = 0x0062d1b2, kSeedWords = 0x00629bca;

uint32_t g_pin_target = 0;       // what the stub jumps to (trampoline or reconstruction)
uint32_t g_pin_a = 0, g_pin_b = 0, g_pin_entry = 0;
uint8_t g_pin_bytes[6];
volatile long g_pin_count = 0;

void __cdecl pin_apply() {
    memcpy((void*)(uintptr_t)g_pin_a, g_pin_bytes, 6);
    if (g_pin_b) memcpy((void*)(uintptr_t)g_pin_b, g_pin_bytes, 6);
    long n = InterlockedIncrement(&g_pin_count);
    logf("determinism: seed pinned #%ld at %08x tid=%lu tick=%lu\n", n, g_pin_entry, GetCurrentThreadId(), g_tick);
}

// Same registers, flags, stack and return address for the function: a tail jump.
__declspec(naked) void pin_stub() {
    __asm {
        pushad
        pushfd
        cld
        call pin_apply
        popfd
        popad
        jmp g_pin_target
    }
}

// Why `entry` must not be patched, or "" when its bytes are the expected original ones or the
// [hooks] jmp this DLL wrote there.
std::string pin_refusal(uint32_t entry, const uint8_t* expect, uint32_t n) {
    const uint8_t* e = (const uint8_t*)(uintptr_t)entry;
    if (memcmp(e, expect, n) == 0) return "";
    if (e[0] == 0xE9)
        for (const m0::Patch& p : g_patches)
            if (p.addr == entry && memcmp(p.orig, expect, n < sizeof p.orig ? n : sizeof p.orig) == 0) return "";
    char buf[160];
    int k = _snprintf_s(buf, sizeof buf, _TRUNCATE, "bytes at %08x are", entry);
    for (uint32_t i = 0; i < n && k > 0 && k < (int)sizeof buf - 4; ++i) k += _snprintf_s(buf + k, sizeof buf - k, _TRUNCATE, " %02x", e[i]);
    _snprintf_s(buf + k, sizeof buf - k, _TRUNCATE, ", not the expected original");
    return buf;
}

int hexbytes(const char* s, uint8_t* out, int max) {
    int n = 0;
    while (*s && n < max) {
        while (*s == ' ') ++s;
        if (!s[0] || !s[1]) break;
        char two[3] = {s[0], s[1], 0};
        char* end;
        unsigned long v = strtoul(two, &end, 16);
        if (end != two + 2) break;
        out[n++] = (uint8_t)v;
        s += 2;
    }
    return n;
}

void install_pin() {
    if (ini_u32("determinism", "pin_seed", 0) != 1) return;
    uint32_t entry = kPinEntry, a = kRngA, b = kRngB, src = kSeedWords, n = sizeof kPinExpect;
    uint8_t expect[16];
    memcpy(expect, kPinExpect, n);
    if (!g_gp4) {      // test host: the harness names its own function and state
        entry = ini_u32("determinism", "test_entry", 0);
        a = ini_u32("determinism", "test_state_a", 0);
        b = ini_u32("determinism", "test_state_b", 0);
        src = ini_u32("determinism", "test_seed_src", 0);
        char hx[64] = "";
        GetPrivateProfileStringA("determinism", "test_expect", "", hx, sizeof hx, ini_path().c_str());
        n = (uint32_t)hexbytes(hx, expect, sizeof expect);
        uint32_t bad = ini_u32("determinism", "test_bad_entry", 0);
        if (bad) {
            std::string why = pin_refusal(bad, expect, n);
            logf("determinism: pin_seed %s at %08x%s%s\n", why.empty() ? "would patch" : "refused", bad,
                 why.empty() ? "" : ": ", why.c_str());
        }
        if (!entry || !a || n < 5) { logf("determinism: pin_seed refused: test host without test_entry/test_state_a/test_expect\n"); return; }
    }
    char sv[64] = "";
    GetPrivateProfileStringA("determinism", "seed", "game", sv, sizeof sv, ini_path().c_str());
    char* sc = strchr(sv, ';');
    if (sc) *sc = 0;
    for (char* q = sv + strlen(sv); q > sv && (q[-1] == ' ' || q[-1] == '\t'); ) *--q = 0;
    char* end;
    unsigned long s = strtoul(sv, &end, 0);
    bool game = _stricmp(sv, "game") == 0 || sv[0] == 0 || *end != 0;
    if (game) {
        if (!src) { logf("determinism: pin_seed refused: seed=game but no seed source\n"); return; }
        memcpy(g_pin_bytes, (const void*)(uintptr_t)src, 6);
    } else {
        uint8_t le[4] = {(uint8_t)s, (uint8_t)(s >> 8), (uint8_t)(s >> 16), (uint8_t)(s >> 24)};
        uint8_t v[6] = {le[0], le[1], le[2], le[3], (uint8_t)(le[0] ^ 0x3c), (uint8_t)(le[1] ^ 0xda)};
        // the generator shifts bytes 1..5; all zero would stay zero forever
        if (!(v[1] | v[2] | v[3] | v[4] | v[5])) v[5] = 0xda;
        memcpy(g_pin_bytes, v, 6);
    }
    std::string why = pin_refusal(entry, expect, n);
    if (!why.empty()) { logf("determinism: pin_seed refused at %08x: %s; game left unpatched\n", entry, why.c_str()); return; }
    bool hooked = *(const uint8_t*)(uintptr_t)entry == 0xE9;
    g_pin_target = entry_target(entry, hooked ? 0 : n);
    if (!g_pin_target) { logf("determinism: pin_seed refused at %08x: no trampoline\n", entry); return; }
    g_pin_a = a;
    g_pin_b = b;
    g_pin_entry = entry;
    write_jmp(entry, (uint32_t)(uintptr_t)&pin_stub);
    logf("determinism: pin_seed on at %08x -> stub, calls %08x (%s); rng A %08x B %08x <- %02x %02x %02x %02x %02x %02x (seed=%s)\n",
         entry, g_pin_target, hooked ? "the [hooks] reconstruction" : "trampoline to the original", a, b,
         g_pin_bytes[0], g_pin_bytes[1], g_pin_bytes[2], g_pin_bytes[3], g_pin_bytes[4], g_pin_bytes[5],
         game ? "game" : sv);
}

// ------------------------------------------------------------------ snapshot sites
// [snapshot_sites]  0x<site> = first=<n> every=<k> max=<m> heap=<h> wait=0|1
// Extra `call rel32` sites whose target's entry state is snapshotted (snap::before_call), for
// moments the step snapshots never see: session start, the track build, the tick above the
// step. Hits are counted per site from 1; a hit is taken when hit <= n or k divides it, at most m
// per site; the first h taken carry the heap regions, and wait=1 lets those wait for the writer
// instead of dropping the heap. Each site's call goes to a thunk `push <index>; jmp site_stub`;
// site_stub keeps the callers' return addresses on a per-thread stack, so the target runs with
// the caller's exact registers, flags, x87 state and esp, and nested hooked calls return right.
struct Site {
    uint32_t site, target;
    unsigned first, every, max, heap;
    bool wait;
    unsigned hits, taken;
};
std::vector<Site> g_sites;
const unsigned kSiteDepth = 1024;
__declspec(thread) uint32_t t_site_ret[kSiteDepth];
__declspec(thread) unsigned t_site_depth = 0;

// frame: [0] eflags, [1..8] edi esi ebp esp ebx edx ecx eax (pushad's esp = &frame[9]), [9] the
// site index the thunk pushed, [10] the caller's return address. [9] becomes the target, which
// site_stub calls through.
void __cdecl site_enter(uint32_t* frame) {
    Site& s = g_sites[frame[9]];
    uint32_t ret = frame[10];
    if (t_site_depth >= kSiteDepth) {               // cannot return correctly any more: stop loudly
        logf("snapshot site %08x: nesting deeper than %u, exiting\n", s.site, kSiteDepth);
        ExitProcess(3);
    }
    t_site_ret[t_site_depth++] = ret;
    frame[9] = s.target;
    ++s.hits;
    if (g_snap_on && s.taken < s.max && (s.hits <= s.first || (s.every && s.hits % s.every == 0))) {
        uint32_t regs[9];
        for (int k = 0; k < 9; ++k) regs[k] = frame[k];
        regs[4] += 8;                                // the caller's esp before its call
        bool heap = s.taken < s.heap;
        ++s.taken;
        snap::before_call(regs, s.target, ret, heap, s.wait);
    }
}

// After the target returned: the caller's return address into the stub's return slot.
void __cdecl site_leave(uint32_t* slot) { *slot = t_site_ret[--t_site_depth]; }

// lea, not add/sub, outside the pushfd..popfd brackets: the flags in and out are the target's.
__declspec(naked) void site_stub() {
    __asm {
        pushad
        pushfd
        cld
        mov eax, esp
        push eax
        call site_enter
        add esp, 4
        popfd
        popad
        lea esp, [esp + 8]          // drop the target slot and the caller's return address
        call dword ptr [esp - 8]    // the target (read before the call pushes its return address)
        lea esp, [esp - 4]          // a slot for the caller's return address
        pushad
        pushfd
        cld
        lea eax, [esp + 36]
        push eax
        call site_leave
        add esp, 4
        popfd
        popad
        ret
    }
}

unsigned site_opt(const std::string& v, const char* key, unsigned def) {
    std::string k = std::string(key) + "=";
    for (size_t at = v.find(k); at != std::string::npos; at = v.find(k, at + 1))
        if (at == 0 || v[at - 1] == ' ' || v[at - 1] == ',' || v[at - 1] == '\t')
            return (unsigned)strtoul(v.c_str() + at + k.size(), nullptr, 0);
    return def;
}

void install_snapshot_sites() {
    auto rows = ini_section("snapshot_sites");
    if (rows.empty()) return;
    const uint32_t kThunk = 16;
    uint8_t* thunks = (uint8_t*)VirtualAlloc(nullptr, rows.size() * kThunk, MEM_COMMIT | MEM_RESERVE,
                                             PAGE_EXECUTE_READWRITE);
    if (!thunks) { logf("snapshot sites: no memory for the thunks\n"); return; }
    g_sites.reserve(rows.size());                   // never reallocated after the patches below
    for (auto& kv : rows) {
        uint32_t site = strtoul(kv.first.c_str(), nullptr, 16);
        if (!site || *(uint8_t*)site != 0xE8) { logf("snapshot site %08x: not a call rel32, skipped\n", site); continue; }
        Site s{};
        s.site = site;
        s.target = site + 5 + *(int32_t*)(site + 1);
        s.first = site_opt(kv.second, "first", 1);
        s.every = site_opt(kv.second, "every", 0);
        s.max = site_opt(kv.second, "max", 4);
        s.heap = site_opt(kv.second, "heap", s.max);
        s.wait = site_opt(kv.second, "wait", 0) == 1;
        uint32_t index = (uint32_t)g_sites.size();
        uint8_t* t = thunks + index * kThunk;
        t[0] = 0x68;                                 // push imm32
        memcpy(t + 1, &index, 4);
        t[5] = 0xE9;                                 // jmp rel32
        int32_t rel = (int32_t)((uint32_t)&site_stub - ((uint32_t)(uintptr_t)t + 10));
        memcpy(t + 6, &rel, 4);
        g_sites.push_back(s);
        uint8_t b[5] = {0xE8};
        rel = (int32_t)((uint32_t)(uintptr_t)t - (site + 5));
        memcpy(b + 1, &rel, 4);
        patch_code(site, b, 5);
        logf("snapshot site %08x -> %08x first=%u every=%u max=%u heap=%u wait=%d\n", site, s.target, s.first,
             s.every, s.max, s.heap, s.wait ? 1 : 0);
    }
    FlushInstructionCache(GetCurrentProcess(), thunks, rows.size() * kThunk);
}

// ------------------------------------------------------------------ attach / detach
// ------------------------------------------------------------------ no sound (review N4)
// `[runtime] no_sound=1`: capture runs crash in the game's DirectSound code (0x005ad79a), so the
// game is given no sound device. GP4 imports dsound.dll by ordinal: 11 = DirectSoundCreate8,
// 2 = DirectSoundEnumerateA. Its IAT slots get stubs: creation fails with DSERR_NODRIVER and
// enumeration lists nothing. The game's own handling of "no device" is what runs after that.
HRESULT WINAPI nosound_create8(const GUID*, void** out, void*) {
    if (out) *out = nullptr;
    return (HRESULT)0x88780078;   // DSERR_NODRIVER
}
HRESULT WINAPI nosound_enumerate(void*, void*) { return 0; }   // DS_OK, no callbacks

int install_no_sound() {
    if (ini_u32("runtime", "no_sound", 0) != 1) return 0;
    HMODULE exe = GetModuleHandleA(nullptr);
    auto* base = (uint8_t*)exe;
    auto* dos = (IMAGE_DOS_HEADER*)base;
    auto* nt = (IMAGE_NT_HEADERS32*)(base + dos->e_lfanew);
    const IMAGE_DATA_DIRECTORY& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    int n = 0;
    for (auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + dir.VirtualAddress); d->Name; ++d) {
        if (_stricmp((const char*)(base + d->Name), "dsound.dll") != 0) continue;
        auto* orig = (IMAGE_THUNK_DATA32*)(base + (d->OriginalFirstThunk ? d->OriginalFirstThunk : d->FirstThunk));
        auto* slot = (IMAGE_THUNK_DATA32*)(base + d->FirstThunk);
        for (; orig->u1.AddressOfData; ++orig, ++slot) {
            if (!IMAGE_SNAP_BY_ORDINAL32(orig->u1.Ordinal)) continue;
            DWORD ord = IMAGE_ORDINAL32(orig->u1.Ordinal);
            void* stub = ord == 11 ? (void*)&nosound_create8 : ord == 2 ? (void*)&nosound_enumerate : nullptr;
            if (!stub) continue;
            DWORD old;
            VirtualProtect(&slot->u1.Function, 4, PAGE_READWRITE, &old);
            slot->u1.Function = (DWORD)(uintptr_t)stub;
            VirtualProtect(&slot->u1.Function, 4, old, &old);
            logf("no_sound: dsound ordinal %lu slot 0x%08lx -> stub\n", ord, (unsigned long)(uintptr_t)&slot->u1.Function);
            ++n;
        }
    }
    logf("no_sound: %d dsound import(s) stubbed\n", n);
    return n;
}

void attach() {
    m0::main_tid = GetCurrentThreadId();
    QueryPerformanceFrequency(&g_qpf);
    QueryPerformanceCounter(&g_qpc0);
    {   // keep the previous launch's log: a crash report must survive the next launch
        std::string cur = std::string(g_dir) + "\\gp4hook.log", old = std::string(g_dir) + "\\gp4hook.prev.log";
        MoveFileExA(cur.c_str(), old.c_str(), MOVEFILE_REPLACE_EXISTING);
    }
    g_log = fopen((std::string(g_dir) + "\\gp4hook.log").c_str(), "w");
    char exe[MAX_PATH] = "";
    GetModuleFileNameA(nullptr, exe, MAX_PATH);
    uint16_t cw;
    __asm fnstcw cw
    logf("gp4hook attach pid=%lu tid=%lu ms=%lu exe=%s dir=%s x87cw=0x%04x mxcsr=0x%08x\n", GetCurrentProcessId(),
         GetCurrentThreadId(), GetTickCount(), exe, g_dir, cw, _mm_getcsr());
    g_gp4 = m0::host_is_gp4();
    bool test_host = ini_u32("measure", "test_host", 0) == 1;
    g_active = g_gp4 || test_host;
    logf("host gp4=%d test_host=%d -> %s\n", g_gp4 ? 1 : 0, test_host ? 1 : 0,
         g_active ? "probes and patches enabled" : "measurement only, nothing patched");

    g_opt_integrity = ini_u32("measure", "integrity", 1) == 1;
    g_opt_threads = ini_u32("measure", "threads", 1) == 1;
    g_opt_vmmap = ini_u32("measure", "vmmap", 1) == 1;
    m0::use_toolhelp = ini_u32("measure", "toolhelp", 0) == 1;
    m0::init(g_dir, logf);
    if (g_opt_vmmap) m0::vmmap("attach");
    if (g_opt_threads) m0::threads("attach");
    if (g_opt_integrity) m0::integrity("attach", g_patches);
    if (!g_active) return;
    if (ini_u32("measure", "stxt_guard", 0) == 1) m0::arm_stxt_guard();
    InitializeCriticalSection(&g_cov_lock);
    if (g_gp4) install_hooks();                // reconstructions target GP4 addresses only
    install_fault_log();
    if (g_gp4) install_no_sound();
    install_pin();                             // [determinism] pin_seed=1 only; after install_hooks
    bool d3d_on = g_gp4 && d3dlog::install(g_dir, ini_path().c_str(), &g_mark, logf);
    install_coverage();
    install_telemetry();
    if (g_tel && snap::install(g_dir, ini_path().c_str(), logf)) {
        g_snap_on = 1;
        install_snapshot_sites();
    }
    if (g_cov || g_tel || d3d_on) {
        uint32_t key = ini_u32("marks", "key", VK_F9);
        CreateThread(nullptr, 0, marker_thread, (void*)(uintptr_t)key, 0, nullptr);
        logf("marks: key 0x%02x\n", key);
    }
    {
        DWORD_PTR pm = 0, sm = 0;
        GetProcessAffinityMask(GetCurrentProcess(), &pm, &sm);
        logf("affinity process=0x%lx system=0x%lx\n", (unsigned long)pm, (unsigned long)sm);
    }
    logf("attach done ms=%lu\n", GetTickCount());
}

// At process exit the CRT closes our FILEs right after DllMain returns, but a late
// breakpoint or guard hit could still log: stop logging first. Other threads are
// already gone; one may have died holding the coverage lock, so it is only tried.
void detach() {
    logf("detach ticks=%lu marks=%ld faults=%ld ms=%lu\n", g_tick, g_mark, g_faults, GetTickCount());
    {   // who is exiting: the stack of the thread running DLL_PROCESS_DETACH (ExitProcess's caller)
        void* fr[48]; USHORT nf = CaptureStackBackTrace(0, 48, fr, nullptr);
        char buf[600]; int k = 0;
        for (USHORT i = 0; i < nf; ++i) k += _snprintf_s(buf + k, sizeof buf - k, _TRUNCATE, " %08lx", (unsigned long)(uintptr_t)fr[i]);
        buf[k] = 0;
        logf("detach stack tid=%lu%s\n", GetCurrentThreadId(), buf);
    }
    if (g_pin_entry) logf("determinism: pinned %ld time(s) at %08x\n", g_pin_count, g_pin_entry);
    g_snap_on = 0;
    for (const Site& s : g_sites) logf("snapshot-site %08x -> %08x hits=%u taken=%u\n", s.site, s.target, s.hits, s.taken);
    snap::shutdown();
    d3dlog::shutdown();
    m0::shutdown();
    if (g_cov) {
        bool locked = TryEnterCriticalSection(&g_cov_lock) != 0;
        FILE* f = g_cov;
        g_cov = nullptr;
        fflush(f);
        if (locked) LeaveCriticalSection(&g_cov_lock);
    }
    if (g_tel) { FILE* f = g_tel; g_tel = nullptr; fflush(f); }
    if (g_log) { FILE* f = g_log; g_log = nullptr; fflush(f); }
}

// ------------------------------------------------------------------ proxy
typedef HRESULT(WINAPI* DI8Create)(HINSTANCE, DWORD, const GUID&, void**, void*);
DI8Create g_real = nullptr;
bool g_di_seen = false;

}  // namespace

extern "C" HRESULT WINAPI DirectInput8Create(HINSTANCE h, DWORD v, const GUID& r, void** o, void* u) {
    if (!g_real) {
        char sys[MAX_PATH];
        GetSystemDirectoryA(sys, MAX_PATH);           // SysWOW64 for this 32-bit process
        strcat_s(sys, "\\dinput8.dll");
        HMODULE m = LoadLibraryA(sys);
        g_real = m ? (DI8Create)GetProcAddress(m, "DirectInput8Create") : nullptr;
    }
    if (!g_di_seen) {
        g_di_seen = true;
        uint16_t cw;
        __asm fnstcw cw
        logf("DirectInput8Create first call tid=%lu tick=%lu ms=%lu x87cw=0x%04x mxcsr=0x%08x real=%s\n",
             GetCurrentThreadId(), g_tick, GetTickCount(), cw, _mm_getcsr(), g_real ? "ok" : "MISSING");
        cov_event("dinput", g_tick);
        if (g_active && g_opt_integrity) m0::integrity("dinput", our_patches());
    }
    return g_real ? g_real(h, v, r, o, u) : E_FAIL;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        GetModuleFileNameA(h, g_dir, MAX_PATH);
        char* slash = strrchr(g_dir, '\\');
        if (slash) *slash = 0;
        attach();
    } else if (reason == DLL_PROCESS_DETACH) {
        detach();
    }
    return TRUE;
}
