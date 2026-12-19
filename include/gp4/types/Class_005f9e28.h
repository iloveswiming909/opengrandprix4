// Class_005f9e28: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f9e28.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 35).
// A file-loaded table owned by the middle audio-engine object: the 0x005f9eb8 constructor 0x005b2b70 (todo)
// allocates it (`push 0x34`) and stores it at its +0x10. Its own functions are one code island
// (0x005ae9c0..0x005b05eb, contiguous in progress/functions.tsv).
// This class:
//   constructor          0x005ae9c0 accepted: stamps vptr 0x005f9e28, sets columns=0x100, lines=0x20,
//                        bytes=0x10, rows=0x20, then allocates the grid: 0x20 rows of 0x10 bytes each
//                        {cells (columns*5 bytes, entries initialised to 0x18,0x18,0xff,0,0), lines
//                        (lines*4 bytes, entries 0x18,0xff,0,0), bytes (row_bytes bytes, zeroed),
//                        field_00c}, a 0xc-byte `lists` of three zeroed uint32 tables (columns, lines, rows
//                        entries), and the columns*2 / lines*2 byte pair buffers at +0x28 / +0x2c
//   deleting destructor  0x005aec10 accepted (slot 0): runs 0x005aec30, then operator delete 0x00446a60 on bit 0
//   destructor body      0x005aec30 accepted: stamps the vtable, then frees each row's three pointers, the
//                        rows array, each list's entries and the lists, and the +0x28 / +0x2c buffers
// No derived class shares the vtable (tools/laptop_vtable_coverage.py family n=1, covered by this header).
// +0x30 is a transient file handle: slot 1 (0x005aee90, deferred) opens a file by name through GP4's file
// layer (0x004d4690 open / 0x004d4720 seek / 0x004d4770 tell / 0x004d4790 read / 0x004d4710 close), keeps
// the stream at +0x30 while it drives virtual slots +0x14/+0x18/+0x1c/+0x20, then closes it and clears the
// field. The todo methods all read it while it is open.
// Name: none. No string names the class (AGENTS.md rule 8); the name is the vtable address.
// Evidence: tools/laptop_class_scan.py Class_005f9e28 --vtable 0x005f9e28 (build/types/classes/).
//
// Size 0x34: `push 0x34` before `call 0x005ae9c0` in its only creator 0x005b2b70
// (tools/laptop_vtable_coverage.py size evidence).
//
// VTABLE: GP4 0x005f9e28 (19 slots). Slot, function, ledger state (frozen laptop ledger, 2026-12-08; goes
// stale as the desktop accepts functions):
//     0 +0x00 0x005aec10 accepted scalar deleting destructor (see above)
//     1 +0x04 0x005aee90 deferred  the loader: opens the file named by its argument, streams it through +0x30
//                                and calls virtual slots 5..8, then closes the stream and clears +0x30
//     2 +0x08 0x005af450 todo      reads stream_030 and rows_014
//     3 +0x0c 0x005af1f0 todo      walks a row's entries (reads rows_020)
//     4 +0x10 0x005af090 todo      same shape as slot 3
//     5 +0x14 0x005aefa0 todo      reads stream_030, lines (called by slot 1)
//     6 +0x18 0x005affd0 todo      reads stream_030 (called by slot 1)
//     7 +0x1c 0x005afa20 todo      reads stream_030, lines_00c, lists_024 (called by slot 1)
//     8 +0x20 0x005af880 todo      reads stream_030, lines, row_bytes (called by slot 1)
//     9 +0x24 0x005b0250 todo      reads stream_030, lines_00c, column_pairs_028, line_pairs_02c
//    10 +0x28 0x005afd40 todo      reads stream_030, lines_00c, rows_014, lists_024
//    11 +0x2c 0x005afc40 todo      reads stream_030, lines_00c, bytes_010
//    12 +0x30 0x005af700 todo      reads stream_030, rows_020
//    13 +0x34 0x005af5c0 todo      reads stream_030, rows_020
//    14 +0x38 0x005af530 todo      reads stream_030, lines_00c
//    15 +0x3c 0x005afba0 todo      reads stream_030
//    16 +0x40 0x005af800 todo      no object fields read (stack/locals only)
//    17 +0x44 0x005af3b0 todo      allocates, then calls virtual slot 18 (+0x48)
//    18 +0x48 0x005af300 todo      reads stream_030; called by slot 17
// SIZE 0x34
#ifndef GP4_TYPES_CLASS_005F9E28_H
#define GP4_TYPES_CLASS_005F9E28_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// One row of the grid at rows_020: three owned buffers. Cells are 5 bytes each (columns entries, first
// bytes 0x18, 0x18, 0xff), line entries are 4 bytes (lines entries, first bytes 0x18, 0xff), and bytes is
// a row_bytes scratch buffer. field_00c is never used by the accepted methods.
struct Class_005f9e28_Row {
    uint8_t* cells_00;      // 0x00 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | columns*5 bytes
    uint8_t* lines_04;      // 0x04 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | lines*4 bytes
    uint8_t* bytes_08;      // 0x08 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | row_bytes bytes
    uint32_t field_00c;     // 0x0c declared: decl in 0x005ae9c0 only
};
// lists_024: three arrays of pointers, one entry per column / line / row; the constructor zeroes the
// entries, the destructor frees each entry, then the arrays. Entries are allocated by the todo methods.
struct Class_005f9e28_Lists {
    uint32_t** columns_00;  // 0x00 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | columns entries
    uint32_t** lines_04;    // 0x04 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | lines entries
    uint32_t** rows_08;     // 0x08 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | rows entries
};
struct Class_005f9e28 {
    const void* vtable;                 // 0x000 confirmed: 0x005ae9c0 (w), 0x005aec30 (w) | vtable 0x005f9e28
    uint32_t field_004;                 // 0x004 confirmed: 0x005ae9c0 (w) | cleared by the constructor
    int32_t columns;                    // 0x008 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | 0x100
    int32_t lines;                      // 0x00c confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | 0x20
    int32_t row_bytes;                  // 0x010 confirmed: 0x005ae9c0 (w) | 0x10, per-row byte count
    int32_t rows;                       // 0x014 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | 0x20
    Class_005f9e28_Row* current_018;    // 0x018 confirmed: 0x005ae9c0 (w) | constructor points it at rows_020
    uint8_t flag_01c;                   // 0x01c confirmed: 0x005ae9c0 (w) | cleared by the constructor
    uint8_t pad_01d[0x3];
    Class_005f9e28_Row* rows_020;       // 0x020 confirmed: 0x005ae9c0 (rw), 0x005aec30 (r) | rows entries of 0x10 bytes
    Class_005f9e28_Lists* lists_024;    // 0x024 confirmed: 0x005ae9c0 (rw), 0x005aec30 (r) | the three index tables
    uint8_t* column_pairs_028;          // 0x028 confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | columns*2 bytes
    uint8_t* line_pairs_02c;            // 0x02c confirmed: 0x005ae9c0 (w), 0x005aec30 (r) | lines*2 bytes
    void* stream_030;                   // 0x030 provisional: todo methods only | file-layer stream, open while
                                        // slot 1's load runs (0x005aee90 stores, 0x005aee90 clears)
};
#pragma pack(pop)

static_assert(offsetof(Class_005f9e28_Row, cells_00) == 0x0, "Class_005f9e28_Row::cells_00");
static_assert(offsetof(Class_005f9e28_Row, lines_04) == 0x4, "Class_005f9e28_Row::lines_04");
static_assert(offsetof(Class_005f9e28_Row, bytes_08) == 0x8, "Class_005f9e28_Row::bytes_08");
static_assert(offsetof(Class_005f9e28_Row, field_00c) == 0xc, "Class_005f9e28_Row::field_00c");
static_assert(sizeof(Class_005f9e28_Row) == 0x10, "sizeof Class_005f9e28_Row");
static_assert(offsetof(Class_005f9e28_Lists, columns_00) == 0x0, "Class_005f9e28_Lists::columns_00");
static_assert(offsetof(Class_005f9e28_Lists, lines_04) == 0x4, "Class_005f9e28_Lists::lines_04");
static_assert(offsetof(Class_005f9e28_Lists, rows_08) == 0x8, "Class_005f9e28_Lists::rows_08");
static_assert(sizeof(Class_005f9e28_Lists) == 0xc, "sizeof Class_005f9e28_Lists");
static_assert(offsetof(Class_005f9e28, vtable) == 0x0, "Class_005f9e28::vtable");
static_assert(offsetof(Class_005f9e28, field_004) == 0x4, "Class_005f9e28::field_004");
static_assert(offsetof(Class_005f9e28, columns) == 0x8, "Class_005f9e28::columns");
static_assert(offsetof(Class_005f9e28, lines) == 0xc, "Class_005f9e28::lines");
static_assert(offsetof(Class_005f9e28, row_bytes) == 0x10, "Class_005f9e28::row_bytes");
static_assert(offsetof(Class_005f9e28, rows) == 0x14, "Class_005f9e28::rows");
static_assert(offsetof(Class_005f9e28, current_018) == 0x18, "Class_005f9e28::current_018");
static_assert(offsetof(Class_005f9e28, flag_01c) == 0x1c, "Class_005f9e28::flag_01c");
static_assert(offsetof(Class_005f9e28, rows_020) == 0x20, "Class_005f9e28::rows_020");
static_assert(offsetof(Class_005f9e28, lists_024) == 0x24, "Class_005f9e28::lists_024");
static_assert(offsetof(Class_005f9e28, column_pairs_028) == 0x28, "Class_005f9e28::column_pairs_028");
static_assert(offsetof(Class_005f9e28, line_pairs_02c) == 0x2c, "Class_005f9e28::line_pairs_02c");
static_assert(offsetof(Class_005f9e28, stream_030) == 0x30, "Class_005f9e28::stream_030");
static_assert(sizeof(Class_005f9e28) == 0x34, "sizeof Class_005f9e28");

#endif  // GP4_TYPES_CLASS_005F9E28_H
