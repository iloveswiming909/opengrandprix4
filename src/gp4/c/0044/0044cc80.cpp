#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

static void QueueRenderState(Class_005f04b8* self, uint32_t state, uint32_t value) {
    gp4::Regs r{};
    r.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t args[2] = {state, value};
    gp4::call_regs_stdcall(0x0044d290, r, args);
}

static void QueueTextureStageState(Class_005f04b8* self, uint32_t stage, uint32_t type, uint32_t value) {
    gp4::Regs r{};
    r.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t args[3] = {stage, type, value};
    gp4::call_regs_stdcall(0x0044d310, r, args);
}

// FUNCTION: GP4 0x0044cc80
int32_t __fastcall RenderStateQueue_Reset(Class_005f04b8* self, void* /*edx*/) {
    for (uint32_t stage = 0; stage < self->stageCount_559; stage++) {
        if (self->textureFlags_1f9c[stage] < 0 || self->stageTexture_1f7c[stage] != nullptr) {
            self->stageTexture_1f7c[stage] = nullptr;
            self->textureFlags_1f9c[stage] = 1;
            self->texturesDirty_1fa4 = 1;
        }
        QueueTextureStageState(self, stage, 1, 1);
        QueueTextureStageState(self, stage, 4, 1);
        QueueTextureStageState(self, stage, 0x11, self->field_55c);
        QueueTextureStageState(self, stage, 0x10, self->field_560);
        QueueTextureStageState(self, stage, 0x12, self->field_564);
        QueueTextureStageState(self, stage, 0x15, self->field_568);
        QueueTextureStageState(self, stage, 0xd, 1);
        QueueTextureStageState(self, stage, 0xe, 1);
        QueueTextureStageState(self, stage, 0x19, 1);
        QueueTextureStageState(self, stage, 0x18, 0);
        QueueTextureStageState(self, stage, 0x18, 0);
    }
    QueueRenderState(self, 0x1a, 1);
    QueueRenderState(self, 0x8e, 0);
    QueueRenderState(self, 0xe, 1);
    QueueRenderState(self, 7, 1);
    QueueRenderState(self, 0x17, 4);
    QueueRenderState(self, 0x1b, 0);
    QueueRenderState(self, 0xf, 0);
    QueueRenderState(self, 0x1d, 0);
    QueueRenderState(self, 0x1c, 0);
    QueueRenderState(self, 0x34, 0);
    QueueRenderState(self, 0x28, 0);
    QueueRenderState(self, 0x97, 0);
    QueueRenderState(self, 0x88, 1);
    QueueRenderState(self, 0x98, 0);
    QueueRenderState(self, 0xa7, 0);
    QueueRenderState(self, 0x80, 0);
    QueueRenderState(self, 0x81, 0);
    QueueRenderState(self, 0x82, 0);
    QueueRenderState(self, 0x83, 0);
    QueueRenderState(self, 0x84, 0);
    QueueRenderState(self, 0x85, 0);
    QueueRenderState(self, 0x86, 0);
    QueueRenderState(self, 0x87, 0);
    if (self->stateSlot_574[0x2f] == 0xff) {
        if (self->stateFlags_434[0x2f] < 0 || self->stateCurrent_034[0x2f] != 0) {
            const uint8_t index = self->statePendingCount_e74;
            self->stateSlot_574[0x2f] = index;
            self->statePending_674[index].state = 0x2f;
            self->statePending_674[index].value = 0;
            self->statePendingCount_e74 = static_cast<uint8_t>(index + 1);
        }
    } else {
        self->statePending_674[self->stateSlot_574[0x2f]].value = 0;
    }
    if (self->stateSlot_574[0x89] == 0xff) {
        if (self->stateFlags_434[0x89] < 0 || self->stateCurrent_034[0x89] != 0) {
            const uint8_t index = self->statePendingCount_e74;
            self->stateSlot_574[0x89] = index;
            self->statePending_674[index].state = 0x89;
            self->statePending_674[index].value = 0;
            self->statePendingCount_e74 = static_cast<uint8_t>(index + 1);
        }
    } else {
        self->statePending_674[self->stateSlot_574[0x89]].value = 0;
    }
    if (self->device_008->LightEnable(0, 0) >= 0) {
        self->lightEnabled_534[0] = 0;
    }
    if (self->field_1fb0[0] != 0 || self->field_1fc0[0] != 0) {
        self->field_1fb0[0] = 0;
        self->field_1fc0[0] = 0;
        self->device_008->SetStreamSource(0, nullptr, 0);
    }
    if (self->field_1fd0 != 0 || self->field_1fd4 != 0) {
        self->field_1fd0 = 0;
        self->field_1fd4 = 0;
        self->device_008->SetIndices(nullptr, 0);
    }
    const int32_t result = self->device_008->SetPixelShader(0);
    self->field_24a0 = 0;
    return result;
}
GP4_IMPL(0x0044cc80, RenderStateQueue_Reset, "thiscall(ptr[0x2ba0]:layout=renderqueue_005f04b8) -> i32")
