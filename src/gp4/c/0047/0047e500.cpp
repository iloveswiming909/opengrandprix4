#include <gp4/gp4.h>
#include <string.h>

// The Visual C++ 6 std::string layout; its copy constructor (assign(rhs, 0, npos)) is inlined here.
struct String_0047e500 {
    uint8_t alloc;
    char* ptr;
    uint32_t len;
    uint32_t res;

    const char* c_str() const { return ptr != 0 ? ptr : GP4_ARRAY(const char, 0x005f07d4); }

    __forceinline String_0047e500(const String_0047e500& rhs) {
        alloc = rhs.alloc;
        ptr = 0;
        len = 0;
        res = 0;
        uint32_t num = rhs.len;
        if (num > 0xffffffffu)
            num = 0xffffffffu;
        if (this == &rhs) {
            // erase(num) followed by erase(0, 0)
            uint32_t m = 0xffffffffu;
            if (num > 0)
                gp4::cdecl_<0x005ec3ec, void>();
            gp4::thiscall_<0x00475c10, void>(this);
            if (len - num < m)
                m = len - num;
            if (m > 0) {
                gp4::cdecl_<0x005db480, void>(ptr + num, ptr + num + m, len - num - m);
                uint32_t n = len - m;
                if (gp4::thiscall_<0x00471f00, uint8_t>(this, n, 0))  // CountedString_Resize
                    gp4::thiscall_<0x00471ee0, void>(this, n);
            }
            gp4::thiscall_<0x00475c10, void>(this);
        } else if (num > 0 && num == rhs.len && (uint8_t)rhs.c_str()[-1] < 0xfe) {
            gp4::thiscall_<0x00471df0, void>(this, 1);
            ptr = (char*)rhs.c_str();
            len = rhs.len;
            res = rhs.res;
            ++ptr[-1];
        } else if (gp4::thiscall_<0x00471f00, uint8_t>(this, num, 1)) {  // CountedString_Resize
            memcpy(ptr, rhs.c_str(), num);
            len = num;
            ptr[num] = 0;
        }
    }
};

typedef void(__fastcall* WriteString_t)(void* stream, void* edx, String_0047e500 text);

// Writes the object's string and two floats, comma separated, to the stream.
// FUNCTION: GP4 0x0047e500
uint8_t __fastcall FUN_0047e500(uint8_t* self, void* /*edx*/, void* stream) {
    ((WriteString_t)0x00471970)(stream, 0, *(String_0047e500*)(self + 0xa0));
    gp4::thiscall_<0x00471a50, int>(stream, GP4_ARRAY(const char, 0x0063e31c));
    gp4::thiscall_<0x00471a80, int>(stream, GP4_FIELD(float, self, 0xb8));
    gp4::thiscall_<0x00471a50, int>(stream, GP4_ARRAY(const char, 0x00643550));
    gp4::thiscall_<0x00471a80, int>(stream, GP4_FIELD(float, self, 0xbc));
    gp4::thiscall_<0x00471a50, int>(stream, GP4_ARRAY(const char, 0x0063e31c));
    return 1;
}
GP4_IMPL(0x0047e500, FUN_0047e500,
         "thiscall(ptr[0x100]:{0xa4:nptr[0x80]+1:u8{0,1,2,0xfe,0xff,0x41}, 0xa8:u32[0..0x40], 0xac:u32[0..0x40], 0xb8:f32, 0xbc:f32}, ptr[0x20]:{0:u32[0..3], 4:u32[0..3], 8:ptr[0x40]:{0xc:u32{=0}}}) -> u8")
