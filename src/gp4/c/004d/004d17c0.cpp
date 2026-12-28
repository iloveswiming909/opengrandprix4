#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_004d17c0 {
    uint8_t Unknown00[0x70];
    char CdDriveLetter;
};

struct DriveSearchFrame {
    char letter[4];
    uint32_t drives;
    char path[256];
    uint8_t findData[320];
};
#pragma pack(pop)

#define g_bSysCfg_InstallLevel GP4_GLOBAL(uint8_t, 0x008339ae)

typedef uint32_t(__stdcall* GetLogicalDrives_t)();
typedef uint32_t(__stdcall* GetDriveTypeA_t)(const char*);
typedef void*(__stdcall* FindFirstFileA_t)(const char*, void*);

// Inlined copy of Music_CheckDriveLetterForTk1St1 (the first twelve drives). Only letter[0] is
// written: the original copies the slot as a string and relies on a zero in letter[1].
static __forceinline bool CheckDriveLetter(Unknown_004d17c0* self, DriveSearchFrame& frame,
                                           char letter, uint32_t mask) {
    frame.letter[0] = letter;
    int i = 0;
    char c;
    do {
        c = frame.letter[i];
        frame.path[i] = c;
        i++;
    } while (c != 0);
    memcpy(frame.path + strlen(frame.path), GP4_ARRAY(const char, 0x006602a0), 3);
    if (frame.drives & mask) {
        if (GP4_IAT(GetDriveTypeA_t, 0x005f0230)(frame.path) == 5) {
            memcpy(frame.path + strlen(frame.path), GP4_ARRAY(const char, 0x0066028c), 17);
            if (GP4_IAT(FindFirstFileA_t, 0x005f0234)(frame.path, frame.findData) != (void*)-1) {
                self->CdDriveLetter = letter;
                return true;
            }
        }
    }
    return false;
}

// Looks for sound\PC\tk1.st1 on every CD-ROM drive, D to Z and then A to C, and keeps the letter.
// Name: provisional, from gp4-decomp by deoka31.
// The spec's stackfill=0 stands for the one local the original reads without writing it, the byte
// after the drive letter: any other value there puts stack residue in the path, and a slot without
// a zero makes the string copy run off the stack. Nothing else depends on it.
// FUNCTION: GP4 0x004d17c0
bool __fastcall Music_FindCdDriveWithTk1St1(Unknown_004d17c0* self) {
    self->CdDriveLetter = 0;
    if (g_bSysCfg_InstallLevel < 3) {
        DriveSearchFrame frame;
        frame.drives = GP4_IAT(GetLogicalDrives_t, 0x005f022c)();
        if (CheckDriveLetter(self, frame, 'D', 0x8)) return true;
        if (CheckDriveLetter(self, frame, 'E', 0x10)) return true;
        if (CheckDriveLetter(self, frame, 'F', 0x20)) return true;
        if (CheckDriveLetter(self, frame, 'G', 0x40)) return true;
        if (CheckDriveLetter(self, frame, 'H', 0x80)) return true;
        if (CheckDriveLetter(self, frame, 'I', 0x100)) return true;
        if (CheckDriveLetter(self, frame, 'J', 0x200)) return true;
        if (CheckDriveLetter(self, frame, 'K', 0x400)) return true;
        if (CheckDriveLetter(self, frame, 'L', 0x800)) return true;
        if (CheckDriveLetter(self, frame, 'M', 0x1000)) return true;
        if (CheckDriveLetter(self, frame, 'N', 0x2000)) return true;
        if (CheckDriveLetter(self, frame, 'O', 0x4000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'P', 0x8000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'Q', 0x10000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'R', 0x20000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'S', 0x40000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'T', 0x80000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'U', 0x100000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'V', 0x200000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'W', 0x300000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'X', 0x400000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'Y', 0x800000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'Z', 0x1000000)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'A', 0x1)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'B', 0x2)) return true;
        if (gp4::thiscall_<0x004d16f0, bool>(self, frame.drives, 'C', 0x4)) return true;
    }
    return false;
}
GP4_IMPL(0x004d17c0, Music_FindCdDriveWithTk1St1,
         "thiscall(ptr[0x100]:bytes) -> u8; stackfill=0; cases=1000; wall=1800; gfields={0x008339ae:u8[0..4]}")
