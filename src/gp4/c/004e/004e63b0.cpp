#include <gp4/gp4.h>

#define QueueHead GP4_GLOBAL(int32_t, 0x00a96b10)
#define QueueTail GP4_GLOBAL(int32_t, 0x00a96b14)
#define NextSearchStart GP4_GLOBAL(int32_t, 0x00a96b18)
#define NumPitCrews GP4_GLOBAL(int32_t, 0x00aa1b20)
#define NumRecoveryCrews GP4_GLOBAL(int32_t, 0x00aa1b24)

// Drains the recovery-request queue (22 slots at 0xa95ba4, stride 0x18):
// requests whose type field (+0x10) is 1 are skipped, others are assigned to
// the next free recovery crew (records at 0xa95a10, stride 0x18, busy byte at
// +0), searching circularly from NextSearchStart and giving up when the
// search wraps back to the slot before the start. Assigning a crew stamps
// the car's recovery record (0xa95dd8, stride 0x38), sets the crew's state
// to 0x17 and target car, and copies the request fields into the crew record.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004e63b0
int __cdecl RecoveryCrew_AssignQueuedRequests()
{
    int head = QueueHead;
    if (head == QueueTail) {
        return QueueTail;
    }
    const int numRecovery = NumRecoveryCrews;
    int searchStart = NextSearchStart;
    for (;;) {
        if (GP4_ARRAY(int32_t, 0x00a95bb4)[head * 6] != 1) {
            int candidate = searchStart;
            if (candidate % numRecovery == (numRecovery + candidate - 1) % numRecovery) {
                return candidate / numRecovery;
            }
            for (;;) {
                if (GP4_ARRAY(uint8_t, 0x00a95a10)[candidate * 24] == 0) {
                    const int next = (candidate + 1) % numRecovery;
                    searchStart = next;
                    NextSearchStart = next;
                    if (candidate == -1) {
                        return (candidate + 1) / numRecovery;
                    }
                    const int car = GP4_ARRAY(int32_t, 0x00a95bb0)[head * 6];
                    GP4_ARRAY(int32_t, 0x00a95dd8)[car * 14] = candidate;
                    const int crewIndex = NumPitCrews + candidate;
                    GP4_ARRAY(int32_t, 0x00a95614)[crewIndex] = 0x17;
                    GP4_ARRAY(int32_t, 0x00a956e0)[crewIndex] = car;
                    GP4_ARRAY(int32_t, 0x00a95a18)[candidate * 6] = car;
                    GP4_ARRAY(int32_t, 0x00a95a1c)[candidate * 6] =
                        GP4_ARRAY(int32_t, 0x00a95ba4)[head * 6];
                    GP4_ARRAY(int32_t, 0x00a95a20)[candidate * 6] =
                        GP4_ARRAY(int32_t, 0x00a95ba8)[head * 6];
                    GP4_ARRAY(int32_t, 0x00a95a24)[candidate * 6] =
                        GP4_ARRAY(int32_t, 0x00a95bac)[head * 6];
                    GP4_ARRAY(uint8_t, 0x00a95a10)[candidate * 24] = 1;
                    GP4_ARRAY(int32_t, 0x00a95a14)[candidate * 6] = 0;
                    break;
                }
                candidate = (candidate + 1) % numRecovery;
                if (candidate % numRecovery ==
                    (numRecovery + NextSearchStart - 1) % numRecovery) {
                    return candidate / numRecovery;
                }
            }
        }
        head = (head + 1) % 22;
        QueueHead = head;
        if (head == QueueTail) {
            return QueueTail;
        }
    }
}
GP4_IMPL(0x004e63b0, RecoveryCrew_AssignQueuedRequests,
         "cdecl() -> i32; gfields={0x00a96b10:i32[0..21], 0x00a96b14:i32[0..21], "
         "0x00a96b18:i32[-1..7], 0x00aa1b24:i32{=1,2,3,4}, 0x00aa1b20:i32{=0,1,2,4}, "
         "0x00a95ba4*22/24:i32[0..21], 0x00a95ba8*22/24:i32[0..21], "
         "0x00a95bac*22/24:i32[0..21], 0x00a95bb0*22/24:i32[0..21], "
         "0x00a95bb4*22/24:i32{=0,1,2}, 0x00a95a10*22/24:u8{0,1}, "
         "0x00a959f8:u8{0,1}, "
         "0x00a95dd8*22/56:i32[-1..7]}")
