#include <gp4/gp4.h>

#pragma pack(push, 1)
// Recovery request queue entry (22 entries at 0x00a95ba0).
struct RecoveryRequest {
    uint32_t pos[4];
    int32_t carIndex;
    int32_t state;
};
// Per-car record (stride 0x38) at 0x00a95dd8.
struct RecoveryCarRecord {
    int32_t activeCrew;   // negative when no crew is assigned
    uint32_t pos[4];
    uint8_t Unknown14[0x24];
};
// Active crew record (stride 0x18) at 0x00a95a10.
struct RecoveryCrew {
    uint8_t Unknown00;
    uint8_t requested;
    uint8_t Unknown02[2];
    int32_t timer;
    uint8_t Unknown08[0x10];
};
#pragma pack(pop)

#define g_aRecoveryQueue GP4_ARRAY(RecoveryRequest, 0x00a95ba0)
#define g_aRecoveryCars GP4_ARRAY(RecoveryCarRecord, 0x00a95dd8)
#define g_aRecoveryCrews GP4_ARRAY(RecoveryCrew, 0x00a95a10)
#define g_nRecoveryReq_QueueHead GP4_GLOBAL(int32_t, 0x00a96b10)
#define g_nRecoveryReq_QueueTail GP4_GLOBAL(int32_t, 0x00a96b14)

static __forceinline void FillRequest(RecoveryRequest& req, int car) {
    req.pos[0] = g_aRecoveryCars[car].pos[0];
    req.pos[1] = g_aRecoveryCars[car].pos[1];
    req.pos[2] = g_aRecoveryCars[car].pos[2];
    req.pos[3] = g_aRecoveryCars[car].pos[3];
    req.carIndex = car;
    req.state = 0;
}

// FUNCTION: GP4 0x004e5900
void __cdecl RecoveryCrew_RequestForCar(int car) {
    const int crew = g_aRecoveryCars[car].activeCrew;
    if (crew >= 0) {
        g_aRecoveryCrews[crew].requested = 1;
        g_aRecoveryCrews[crew].timer = 0;
        return;
    }
    const int head = g_nRecoveryReq_QueueHead;
    const int tail = g_nRecoveryReq_QueueTail;
    int found = -1;
    for (int i = head; i != tail; i = (i + 1) % 22) {
        if (g_aRecoveryQueue[i].carIndex == car) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        FillRequest(g_aRecoveryQueue[found], car);
        return;
    }
    if (tail % 22 != head - 1) {
        FillRequest(g_aRecoveryQueue[tail], car);
        g_nRecoveryReq_QueueTail = (tail + 1) % 22;
    }
}
GP4_IMPL(0x004e5900, RecoveryCrew_RequestForCar, "cdecl(i32[0..3]) -> void; globals=fuzz:i32; gfields={0x00a95dd8*4/56:i32{=0xffffffff,0xfffffffe,0,5,21}, 0x00a95b98:i32[0..3], 0x00a95bb0*22/24:i32[0..3], 0x00a96b10:i32[-1..21], 0x00a96b14:i32[0..21]}")
