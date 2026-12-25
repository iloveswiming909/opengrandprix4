#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_0045a650 {
    uint8_t Unknown00[8];
    char* Cursor08;
    uint8_t Unknown0c[4];
    uint8_t Flag10;
};
#pragma pack(pop)

// Finds the string [0x0063f018] from the cursor and moves past it; unless Flag10 is set, then skips the
// rest of the line and one line break of each kind.
// FUNCTION: GP4 0x0045a650
void __fastcall FUN_0045a650(Unknown_0045a650* self) {
    char* found = gp4::cdecl_<0x005db400, char*>(self->Cursor08, GP4_GLOBAL(const char*, 0x0063f018));
    if (found != 0) {
        found += strlen(GP4_GLOBAL(const char*, 0x0063f018));
        self->Cursor08 = found;
        if (self->Flag10 == 0) {
            while (*self->Cursor08 != '\n' && *self->Cursor08 != '\r') {
                ++self->Cursor08;
            }
            bool seen[2] = {false, false};
            char c;
            while (((c = *self->Cursor08) == '\n' && !seen[0]) || (c == '\r' && !seen[1])) {
                seen[c != '\n'] = true;
                ++self->Cursor08;
            }
        }
    }
}
GP4_IMPL(0x0045a650, FUN_0045a650, "thiscall(ptr[0x100]:{8:ptr[0x80]:{0*64/1:u8{=0x61,0x61,0x62,0x0a,0x0d}, 0x60:u8{=0x0a}}, 0x10:u8{=0,0,1}}) -> void; gfields={0x0063f018:ptr[0x10]:{0:u8{=0x61,0x62},1:u8{=0,0x62}}}")
