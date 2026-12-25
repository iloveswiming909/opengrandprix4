#include <gp4/gp4.h>

typedef int (__stdcall* QpcFn_00507410)(void* counter);
typedef int (__stdcall* SendFn_00507410)(void* self, uint32_t from, uint32_t to, uint32_t flags, void* data,
                                         uint32_t size);

#define g_nNetPacketLen GP4_GLOBAL(uint32_t, 0x007a97ac)
#define g_abNetPacketBuf GP4_ARRAY(uint8_t, 0x007a97b0)
#define DAT_00aa2448 GP4_ARRAY(uint8_t, 0x00aa2448)
#define DAT_00aa2450 GP4_ARRAY(uint8_t, 0x00aa2450)
#define DAT_00aa2d08 GP4_ARRAY(uint8_t, 0x00aa2d08)
#define DAT_00b1b8c0 GP4_ARRAY(uint8_t, 0x00b1b8c0)
#define g_dwNet_LocalPlayerId GP4_GLOBAL(uint32_t, 0x00b1bb40)
#define DAT_00b1bb4c GP4_GLOBAL(void**, 0x00b1bb4c)
#define DAT_00b1bb5c GP4_GLOBAL(int32_t, 0x00b1bb5c)

// Sends the packet buffer through the DirectPlay object (slot +0x68, Send) to `to`, guaranteed when
// `guaranteed` is non-zero, and timestamps the attempt. Returns 1 and counts it on success.
// FUNCTION: GP4 0x00507410
int __stdcall DPlay_SendPacketToAll(uint32_t to, int guaranteed) {
    const QpcFn_00507410 qpc = GP4_IAT(QpcFn_00507410, 0x005f0254);
    int result = 0;
    qpc(DAT_00aa2d08);
    qpc(DAT_00aa2448);
    void** dplay = DAT_00b1bb4c;
    const uint32_t flags = guaranteed != 0;
    if (dplay != nullptr) {
        SendFn_00507410 send = reinterpret_cast<SendFn_00507410>(reinterpret_cast<void**>(*dplay)[0x68 / 4]);
        const int hr = send(dplay, g_dwNet_LocalPlayerId, to, flags, g_abNetPacketBuf, g_nNetPacketLen);
        qpc(DAT_00aa2450);
        result = hr == 0;
        if (result) {
            DAT_00b1bb5c++;
            qpc(DAT_00b1b8c0);
        }
    }
    return result;
}
// The Send slot is stood in for by the emulator's IDirect3DDevice8 slot +0x68 (same stack arity; its
// last argument is an out pointer, hence the packet length is pinned to a writable address).
GP4_IMPL(0x00507410, DPlay_SendPacketToAll, "stdcall(i32, i32{0,1,0xffffffff}) -> i32; gfields={0x00b1bb4c:nptr[16]:com=IDirect3DDevice8, 0x007a97ac:u32{=0x00b1c800,0x00b1c840}, 0x00b1bb40:u32, 0x00b1bb5c:u32}")
