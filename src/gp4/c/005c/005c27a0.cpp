#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MenuFileFindData {
    uint32_t Attrib;
    uint32_t TimeCreate;
    uint32_t TimeAccess;
    uint32_t TimeWrite;
    uint32_t Size;
    char Name[260];
};
#pragma pack(pop)

static_assert(sizeof(MenuFileFindData) == 0x118, "CRT finddata size");

#define MenuFileCopyBuffers GP4_ARRAY(uint32_t, 0x00b47674)
#define MenuFileAllocations GP4_ARRAY(uint32_t, 0x00b47694)
#define MenuFileSizes GP4_ARRAY(uint32_t, 0x00b476b4)
#define MenuFilePositions GP4_ARRAY(uint32_t, 0x00b476d4)
#define MenuFileFlags GP4_ARRAY(uint8_t, 0x00b476f4)
#define MenuFileHandles GP4_ARRAY(uint32_t, 0x00b476fc)
#define MenuFileWriteModes GP4_ARRAY(uint8_t, 0x00b4771c)

// Opens a file into the first free slot of the menu file table: takes its size from the CRT's findfirst,
// opens it from the wad or the disk and allocates a buffer of that size; unless the mode starts with 'w' it
// reads the whole file into the buffer and closes it. Returns the slot number + 1, or 0 on failure.
// Callers can read edx after the call, so one register file is carried through the callees.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005c27a0
void __cdecl MenuFile_OpenToMemory(gp4::Regs* r, const char* path, const char* mode) {
    const uint32_t pathArg = reinterpret_cast<uint32_t>(path);
    MenuFileFindData find;

    const uint32_t nameArgs[1] = {pathArg};
    gp4::call_regs_stdcall(0x0046b070, *r, nameArgs);
    const uint32_t findArgs[2] = {r->eax, reinterpret_cast<uint32_t>(&find)};
    gp4::call_regs_stdcall(0x0046b360, *r, findArgs);
    const uint32_t findHandle[1] = {r->eax};
    gp4::call_regs_stdcall(0x0046b380, *r, findHandle);

    const uint32_t size = find.Size;
    if (size == 0) {
        r->eax = 0;
        return;
    }
    uint32_t slot = 0;
    while (MenuFileAllocations[slot] != 0) {
        ++slot;
    }
    MenuFileWriteModes[slot] = 0;
    if (mode[0] == 'w') {
        MenuFileWriteModes[slot] = 1;
    }

    const uint32_t openArgs[2] = {pathArg, reinterpret_cast<uint32_t>(mode)};
    gp4::call_regs_stdcall(0x0046b1a0, *r, openArgs);
    MenuFileHandles[slot] = r->eax;
    if (r->eax == 0) {
        return;
    }
    const uint32_t sizeArg[1] = {size};
    gp4::call_regs_cdecl(0x00446a40, *r, sizeArg);
    const uint32_t memory = r->eax;
    const uint8_t writeMode = MenuFileWriteModes[slot];
    MenuFileAllocations[slot] = memory;
    MenuFileCopyBuffers[slot] = memory;
    MenuFileSizes[slot] = size;
    MenuFileFlags[slot] = 0;
    MenuFilePositions[slot] = 0;
    if (writeMode == 0) {
        const uint32_t readArgs[4] = {memory, size, 1, MenuFileHandles[slot]};
        gp4::call_regs_stdcall(0x0046b390, *r, readArgs);
        r->edx = MenuFileHandles[slot];
        const uint32_t closeArgs[1] = {r->edx};
        gp4::call_regs_stdcall(0x0046b280, *r, closeArgs);
    }
    r->eax = slot + 1;
}
GP4_IMPL(0x005c27a0, MenuFile_OpenToMemory, "regs(edx:u32, arg0:u32{=0x64508c}, arg1:ptr[4]:{0:u32{=0x6272,0x6277}}) -> (eax, edx); globals=fuzz:i32; gfields={0x00b47694:u32{=0,1},0x00b47698:u32{=0,1},0x00b4769c:u32{=0},0x00a05c28:u32{=0},0x00a05c38:u32{=0}}; files={*!:buf[0x40]:{0*0x40:u8}}")
