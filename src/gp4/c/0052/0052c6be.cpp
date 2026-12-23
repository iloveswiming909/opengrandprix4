#include <gp4/gp4.h>

// One group of choice texts: for each choice i the table entry receives the current output position,
// the text with the next id is appended there, the joystick input name follows when i is the choice
// found for the function, and the string is handed to the GUI through Hand.
template <uint32_t Hand, int Count>
static __forceinline void BuildChoiceGroup(gp4::Regs& r, uint32_t idTable, uint32_t selected, uint32_t inputCode) {
    r.ebx = idTable;
    r.ecx = 0;
    do {
        *reinterpret_cast<uint32_t*>(r.edx) = r.edi;
        r.ebp = r.edi;
        r.edx += 4;
        r.esi = *reinterpret_cast<const uint32_t*>(r.ebx);
        r.ebx += 4;
        gp4::call_regs(0x0054d798, r);
        if ((uint8_t)r.ecx == GP4_GLOBAL(uint8_t, selected)) {
            r.eax = (r.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, inputCode);
            gp4::call_regs(0x0052c9e1, r);
        }
        *reinterpret_cast<uint8_t*>(r.edi) = 0;
        gp4::stdcall_<Hand, uint8_t>(r.ecx, r.ebp);
        r.edi++;
        r.ecx++;
    } while (r.ecx != Count);
}

// Looks the stored input code up in a code/choice table and stores the choice number.
static __forceinline void FindChoice(gp4::Regs& r, uint32_t table, uint32_t inputCode, uint32_t selected) {
    r.ebx = table;
    r.eax = (r.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, inputCode);
    gp4::call_regs(0x0052ca1b, r);
    GP4_GLOBAL(uint8_t, selected) = (uint8_t)r.eax;
}

// Builds the choice texts (keys / joystick axis or button name) for the control functions into the
// buffer at 0x0081da97, records their addresses in the text table from id 0xc12 and hands them to the
// GUI (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052c6be
void __cdecl ControlsMenu_BuildDeviceChoiceTexts() {
    gp4::Regs r = {};
    r.edx = 0x00835846u + 0xc12u * 4u;
    r.edi = 0x0081da97u;

    FindChoice(r, 0x0081d698, 0x0081d60f, 0x0081d606);
    gp4::stdcall_<0x004fcec0, int>((uint32_t)GP4_GLOBAL(uint8_t, 0x0081d615));
    BuildChoiceGroup<0x004fcee0, 3>(r, 0x0081d95b, 0x0081d606, 0x0081d60f);

    FindChoice(r, 0x0081d6b3, 0x0081d610, 0x0081d607);
    BuildChoiceGroup<0x004fcf00, 3>(r, 0x0081d967, 0x0081d607, 0x0081d610);

    FindChoice(r, 0x0081d70e, 0x0081d611, 0x0081d608);
    FindChoice(r, 0x0081d84e, 0x0081d62e, 0x0081d60c);
    BuildChoiceGroup<0x004fcf20, 3>(r, 0x0081d973, 0x0081d608, 0x0081d611);

    FindChoice(r, 0x0081d769, 0x0081d612, 0x0081d609);
    BuildChoiceGroup<0x004fcf40, 3>(r, 0x0081d97f, 0x0081d609, 0x0081d612);

    FindChoice(r, 0x0081d7c4, 0x0081d613, 0x0081d60a);
    BuildChoiceGroup<0x004fcf60, 4>(r, 0x0081d98b, 0x0081d60a, 0x0081d613);

    FindChoice(r, 0x0081d809, 0x0081d614, 0x0081d60b);
    BuildChoiceGroup<0x004fcf80, 4>(r, 0x0081d99b, 0x0081d60b, 0x0081d614);

    BuildChoiceGroup<0x004fcfa0, 3>(r, 0x0081d9ab, 0x0081d60c, 0x0081d62e);

    FindChoice(r, 0x0081d84e, 0x0081d62f, 0x0081d60d);
    BuildChoiceGroup<0x004fcfc0, 3>(r, 0x0081d9b7, 0x0081d60d, 0x0081d62f);

    FindChoice(r, 0x0081d84e, 0x0081d630, 0x0081d60e);
    BuildChoiceGroup<0x004fcfe0, 3>(r, 0x0081d9c3, 0x0081d60e, 0x0081d630);

    gp4::cdecl_<0x00502e90, int>();
}
GP4_IMPL(0x0052c6be, ControlsMenu_BuildDeviceChoiceTexts, "cdecl() -> void; globals=layout=script_all_00835846; gfields={0x0081d60f*7/1:u8, 0x0081d62e*3/1:u8, 0x00b2dd0c:nptr[0x58]:bytes, 0x00b471c4:ptr[0x400]:{0x2f0:ptr[0x80]:{4:u32{=4,4,3}, 8:u32[0..40], 0x18:i32[0..8], 0x28:ptr[0x40]:u32[0..31]}}, 0x00b36ac8:u32[0..3], 0x00b3ab10:i32[0..3], 0x00b36b0c*32/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}, 0x0066b188:u32{=0,1}, 0x0066b194:u32{=0,1}, 0x0066b1a0:u32{=0}}")
