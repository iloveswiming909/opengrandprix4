#include <gp4/gp4.h>

#define DAT_007ab183 GP4_GLOBAL(uint8_t, 0x007ab183)
#define DAT_007ab186 GP4_GLOBAL(uint8_t, 0x007ab186)
#define DAT_007ab187 GP4_GLOBAL(uint8_t, 0x007ab187)
#define DAT_007ab188 GP4_GLOBAL(uint8_t, 0x007ab188)
#define DAT_007ab189 GP4_GLOBAL(uint8_t, 0x007ab189)
#define DAT_007ab18a GP4_GLOBAL(uint8_t, 0x007ab18a)
#define DAT_007ab18b GP4_GLOBAL(uint8_t, 0x007ab18b)
#define DAT_007ab18c GP4_GLOBAL(uint8_t, 0x007ab18c)
#define DAT_007ab18d GP4_GLOBAL(uint8_t, 0x007ab18d)
#define DAT_007ab18e GP4_GLOBAL(uint8_t, 0x007ab18e)
#define DAT_007ab18f GP4_GLOBAL(uint8_t, 0x007ab18f)
#define DAT_007ab190 GP4_GLOBAL(uint8_t, 0x007ab190)
#define DAT_007ab191 GP4_GLOBAL(uint8_t, 0x007ab191)
#define DAT_007ab192 GP4_GLOBAL(uint8_t, 0x007ab192)
#define DAT_007ab193 GP4_GLOBAL(uint8_t, 0x007ab193)
#define DAT_007ab194 GP4_GLOBAL(uint8_t, 0x007ab194)
#define DAT_007ab196 GP4_GLOBAL(uint8_t, 0x007ab196)
#define DAT_007ab197 GP4_GLOBAL(uint8_t, 0x007ab197)
#define DAT_007ab198 GP4_GLOBAL(uint8_t, 0x007ab198)
#define DAT_007ab199 GP4_GLOBAL(uint8_t, 0x007ab199)
#define DAT_007ab19a GP4_GLOBAL(uint8_t, 0x007ab19a)

// Copies the fixed audio settings bytes and then the NUL-terminated language name into the object.
// FUNCTION: GP4 0x004cb590
void __cdecl CF1AudioDataTransfer_FillSettings(gp4::Regs* r) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    self[0x17a4] = DAT_007ab183;
    self[0x17a5] = DAT_007ab186;
    self[0x17a6] = DAT_007ab187;
    self[0x17a7] = DAT_007ab188;
    self[0x17a8] = DAT_007ab189;
    self[0x17a9] = DAT_007ab18a;
    self[0x17aa] = DAT_007ab18b;
    self[0x17ab] = DAT_007ab18c;
    self[0x17ac] = DAT_007ab18d;
    self[0x17ad] = DAT_007ab18e;
    self[0x17ae] = DAT_007ab18f;
    self[0x17af] = DAT_007ab190;
    self[0x17b0] = DAT_007ab191;
    self[0x17b1] = DAT_007ab192;
    self[0x17b2] = DAT_007ab196;
    self[0x17b3] = DAT_007ab193;
    self[0x17b4] = DAT_007ab194;
    self[0x17b5] = DAT_007ab197;
    self[0x17b6] = DAT_007ab198;
    self[0x17b7] = DAT_007ab199;
    self[0x17b8] = DAT_007ab19a;

    char* source = reinterpret_cast<char*>(gp4::cdecl_<0x0051ad9b, uint32_t>());
    const uint32_t target = r->ecx + 0x17b9;
    const uint32_t target_minus_source = target - reinterpret_cast<uint32_t>(source);
    char c;
    do {
        c = *source;
        *reinterpret_cast<char*>(reinterpret_cast<uint32_t>(source) + target_minus_source) = c;
        ++source;
    } while (c != '\0');

    r->eax = reinterpret_cast<uint32_t>(source);
    r->ecx = r->ecx & 0xffffff00u;
    r->edx = target_minus_source;
    r->eflags = (r->eflags & ~(0x001u | 0x004u | 0x010u | 0x040u | 0x080u | 0x800u)) | 0x004u | 0x040u;
}
GP4_IMPL(0x004cb590, CF1AudioDataTransfer_FillSettings, "regs(ecx:ptr[0x100]:bytes) -> ()")
