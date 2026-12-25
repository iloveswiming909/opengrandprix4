#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005bbca0_Value {
    int32_t Type00;
    int32_t Value04;
    void* Data08;
};
struct Unknown_005bbca0 {
    Unknown_005bbca0_Value* Value00;
    int32_t Stream04;
};
#pragma pack(pop)

// Frees the current value, then reads a new one (type, id, payload) from the stream and returns it
// in eax. Payload by type: 1, 2, 4 a dword; 3 a zero-terminated 16-bit string; 5 a byte.
// A regs routine because callers see edx flow through: it carries what the last callee left, the
// type for an unknown type, or the string's byte count after the inlined copy.
// FUNCTION: GP4 0x005bbca0
void __cdecl FUN_005bbca0(gp4::Regs* r) {
    Unknown_005bbca0* self = reinterpret_cast<Unknown_005bbca0*>(r->ecx);
    int32_t type;
    uint16_t text[0x1000];
    gp4::Regs call = *r;
    Unknown_005bbca0_Value* old = self->Value00;
    if (old != nullptr) {
        call.ecx = reinterpret_cast<uint32_t>(old);
        gp4::call_regs(0x005bbab0, call);
        const uint32_t freeArgs[1] = { reinterpret_cast<uint32_t>(old) };
        gp4::call_regs_cdecl(0x00446a60, call, freeArgs);
        self->Value00 = nullptr;
    }
    if (self->Stream04 != 0) {
        const uint32_t typeArgs[4] = { reinterpret_cast<uint32_t>(&type), 4, 1,
                                       static_cast<uint32_t>(self->Stream04) };
        gp4::call_regs_cdecl(0x005c2890, call, typeArgs);
        const uint32_t endArgs[1] = { static_cast<uint32_t>(self->Stream04) };
        gp4::call_regs_cdecl(0x005c29a0, call, endArgs);
        if (call.eax == 0) {
            const uint32_t valueArgs[1] = { 0xc };
            gp4::call_regs_cdecl(0x00446a40, call, valueArgs);
            Unknown_005bbca0_Value* value = nullptr;
            if (call.eax != 0) {
                call.ecx = call.eax;
                gp4::call_regs(0x005bbaa0, call);
                value = reinterpret_cast<Unknown_005bbca0_Value*>(call.eax);
            }
            call.edx = static_cast<uint32_t>(type);
            self->Value00 = value;
            value->Type00 = type;
            const uint32_t idArgs[4] = { reinterpret_cast<uint32_t>(&self->Value00->Value04), 4, 1,
                                         static_cast<uint32_t>(self->Stream04) };
            gp4::call_regs_cdecl(0x005c2890, call, idArgs);
            call.edx = static_cast<uint32_t>(type);
            switch (type) {
            case 1:
            case 4:
            case 2:
            case 5: {
                const uint32_t size = type == 5 ? 1 : 4;
                const uint32_t dataArgs[1] = { size };
                gp4::call_regs_cdecl(0x00446a40, call, dataArgs);
                self->Value00->Data08 = reinterpret_cast<void*>(call.eax);
                const uint32_t readArgs[4] = { reinterpret_cast<uint32_t>(self->Value00->Data08), size, 1,
                                               static_cast<uint32_t>(self->Stream04) };
                gp4::call_regs_cdecl(0x005c2890, call, readArgs);
                break;
            }
            case 3: {
                int32_t length = 0;
                uint16_t* cursor = text;
                uint32_t charArgs[4] = { reinterpret_cast<uint32_t>(cursor), 2, 1,
                                         static_cast<uint32_t>(self->Stream04) };
                gp4::call_regs_cdecl(0x005c2890, call, charArgs);
                while (*cursor != 0) {
                    cursor++;
                    length++;
                    charArgs[0] = reinterpret_cast<uint32_t>(cursor);
                    charArgs[3] = static_cast<uint32_t>(self->Stream04);
                    gp4::call_regs_cdecl(0x005c2890, call, charArgs);
                }
                const uint32_t bytes = length * 2 + 2;
                const uint32_t stringArgs[1] = { bytes };
                gp4::call_regs_cdecl(0x00446a40, call, stringArgs);
                self->Value00->Data08 = reinterpret_cast<void*>(call.eax);
                memcpy(self->Value00->Data08, text, bytes);
                call.edx = bytes;
                break;
            }
            }
        }
    }
    r->eax = reinterpret_cast<uint32_t>(self->Value00);
    r->edx = call.edx;
}
GP4_IMPL(0x005bbca0, FUN_005bbca0, "regs(ecx:ptr[0x10]:{0:nptr[0x20]:{8:nptr[0x40]:bytes}, 4:i32{=0,1,2,3}}, edx:u32) -> (eax, edx); gfields={0x00b47670*32/4:ptr[0x400]:{0*256/4:u32{=1,2,3,4,5,3,3,0,6,0x00410042,0x00430000}}, 0x00b476b0*32/4:i32{=4,64,256,512}, 0x00b476d0*32/4:i32{=0}, 0x00b476f3*8/1:u8{=0}, 0x00b4771b*8/1:u8{=0}}")
