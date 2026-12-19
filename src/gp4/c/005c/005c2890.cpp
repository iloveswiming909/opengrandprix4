#include <gp4/gp4.h>

// Copies up to size*count bytes from the stream cursor of buffer `handle` into dest, clamped to the bytes
// left (setting the end flag); advances cursor and position. Returns bytes copied (0 when handle is closed).
static __declspec(noinline) uint32_t StreamRead(gp4::Regs* r, uint8_t* dest, int32_t size, int32_t count,
                                                int32_t handle) {
    uint32_t n = static_cast<uint32_t>(size * count);
    int32_t* pos = &GP4_ARRAY(int32_t, 0x00b476d0)[handle];
    int32_t limit = GP4_ARRAY(int32_t, 0x00b476b0)[handle];
    if (*pos + static_cast<int32_t>(n) >= limit) {
        n = static_cast<uint32_t>(limit - *pos);
        GP4_ARRAY(uint8_t, 0x00b476f3)[handle] = 1;
    }
    const uint8_t** cursor = &GP4_ARRAY(const uint8_t*, 0x00b47670)[handle];
    const uint8_t* src = *cursor;
    uint32_t q = n >> 2;
    uint32_t* d4 = reinterpret_cast<uint32_t*>(dest);
    const uint32_t* s4 = reinterpret_cast<const uint32_t*>(src);
    for (uint32_t i = 0; i < q; i++) d4[i] = s4[i];
    for (uint32_t i = q * 4; i < n; i++) dest[i] = src[i];
    *cursor = src + n;
    *pos += static_cast<int32_t>(n);
    r->ecx = static_cast<uint32_t>(*pos);
    r->edx = reinterpret_cast<uint32_t>(cursor);
    return n;
}

// FUNCTION: GP4 0x005c2890
void __cdecl Stream_ReadBuffer(gp4::Regs* r, uint8_t* dest, int32_t size, int32_t count, int32_t handle) {
    if (GP4_ARRAY(uint8_t, 0x00b4771b)[handle] != 0) {
        r->eax = 0;
        r->edx = static_cast<uint32_t>(handle);
        return;
    }
    r->eax = StreamRead(r, dest, size, count, handle);
}
GP4_IMPL(0x005c2890, Stream_ReadBuffer, "regs(eax:u32, ecx:u32, edx:u32, arg0:ptr[0x400]:bytes, arg1:i32[0..16], arg2:i32[0..16], arg3:i32[0..3]) -> (eax, ecx, edx); pop=0; gfields={0x00b4771b*4/1:u8{=0,0,1}, 0x00b476b0*4/4:i32[0x40..0x100], 0x00b476d0*4/4:i32[0..0x40], 0x00b47670*4/4:ptr[0x1000]:bytes}")
