#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457260 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    uint8_t* Records1b4;  // array of 0x34-byte records
};
#pragma pack(pop)

// Applies the shader/object argument to the records of the mesh (0x34 bytes each, at +0x1b4 through 0x0045b4a0):
// all of them for index -1, else the one at the index. With the flag set the visibility pass 0x00458360 follows.
// Callers read edx, which is threaded through the callees (edx = index * 3 on the single-record path).
// FUNCTION: GP4 0x00457260
void __cdecl ApplyShaderToObject(gp4::Regs* r, uint32_t shader, int32_t index, uint32_t flag)
{
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    Unknown_00457260* self = reinterpret_cast<Unknown_00457260*>(c.ecx);
    uint8_t* records = self->Records1b4;
    if (records != nullptr) {
        if (index == -1) {
            uint32_t count = self->Count1b0;
            uint32_t i = 0;
            uint32_t offset = 0;
            if (count != 0) {
                do {
                    c.ecx = reinterpret_cast<uint32_t>(self->Records1b4) + offset;
                    const uint32_t a[1] = {shader};
                    gp4::call_regs_stdcall(0x0045b4a0, c, a);
                    count = self->Count1b0;
                    i++;
                    offset += 0x34;
                } while (i < count);
            }
            if ((flag & 0xffu) != 0u) {
                c.ecx = reinterpret_cast<uint32_t>(self);
                const uint32_t a[1] = {0xffffffffu};
                gp4::call_regs_stdcall(0x00458360, c, a);
            }
        } else if (index >= 0 && index < static_cast<int32_t>(self->Count1b0)) {
            c.edx = static_cast<uint32_t>(index) * 3u;
            c.ecx = reinterpret_cast<uint32_t>(records) + static_cast<uint32_t>(index) * 0x34u;
            const uint32_t a[1] = {shader};
            gp4::call_regs_stdcall(0x0045b4a0, c, a);
            if ((flag & 0xffu) != 0u) {
                c.ecx = reinterpret_cast<uint32_t>(self);
                const uint32_t b[1] = {static_cast<uint32_t>(index)};
                gp4::call_regs_stdcall(0x00458360, c, b);
            }
        }
    }
    r->edx = c.edx;
}
GP4_IMPL(0x00457260, ApplyShaderToObject, "regs(ecx:ptr[0x200]:{0x1b0:u32[1..4], 0x1b4:nptr[0xe0]:{8*4/0x34:ptr[0x20]:{0x14:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..7]}, 0x1b8:ptr[0x100]:bytes, 0x1ec:u32{=0}}, edx:u32, arg0:u32, arg1:i32{=-1,-1,0,1,2,3,4,-3}, arg2:u32{=0,1,0x100,0x101}) -> (edx); pop=12")
