#include <gp4/gp4.h>
#include <gp4/types/CGP4CarShader.h>


typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Picks the shader method: defaults to mode 2, overridden by the global at 0x009fa958 unless that is -1.
// Modes 2 (two-pass dual-texture) and 4 (fallback method A) set the pass count at +0x5c to 2 and log a
// debug string. Returns the chosen mode.
// FUNCTION: GP4 0x00448e40
int32_t __fastcall CGP4CarShader_RegisterShader(CGP4CarShader* self, void* /*edx*/, int32_t /*unused*/) {
    self->unk_58 = 2;
    if (GP4_GLOBAL(int32_t, 0x009fa958) != -1) {
        self->unk_58 = GP4_GLOBAL(int32_t, 0x009fa958);
    }
    switch (static_cast<int32_t>(self->unk_58)) {
    case 2:
        self->unk_5c = 2;
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0063e248));
        break;
    case 4:
        self->unk_5c = 2;
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0063e284));
        return static_cast<int32_t>(self->unk_58);
    }
    return static_cast<int32_t>(self->unk_58);
}
GP4_IMPL(0x00448e40, CGP4CarShader_RegisterShader, "thiscall(ptr[0x80]:bytes, i32) -> i32; globals=fuzz:i32")
