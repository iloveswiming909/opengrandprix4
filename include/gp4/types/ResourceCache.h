// ResourceCache: shared type, adopted 2026-12-20 by the desktop (laptop session 40 selective re-adoption) from the laptop's proposal include/gp4/types/proposed/ResourceCache.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// The static instance at 0x00b2e5b0: a linked list of blocks (+4, with a cursor at +8), a
// 0x200-byte flag table (+0xc), and a 1-based record table (+0x210, stride 0x2c). No vtable.
//   static init      0x005b4f60 accepted: `mov ecx, 0xb2e5b0; jmp 0x5b7d80` (its comment calls it an
//                    atexit destructor, but 0x005b7d80 only clears fields, so it is the initializer)
//   constructor      0x005b7d80 accepted: clears +4, +8, +0x210 and the 0x80 dwords at +0xc
//   atexit dtor      0x005b4f80 accepted: `jmp 0x5b7da0`, an excluded thunk to 0x005b81e0 (todo)
//   record getters   0x005b8140, 0x005b8180, 0x005b81a0, 0x005b81c0 accepted (callers 0x005cd2c0,
//                    0x005cd420, 0x005cd46c; todo or deferred)
//   others (todo)    0x005b7db0 (walks the +4 list; sets flag bytes at +0xc+i; allocates with
//                    0x00446a40), 0x005b7f30, 0x005b7fc0 (uses ".gph")
// Name: provisional. It is a cache of loaded blocks, and one method uses the ".gph" extension.
// What it caches is not yet known.
// Evidence: tools/laptop_class_scan.py ResourceCache --instance 0x00b2e5b0 (build/types/classes/).
// Status words (evidence rule of 2026-12-09, re-derived by tools/laptop_class_status.py):
//   confirmed = used (r/w/a) with this width by an accepted method tied to the class (ecx = 0x00b2e5b0, or the static
//   instance + k for k < 0x218, the next global 0x00b2e7c8 (ruling 2026-12-09); ResourceRecord fields: a record loaded from +0x210 inside such a method);
//   probable = used, but the base is neither traced nor tied; declared = declared at this offset
//   by a per-file struct and never used (a declaration is not a use); partial = used only with
//   another width; provisional = no accepted use (disassembly, specs/ or community source only).
//
// Size 0x218: the accepted getters' emulator layout is ptr[0x218], and the next global any
// function refers to is 0x00b2e7c8 (= 0x00b2e5b0 + 0x218).
#ifndef GP4_TYPES_RESOURCECACHE_H
#define GP4_TYPES_RESOURCECACHE_H

#include <stddef.h>
#include <stdint.h>

struct ResourceBlock;

#pragma pack(push, 1)
// One entry of the record table. Accepted code indexes it 1-based: record[i] - k with k from
// 0x24 down to 8, i.e. offsets 0x2c - k of entry i - 1.
// SIZE 0x2c
struct ResourceRecord {
    uint8_t pad_000[0x8];          // unknown
    int32_t unk_008;               // 0x008 confirmed: 0x005b8180 (r, record[i] - 0x24); chain: 0x005b8180 loads ResourceCache.records (0x210, confirmed)
    int32_t unk_00c;               // 0x00c confirmed: 0x005b81a0 (r, record[i] - 0x20); chain: 0x005b81a0 loads ResourceCache.records (0x210, confirmed)
    uint8_t pad_010[0x4];          // unknown
    int32_t base;                  // 0x014 confirmed: 0x005b8140 (r, record[i] - 0x18); chain: 0x005b8140 loads ResourceCache.records (0x210, confirmed) | start of 0x10-byte items
    int32_t cursor;                // 0x018 confirmed: 0x005b8140 (w, record[i] - 0x14); chain: 0x005b8140 loads ResourceCache.records (0x210, confirmed) | base + b * 0x10, returned
    uint8_t pad_01c[0x8];          // unknown
    int32_t unk_024;               // 0x024 confirmed: 0x005b81c0 (r, record[i] - 8); chain: 0x005b81c0 loads ResourceCache.records (0x210, confirmed)
    uint8_t pad_028[0x4];          // unknown
};

// SIZE 0x218
struct ResourceCache {
    uint8_t pad_000[0x4];          // unknown (not touched by the constructor)
    ResourceBlock* blocks;         // 0x004 confirmed: 0x005b7d80 (w) | list head; nodes link at +4 (0x005b7db0, todo)
    ResourceBlock* cursor;         // 0x008 confirmed: 0x005b7d80 (w) | walk cursor over the list (0x005b7db0, todo)
    union {
        struct {
            uint8_t flags[0x200];          // 0x00c partial: accepted code only clears it as 0x80 dwords (0x005b7d80, decl Block0c) | byte flags, set by `mov byte [ebx+esi+0xc], 1` in 0x005b7db0 (todo)
        };
        uint32_t unk_00c[0x80];  // dword view of flags cleared by the constructor 0x005b7d80
    };
    uint32_t unk_20c;              // 0x20c confirmed: 0x005b81e0 (r)
    ResourceRecord* records;       // 0x210 confirmed: 0x005b7d80 (w), 0x005b8140 (r), 0x005b8180 (r), 0x005b81a0 (r) +1 | 1-based, stride 0x2c
    uint8_t pad_214[0x4];          // unknown
};
#pragma pack(pop)

static_assert(offsetof(ResourceRecord, unk_008) == 0x8, "ResourceRecord::unk_008");
static_assert(offsetof(ResourceRecord, unk_00c) == 0xc, "ResourceRecord::unk_00c");
static_assert(offsetof(ResourceRecord, base) == 0x14, "ResourceRecord::base");
static_assert(offsetof(ResourceRecord, cursor) == 0x18, "ResourceRecord::cursor");
static_assert(offsetof(ResourceRecord, unk_024) == 0x24, "ResourceRecord::unk_024");
static_assert(sizeof(ResourceRecord) == 0x2c, "sizeof ResourceRecord");
static_assert(offsetof(ResourceCache, blocks) == 0x4, "ResourceCache::blocks");
static_assert(offsetof(ResourceCache, cursor) == 0x8, "ResourceCache::cursor");
static_assert(offsetof(ResourceCache, flags) == 0xc, "ResourceCache::flags");
static_assert(offsetof(ResourceCache, unk_20c) == 0x20c, "ResourceCache::unk_20c");
static_assert(offsetof(ResourceCache, records) == 0x210, "ResourceCache::records");
static_assert(sizeof(ResourceCache) == 0x218, "sizeof ResourceCache");

#endif  // GP4_TYPES_RESOURCECACHE_H
