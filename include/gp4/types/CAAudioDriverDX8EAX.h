// CAAudioDriverDX8EAX: shared type, adopted 2026-12-20 by the desktop (laptop session 40 selective re-adoption) from the laptop's proposal include/gp4/types/proposed/CAAudioDriverDX8EAX.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// GP4's DirectSound engine object: three classes, one object. Only the most derived class is
// ever created.
//   (base)           vtable 0x005f9a40  ctor 0x005a7f80 (todo; only caller 0x005b2b70)  dtor 0x005a83c0 (todo)
//   (middle)         vtable 0x005f9eb8  ctor 0x005b2b70 (todo; only caller 0x005ac7a0)  dtor 0x005b2cd0 (todo)
//   CAAudioDriverDX8EAX vtable 0x005f9c80  ctor 0x005ac7a0 (todo; callers 0x004d5140, 0x005b18c0)  dtor 0x005ac8a0 (todo)
// Each constructor runs its base constructor and then stores its own vtable at +0.
// Name: confirmed for the most derived class. Slot 31 of vtable 0x005f9c80 (0x005ac930) calls
// 0x005ae270, whose own debug string is "CAAudioDriverDX8EAX::GetEAXAvailablity - pEAXListener not
// created!" (0x009ecf70). It prints that string when [this+0x284] is null, so +0x284 is
// pEAXListener. The two base classes have no name string; the strings table holds
// "CAAudioDriverDX8EAX" and "GPAudio" as the audio class names, so the bases are left unnamed.
// The DirectSound use is confirmed (IDirectSound3DListener at +0x1d0, IDirectSoundBuffer8 /
// IDirectSound3DBuffer per channel at +0x25c / +0x260). specs/layouts/sndeng_005ac7a0.json calls
// it "GP4's DirectSound engine object".
// Evidence: tools/laptop_class_scan.py V0x005f9a40 / V0x005f9eb8 / V0x005f9c80 --vtable ...
// Status words (evidence rule of 2026-12-09, re-derived by tools/laptop_class_status.py):
//   confirmed = used (r/w/a) with this width by an accepted method tied to the class (a slot of one of
//   the three vtables or a constructor that stores one);
//   probable = used, but the base is neither traced nor tied; declared = declared at this offset
//   by a per-file struct and never used (a declaration is not a use); partial = used only with
//   another width; provisional = no accepted use (disassembly, specs/ or community source only).
//
// Size 0x290: 0x004d5140 allocates it with `push 0x290` before `call 0x005ac7a0`
// (specs/layouts/sndeng_005ac7a0.json and sound_005f9eb8.json say 656 bytes too).
//
// VTABLE: GP4 0x005f9c80 (105 slots). Columns: slot, offset, function, ledger state (frozen laptop
// ledger, 2026-12-08; goes stale as the desktop accepts functions), the class
// whose vtable first has this function (base = 0x005f9a40, 9eb8, 9c80), and the first line of
// the accepted source's description.
//     0 +0x000 0x005ae990 accepted 9c80 Empty routine: a single `ret`; eax is left exactly as the caller passed 
//     1 +0x004 0x005ae990 accepted 9c80 Empty routine: a single `ret`; eax is left exactly as the caller passed 
//     2 +0x008 0x005ae9a0 accepted 9c80 Sets al to 1 (`mov al, 1; ret`); the upper 24 bits of eax are untouched 
//     3 +0x00c 0x005a85a0 accepted base One-shot latch: if the byte at +0x3c is already 1 it spins through a 300
//     4 +0x010 0x005a85e0 accepted base Sets the byte at +0x3c of the object to 1.
//     5 +0x014 0x005a85d0 accepted base Clears the byte at +0x3c of the object.
//     6 +0x018 0x005ac880 accepted 9c80 Scalar deleting destructor: runs the destructor body 0x005ac8a0 and, whe
//     7 +0x01c 0x005a9ef0 accepted base Walks the first Count04 entries of `list` (looked up through 0x005b1b70)
//     8 +0x020 0x005a9e90 todo     base 
//     9 +0x024 0x005b4170 accepted 9eb8 
//    10 +0x028 0x005b41c0 accepted 9eb8 Constructor 0x5ac7a0 installs vtable 0x5f9c80; slot 0x78 is 0x5b3cd0.
//    11 +0x02c 0x005ae9b0 accepted 9c80 FUN_005ac7a0 installs the real vtable at 0x005f9c80. Its +0x78 slot
//    12 +0x030 0x005a9f60 accepted base Returns 1 and pops two stack arguments: `mov eax, 1; ret 8`.
//    13 +0x034 0x005a9f60 accepted base Returns 1 and pops two stack arguments: `mov eax, 1; ret 8`.
//    14 +0x038 0x005a8280 accepted base Virtual forwarder: passes both stack arguments unchanged to the method a
//    15 +0x03c 0x005ae8e0 accepted 9eb8 Releases entry `index` (the low 16 bits of the argument, signed) of the 
//    16 +0x040 0x005a9d40 accepted base Stub taking three dword arguments and returning zero: `xor eax, eax; ret
//    17 +0x044 0x005a9d30 accepted base Stub taking four dword arguments and returning zero: `xor eax, eax; ret 
//    18 +0x048 0x005a9d30 accepted base Stub taking four dword arguments and returning zero: `xor eax, eax; ret 
//    19 +0x04c 0x005a9cf0 accepted base Hands out the next slot index (0..0x20) through `out` and advances the c
//    20 +0x050 0x005ad380 accepted 9eb8 Returns the dword at +0x1a4 of the object.
//    21 +0x054 0x005ae940 accepted 9c80 Clears the byte at index (arg & 0xffff) of the table at +0x58, then, whe
//    22 +0x058 0x005ae660 todo     9c80 
//    23 +0x05c 0x005ae530 accepted 9c80 
//    24 +0x060 0x005a8690 accepted base Object whose vtable slot 0x48 (index 18) is a two-argument method.
//    25 +0x064 0x005a86d0 accepted base Object whose vtable slot 0x4c (index 19) is a three-argument method.
//    26 +0x068 0x005a8670 accepted base Calls virtual slot 0x28 of the object reached through +0xc then +8 (tail
//    27 +0x06c 0x005a8650 accepted base Tail-calls virtual slot 0x34 of the object at +0xc -> +8; returns 1 when
//    28 +0x070 0x005a8620 accepted base Forwards `param` to virtual method +0x14 of the object at +0xc, stores i
//    29 +0x074 0x005ae2c0 todo     9c80 
//    30 +0x078 0x005b3cd0 accepted 9eb8 Slot 0x78 of the vtable 0x005f9c80 (see 0x005b41c0). Asks virtual method
//    31 +0x07c 0x005ac930 todo     9c80 
//    32 +0x080 0x005ad9f0 todo     9c80 
//    33 +0x084 0x005acad0 todo     9c80 
//    34 +0x088 0x005a84a0 accepted base Asks the object (virtual slot 0x80, one call per index below Count36) wh
//    35 +0x08c 0x005ad8b0 accepted 9c80 Sets the playback frequency of one sound buffer (selected by the low 16 
//    36 +0x090 0x005ad930 accepted 9eb8 Looks up the channel selected by the low 16 bits of `id`: 0xbbf when the
//    37 +0x094 0x005ad830 accepted 9c80 Sets the velocity of one 3D sound buffer: runs the state check 0x005a9b1
//    38 +0x098 0x005ad7b0 accepted 9c80 Sets the position of one 3D sound buffer: runs the mode check 0x005a9b40
//    39 +0x09c 0x005ad730 accepted 9eb8 Sets the volume of one sound buffer (selected by the low 16 bits of `id`
//    40 +0x0a0 0x005ad990 accepted 9c80 Looks up entry (index & 0xffff): returns 0xbbf when the presence table a
//    41 +0x0a4 0x005adc80 accepted 9eb8 Looks up the object at index (a & 0xffff) of the table at +0x25c; a miss
//    42 +0x0a8 0x005b3a20 accepted 9eb8 No object at +0x1cc: returns 0xbbf. Otherwise calls its stdcall virtual 
//    43 +0x0ac 0x005ae580 accepted 9c80 Returns 0x7ffdd when the byte flag at +0x274 is nonzero, else 0
//    44 +0x0b0 0x005a82c0 accepted base Returns zero: `xor eax, eax; ret`.
//    45 +0x0b4 0x005ae250 accepted 9c80 Clears the byte at +0x274 of the object and returns 0.
//    46 +0x0b8 0x005ae260 accepted 9c80 Sets the byte at +0x274 of the object to 1 and returns 0.
//    47 +0x0bc 0x005a82d0 accepted base Returns false in al: `xor al, al; ret`.
//    48 +0x0c0 0x005a82e0 accepted base Returns 1 and pops seven stack arguments: `mov eax, 1; ret 0x1c`.
//    49 +0x0c4 0x005a82c0 accepted base Returns zero: `xor eax, eax; ret`.
//    50 +0x0c8 0x005a82f0 accepted base Stores the stack argument at +0xf4 of the object and returns 0.
//    51 +0x0cc 0x005a8300 accepted base Returns the dword at +0xf4 of the object.
//    52 +0x0d0 0x005adcc0 todo     9c80 
//    53 +0x0d4 0x005add50 todo     9c80 
//    54 +0x0d8 0x005ae590 todo     9c80 
//    55 +0x0dc 0x0045fac0 accepted 9eb8 Returns the constant 5.
//    56 +0x0e0 0x005ad370 accepted 9eb8 Returns seven: `mov eax, 7; ret`.
//    57 +0x0e4 0x005b40e0 todo     9eb8 
//    58 +0x0e8 0x005a94c0 todo     base 
//    59 +0x0ec 0x004aa530 accepted base Stub returning the constant 1 (mov eax, 1).
//    60 +0x0f0 0x005a9540 accepted base When the state at +0x40 is 2 the call is forwarded to vtable slot 0xe8 w
//    61 +0x0f4 0x005a95c0 todo     base 
//    62 +0x0f8 0x005b3b20 accepted 9eb8 Stores the three arguments (0x005a92b0); in state 4 forwards them with t
//    63 +0x0fc 0x005a92e0 accepted base Copies the dwords at +0x130, +0x134 and +0x138 into the three output poi
//    64 +0x100 0x005b3b80 accepted 9eb8 SetVelocity (slot 0x40) of the listener interface at +0x1d0 with raw dwo
//    65 +0x104 0x005a9340 accepted base Copies the dwords at +0x154, +0x158 and +0x15c into the three output poi
//    66 +0x108 0x005b3be0 accepted 9eb8 SetOrientation (slot 0x34) of the listener interface at +0x1d0 with raw 
//    67 +0x10c 0x005a93c0 accepted base 
//    68 +0x110 0x005a9f70 accepted base Fills the 12-byte entry `index` (a signed byte; values >= 1 are refused 
//    69 +0x114 0x005a9fb0 accepted base Stores the three value arguments into the 12-byte entry selected by the 
//    70 +0x118 0x005a9ff0 accepted base Stores two (int, int, float) triples into consecutive 12-byte entries st
//    71 +0x11c 0x005aa050 accepted base Reads the 12-byte entry selected by the (signed byte) index and copies i
//    72 +0x120 0x005aa0a0 accepted base Reads the 12-byte entry selected by the (signed byte) index from the tab
//    73 +0x124 0x005aa0f0 todo     base 
//    74 +0x128 0x005a8310 accepted base Stores a byte into the byte table at +0x190 of the object, indexed by a 
//    75 +0x12c 0x005a8330 accepted base Reads the byte at +0x190 + index (index is a signed char) into the byte 
//    76 +0x130 0x005adbd0 accepted 9eb8 Queries the sound buffer with the given index (arg & 0xffff, pointer tab
//    77 +0x134 0x005adb30 accepted 9c80 Slots 0x40 / 0x44 of the 3D sound buffer (IDirectSound3DBuffer::SetMaxDi
//    78 +0x138 0x005adba0 accepted 9c80 Runs 0x005a9410, then when the state at +0x4c is 4 calls the COM-style m
//    79 +0x13c 0x005a8930 accepted base Sets the byte at +0x3d of the object to 1 and returns 0.
//    80 +0x140 0x005a8940 accepted base Hangs forever (`jmp $`) when the byte at +0x3c is 1; otherwise clears th
//    81 +0x144 0x005a8810 todo     base 
//    82 +0x148 0x005a87d0 accepted base Runs the empty hook 0x005ae990, asks the object (virtual slot 0x08) whet
//    83 +0x14c 0x005a8600 accepted base Calls PrioritySlots_Allocate (0x005b1f80) on the object at +4 with the s
//    84 +0x150 0x005a8710 todo     base 
//    85 +0x154 0x005b4090 accepted 9eb8 Stores the argument at +0x44, then calls virtual method 0xe4 / 4 of the 
//    86 +0x158 0x005b40b0 accepted 9eb8 The method is entered with ecx = vtable pointer, edx = the argument and 
//    87 +0x15c 0x005b3d30 accepted 9eb8 
//    88 +0x160 0x005b3d50 accepted 9eb8 Sets the bytes at +0x194 and +0x195 of the object to 1 and returns 0.
//    89 +0x164 0x005b3d70 accepted 9eb8 Clears the byte at +0x194 of the object and returns 0.
//    90 +0x168 0x005b3d80 accepted 9eb8 Sets the byte at +0x194 of the object to 1 and returns 0.
//    91 +0x16c 0x005b3d90 accepted 9eb8 Clears the byte at +0x195, calls virtual slot 0xb4 on the object (no arg
//    92 +0x170 0x005b3db0 accepted 9eb8 Sets the byte at +0x195 of the object to 1 and returns 0.
//    93 +0x174 0x005adf20 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//    94 +0x178 0x005adf90 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//    95 +0x17c 0x005ae000 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//    96 +0x180 0x005ae060 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//    97 +0x184 0x005ae0c0 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//    98 +0x188 0x005ade50 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//    99 +0x18c 0x005adec0 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//   100 +0x190 0x005adde0 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//   101 +0x194 0x005ae120 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//   102 +0x198 0x005ae180 accepted 9c80 Sends the 4-byte argument to the property set object at +0x284 (IKsPrope
//   103 +0x19c 0x005ae1e0 accepted 9c80 IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0
//   104 +0x1a0 0x005ae240 accepted 9c80 Returns true (1) in eax and pops one stack argument: `mov eax, 1; ret 4`
#ifndef GP4_TYPES_CAAUDIODRIVERDX8EAX_H
#define GP4_TYPES_CAAUDIODRIVERDX8EAX_H

#include <stddef.h>
#include <stdint.h>

struct IDirectSound3DListener;
struct IDirectSoundBuffer8;
struct IDirectSound3DBuffer;
struct Class_005f9e28;

#pragma pack(push, 1)
// SIZE 0x290
struct CAAudioDriverDX8EAX {
    const uint32_t* vtable;  // 0x000 confirmed: 0x005a8280 (r), 0x005a8360 (r), 0x005a84a0 (r), 0x005a87d0 (r) +21 | 0x005f9a40 / 0x005f9eb8 / 0x005f9c80, stored by the three constructors in turn
    void* unk_004;  // 0x004 provisional | specs: sound_005f9eb8 (ptr, channel object via 0x005b2190) and sndeng_005ac7a0 (u32)
    uint32_t unk_008;  // 0x008 provisional | specs: sndeng_005ac7a0 (u32)
    void* link_00c;  // 0x00c confirmed: 0x005a8620 (r), 0x005a8650 (r), 0x005a8670 (r), 0x005a8690 (r) +3 | per-file Link/Inner/Sink pointer types
    Class_005f9e28* object_010;  // 0x010 provisional | the 0x005f9eb8 constructor 0x005b2b70 (todo) allocates 0x34 and runs Class_005f9e28's ctor 0x005ae9c0 into it; specs: sndeng_005ac7a0 (u32)
    uint32_t* table_014;  // 0x014 confirmed: 0x005a94c0 (r), 0x005a9560 (w), 0x005a95a0 (w), 0x005a9b10 (r) +2 | per-file Slots14/Table14
    void** entries_018;  // 0x018 confirmed: 0x005ad930 (r), 0x005ad990 (r), 0x005ae530 (r) | per-file Entries18/Items18
    uint8_t pad_01c[0x10];  // unknown
    uint8_t* channelFlags;  // 0x02c provisional | specs: sound_005f9eb8 (flag bytes [+0x2c][ch] in 0x005b3a50)
    uint8_t pad_030[0x6];  // unknown
    uint16_t channelCount;  // 0x036 confirmed: 0x005a84a0 (r), 0x005a94c0 (r), 0x005ae530 (r), 0x005ae8e0 (r) +1 | set by the base ctor 0x005a7f80 (mov [esi+0x36],di; specs: sndeng_005ac7a0)
    uint8_t pad_038[0x3];  // unknown
    uint8_t flag_03b;  // 0x03b confirmed: 0x005a85f0 (w)
    uint8_t busy;  // 0x03c confirmed: 0x005a85a0 (rw), 0x005a85d0 (w), 0x005a85e0 (w), 0x005a8940 (r) +2 | lock byte taken and released through slots +0xc (0x005a85a0) / +0x14 (0x005a85d0) (specs: sound_005f9eb8)
    uint8_t flag_03d;  // 0x03d confirmed: 0x005a8930 (w), 0x005a8940 (w)
    uint8_t pad_03e[0x2];  // unknown
    int32_t state_040;  // 0x040 confirmed: 0x005a8360 (r), 0x005a9260 (w), 0x005a9540 (r), 0x005a9560 (r) +2 | also read as uint32_t
    uint32_t unk_044;  // 0x044 confirmed: 0x005a8360 (w), 0x005b4090 (w)
    int32_t unk_048;  // 0x048 confirmed: 0x005a8380 (w), 0x005b40b0 (w)
    int32_t mode_04c;  // 0x04c confirmed: 0x005a8360 (r), 0x005a9260 (w), 0x005a9410 (r), 0x005a9560 (r) +9 | also read as uint32_t
    int32_t* table_050;  // 0x050 partial: only another width: 0x005a8710 (r)
    uint8_t pad_054[0x4];  // unknown
    uint8_t* table_058;  // 0x058 confirmed: 0x005ae940 (w)
    uint8_t* table_05c;  // 0x05c confirmed: 0x005ae940 (r)
    uint8_t pad_060[0x11];  // unknown
    uint8_t active_071;  // 0x071 confirmed: 0x005a9cf0 (r)
    uint16_t next_072;  // 0x072 confirmed: 0x005a9cf0 (rw)
    union {
        struct {
            uint8_t pad_074[0x80];  // unknown
            int32_t unk_0f4;  // 0x0f4 confirmed: 0x005a82f0 (w), 0x005a8300 (r)
            uint8_t pad_0f8[0x38];  // unknown
        };
        struct {
            uint8_t unk_074[0x8c];  // byte-block view +0x74..+0xff, passed to 0x005a9950 by 0x005a94c0
            uint32_t unk_100[12];  // dword view +0x100..+0x12f: copied from block_130 by 0x005a9410 and passed as arguments by 0x005a94c0
        };
    };
    int32_t block_130[12];  // 0x130 confirmed: 0x005a92b0 (w), 0x005a92e0 (r), 0x005a9310 (w), 0x005a9340 (r) +3 | 0x130..0x15c, twelve dwords declared one by one by the same two methods
    uint8_t pad_160[0x30];  // unknown
    uint8_t byteTable[0x14];  // 0x190 partial | indexed by a signed char by 0x005a8310 (w) / 0x005a8330 (r), declared there as uint8_t[0x80]; 0x194/0x195 are read directly by 0x005b3d30.. and 0x1a4 is a separate int32, so at most 0x14 bytes
    int32_t unk_1a4;  // 0x1a4 confirmed: 0x005ad380 (r); multi-field: variable index by 0x005a8310 (uint8_t[0x80] at +0x190); multi-field: variable index by 0x005a8330 (uint8_t[0x80] at +0x190) | specs: sndeng_005ac7a0 (ptr)
    uint8_t pad_1a8[0x24];  // unknown
    void* object_1cc;  // 0x1cc confirmed: 0x005b2b70 (w), 0x005b3a20 (r); multi-field: variable index by 0x005a8310 (uint8_t[0x80] at +0x190); multi-field: variable index by 0x005a8330 (uint8_t[0x80] at +0x190) | specs: sndeng_005ac7a0 (ptr)
    IDirectSound3DListener* listener;  // 0x1d0 confirmed: 0x005adba0 (r), 0x005b3b20 (r), 0x005b3b80 (r), 0x005b3be0 (r) +3; multi-field: variable index by 0x005a8310 (uint8_t[0x80] at +0x190); multi-field: variable index by 0x005a8330 (uint8_t[0x80] at +0x190) | declared IDirectSound3DListener* by 4 methods
    uint8_t pad_1d4[0x88];  // unknown
    IDirectSoundBuffer8** buffers;  // 0x25c confirmed: 0x005ad730 (r), 0x005ad8b0 (r), 0x005ad930 (r), 0x005ad990 (r) +8 | per channel; GetStatus through slot +0x130 (0x005adbd0)
    IDirectSound3DBuffer** buffers3d;  // 0x260 confirmed: 0x005ad7b0 (r), 0x005ad830 (r), 0x005adb30 (r), 0x005b2b70 (rw) +3 | per channel
    uint32_t unk_264;  // 0x264 confirmed: 0x005ad7b0 (r), 0x005ad830 (r), 0x005adb30 (r), 0x005b2b70 (w) +3 | also int32_t
    uint8_t pad_268[0xc];  // unknown
    uint8_t flag_274;  // 0x274 confirmed: 0x005adde0 (r), 0x005ade50 (r), 0x005adec0 (r), 0x005adf20 (r) +10
    uint8_t pad_275[0x3];  // unknown
    void* unk_278;  // 0x278 provisional | specs: sndeng_005ac7a0 (ptr)
    uint8_t pad_27c[0x8];  // unknown
    void* eaxListener;  // 0x284 confirmed: 0x005adde0 (r), 0x005ade50 (r), 0x005adec0 (r), 0x005adf20 (r) +7 | pEAXListener: the null check in 0x005ae270 (string above); per-file PropertySet284 (an EAX property-set interface; type not recovered)
    uint8_t unk_288;  // 0x288 confirmed: 0x005ac7a0 (w); also decl in 0x005adde0, 0x005ade50, 0x005adec0, 0x005adf20 +7
    uint8_t flag_289;  // 0x289 confirmed: 0x005adde0 (r), 0x005ade50 (r), 0x005adec0 (r), 0x005adf20 (r) +7
    uint8_t pad_28a[0x6];  // unknown
};
#pragma pack(pop)

static_assert(offsetof(CAAudioDriverDX8EAX, vtable) == 0x0, "CAAudioDriverDX8EAX::vtable");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_004) == 0x4, "CAAudioDriverDX8EAX::unk_004");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_008) == 0x8, "CAAudioDriverDX8EAX::unk_008");
static_assert(offsetof(CAAudioDriverDX8EAX, link_00c) == 0xc, "CAAudioDriverDX8EAX::link_00c");
static_assert(offsetof(CAAudioDriverDX8EAX, object_010) == 0x10, "CAAudioDriverDX8EAX::object_010");
static_assert(offsetof(CAAudioDriverDX8EAX, table_014) == 0x14, "CAAudioDriverDX8EAX::table_014");
static_assert(offsetof(CAAudioDriverDX8EAX, entries_018) == 0x18, "CAAudioDriverDX8EAX::entries_018");
static_assert(offsetof(CAAudioDriverDX8EAX, channelFlags) == 0x2c, "CAAudioDriverDX8EAX::channelFlags");
static_assert(offsetof(CAAudioDriverDX8EAX, channelCount) == 0x36, "CAAudioDriverDX8EAX::channelCount");
static_assert(offsetof(CAAudioDriverDX8EAX, flag_03b) == 0x3b, "CAAudioDriverDX8EAX::flag_03b");
static_assert(offsetof(CAAudioDriverDX8EAX, busy) == 0x3c, "CAAudioDriverDX8EAX::busy");
static_assert(offsetof(CAAudioDriverDX8EAX, flag_03d) == 0x3d, "CAAudioDriverDX8EAX::flag_03d");
static_assert(offsetof(CAAudioDriverDX8EAX, state_040) == 0x40, "CAAudioDriverDX8EAX::state_040");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_044) == 0x44, "CAAudioDriverDX8EAX::unk_044");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_048) == 0x48, "CAAudioDriverDX8EAX::unk_048");
static_assert(offsetof(CAAudioDriverDX8EAX, mode_04c) == 0x4c, "CAAudioDriverDX8EAX::mode_04c");
static_assert(offsetof(CAAudioDriverDX8EAX, table_050) == 0x50, "CAAudioDriverDX8EAX::table_050");
static_assert(offsetof(CAAudioDriverDX8EAX, table_058) == 0x58, "CAAudioDriverDX8EAX::table_058");
static_assert(offsetof(CAAudioDriverDX8EAX, table_05c) == 0x5c, "CAAudioDriverDX8EAX::table_05c");
static_assert(offsetof(CAAudioDriverDX8EAX, active_071) == 0x71, "CAAudioDriverDX8EAX::active_071");
static_assert(offsetof(CAAudioDriverDX8EAX, next_072) == 0x72, "CAAudioDriverDX8EAX::next_072");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_0f4) == 0xf4, "CAAudioDriverDX8EAX::unk_0f4");
static_assert(offsetof(CAAudioDriverDX8EAX, block_130) == 0x130, "CAAudioDriverDX8EAX::block_130");
static_assert(offsetof(CAAudioDriverDX8EAX, byteTable) == 0x190, "CAAudioDriverDX8EAX::byteTable");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_1a4) == 0x1a4, "CAAudioDriverDX8EAX::unk_1a4");
static_assert(offsetof(CAAudioDriverDX8EAX, object_1cc) == 0x1cc, "CAAudioDriverDX8EAX::object_1cc");
static_assert(offsetof(CAAudioDriverDX8EAX, listener) == 0x1d0, "CAAudioDriverDX8EAX::listener");
static_assert(offsetof(CAAudioDriverDX8EAX, buffers) == 0x25c, "CAAudioDriverDX8EAX::buffers");
static_assert(offsetof(CAAudioDriverDX8EAX, buffers3d) == 0x260, "CAAudioDriverDX8EAX::buffers3d");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_264) == 0x264, "CAAudioDriverDX8EAX::unk_264");
static_assert(offsetof(CAAudioDriverDX8EAX, flag_274) == 0x274, "CAAudioDriverDX8EAX::flag_274");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_278) == 0x278, "CAAudioDriverDX8EAX::unk_278");
static_assert(offsetof(CAAudioDriverDX8EAX, eaxListener) == 0x284, "CAAudioDriverDX8EAX::eaxListener");
static_assert(offsetof(CAAudioDriverDX8EAX, unk_288) == 0x288, "CAAudioDriverDX8EAX::unk_288");
static_assert(offsetof(CAAudioDriverDX8EAX, flag_289) == 0x289, "CAAudioDriverDX8EAX::flag_289");
static_assert(sizeof(CAAudioDriverDX8EAX) == 0x290, "sizeof CAAudioDriverDX8EAX");

#endif  // GP4_TYPES_CAAUDIODRIVERDX8EAX_H
