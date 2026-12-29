#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
// Reference-counted string (VC6 std::string); the count byte sits just before Data04.
struct CountedStr {
    uint32_t Allocator00;      // an empty allocator object: never initialised, in the original either
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};
struct ScreenObject {
    const uint32_t* Vtable00;
};
struct ScreenObjectManager {
    int32_t Field00;           // constructor argument
    int32_t Unknown04[2];
    ScreenObject* Objects0c[20];
    int32_t Count5c;
    int32_t Field60;           // constructor argument
    void* Strings64;           // holds the path strings
};
#pragma pack(pop)

// The inlined string destructor: drops one reference of the text and clears the members.
static void ReleaseString(CountedStr* s) {
    if (s->Data04 != nullptr) {
        uint8_t* block = s->Data04 - 1;
        const uint8_t count = *block;
        if (count == 0 || count == 0xff) {
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, block);
        } else {
            *block = static_cast<uint8_t>(count - 1);
        }
    }
    s->Data04 = nullptr;
    s->Length08 = 0;
    s->Capacity0c = 0;
}

// Builds <folder>\<language><extension> from the manager's strings.
static void BuildPath(CountedStr* out, void* strings, const char* extension) {
    CountedStr language, folder, joined, named;
    const uint32_t tail = gp4::thiscall_<0x00476450, uint32_t>(strings, &language);
    const uint32_t start = gp4::thiscall_<0x00476320, uint32_t>(strings, &folder);
    const uint32_t head = gp4::cdecl_<0x00475cf0, uint32_t>(&joined, start, GP4_ARRAY(const char, 0x0063e88c));
    const uint32_t full = gp4::cdecl_<0x00475e20, uint32_t>(&named, head, tail);
    gp4::cdecl_<0x00475cf0, uint32_t>(out, full, extension);
    gp4::thiscall_<0x00471df0, int>(&named, 1);
    gp4::thiscall_<0x00471df0, int>(&joined, 1);
    gp4::thiscall_<0x00471df0, int>(&folder, 1);
    gp4::thiscall_<0x00471df0, int>(&language, 1);
}

// The inlined string constructor from a zero-terminated text.
static void AssignText(CountedStr* s, const char* text) {
    gp4::thiscall_<0x00471df0, int>(s, 0);
    uint32_t length = 0;
    while (text[length] != 0) ++length;
    if (gp4::thiscall_<0x00471f00, int>(s, length, 1) & 0xff) {
        for (uint32_t i = 0; i < length; i++) s->Data04[i] = static_cast<uint8_t>(text[i]);
        gp4::thiscall_<0x00471ee0, int>(s, length);
    }
}

// Screen-object list parser (caller CGP4Lcd_Ctor): builds the ".uni" and ".pos" file names, then walks the
// stack arguments as (id, name, x[, text]) entries. An id below 0x34 creates and loads a GP4ScreenTextObject,
// one below 0x4d a GP4ScreenPosObject (with the extra text argument); larger ids only take a slot. -1 ends
// the list. Returns 1 at the end of the list, 0 when all 20 slots are used.
// FUNCTION: GP4 0x0047edb0
void __cdecl FUN_0047edb0(gp4::Regs* r) {
    ScreenObjectManager* const self = GP4_REGS_ARG(0, ScreenObjectManager*);
    uint32_t* const idSlot = GP4_REGS_ARG_SLOT(1);   // the original rewrites this argument per entry
    const uint32_t* arg = idSlot;
    int32_t id = static_cast<int32_t>(*arg);

    CountedStr unused;   // only constructed and destroyed: it stays empty
    gp4::thiscall_<0x00471df0, int>(&unused, 0);
    CountedStr textPath, posPath;
    BuildPath(&textPath, self->Strings64, GP4_ARRAY(const char, 0x00642bc8));  // ".uni"
    BuildPath(&posPath, self->Strings64, GP4_ARRAY(const char, 0x00643600));   // ".pos"

    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    uint32_t ok;
    for (;;) {
        if (id < 0x34) {
            CountedStr name;
            AssignText(&name, reinterpret_cast<const char*>(arg[1]));
            const uint32_t x = arg[2];
            arg += 2;
            void* mem = heapAlloc(getHeap(), 0, 0xc4);
            ScreenObject* object = nullptr;
            if (mem != nullptr) {
                CountedStr copy;
                gp4::thiscall_<0x00477bb0, int>(&copy, &name);
                object = gp4::thiscall_<0x0047de20, ScreenObject*>(mem, copy, self->Field00, self->Strings64,
                                                                   self->Field60, x);
            }
            self->Objects0c[self->Count5c] = object;
            object = self->Objects0c[self->Count5c];
            gp4::Regs c{};
            c.ecx = reinterpret_cast<uint32_t>(object);
            const uint32_t args[2] = {reinterpret_cast<uint32_t>(&textPath), reinterpret_cast<uint32_t>(&posPath)};
            gp4::call_regs_stdcall(object->Vtable00[1], c, args);
            gp4::thiscall_<0x00471df0, int>(&name, 1);
        } else if (id < 0x4d) {
            CountedStr name;
            AssignText(&name, reinterpret_cast<const char*>(arg[1]));
            const uint32_t x = arg[2];
            const uint32_t text = arg[3];
            arg += 3;
            void* mem = heapAlloc(getHeap(), 0, 0xc8);
            ScreenObject* object = nullptr;
            if (mem != nullptr) {
                CountedStr copy;
                gp4::thiscall_<0x00477bb0, int>(&copy, &name);
                object = gp4::thiscall_<0x0047e680, ScreenObject*>(mem, copy, self->Field00, self->Strings64,
                                                                   self->Field60, x, text);
            }
            self->Objects0c[self->Count5c] = object;
            object = self->Objects0c[self->Count5c];
            gp4::Regs c{};
            c.ecx = reinterpret_cast<uint32_t>(object);
            const uint32_t args[1] = {reinterpret_cast<uint32_t>(&posPath)};
            gp4::call_regs_stdcall(object->Vtable00[2], c, args);
            gp4::thiscall_<0x00471df0, int>(&name, 1);
        }
        if (++self->Count5c == 20) {
            ok = 0;
            break;
        }
        id = static_cast<int32_t>(*++arg);
        *idSlot = static_cast<uint32_t>(id);
        if (id == -1) {
            ok = 1;
            break;
        }
    }
    ReleaseString(&posPath);
    ReleaseString(&textPath);
    ReleaseString(&unused);
    r->eax = ok;
}
// The separator and the extensions are empty in some cases: the paths then share the manager's string, so
// that the releases also meet reference counts above zero. A failed object allocation is not covered: the
// original then reads the vtable through a null pointer (0x0047f06b, 0x0047f15e).
GP4_IMPL(0x0047edb0, FUN_0047edb0,
         "regs(arg0:ptr[0x68]:{0:i32, 0x5c:i32{=0,5,17,18,19,19}, 0x60:i32[0..16], "
         "0x64:ptr[0x100]:{0x10:u32[0..3], 0x14:u8, 0x18:ptr[0x80]+1:{0*0x40/1:u8{=0x41,0x62,0x2e}, 0:u8{=0,1,2,0xfd,0xfe,0xff}}, "
         "0x1c:u32{=0,1,5,0x10}, 0x20:u32{=0x1f}, "
         "0x24*4/16:u8, 0x28*4/16:ptr[0x80]+1:{0*0x40/1:u8{=0x41,0x62,0x2e}, 0:u8{=0,1,2,0xfd,0xfe,0xff}}, "
         "0x2c*4/16:u32{=0,0,0,1,8}, 0x30*4/16:u32{=0x1f}}}, "
         "arg1:i32{=0x00,0x10,0x20,0x33,0x34,0x40,0x4c}, "
         "arg2:ptr[0x40]:u8{0,1,2,0x61,0x62,0x63,0xff}, arg3:i32[0..8], arg4:ptr[0x10]:bytes, "
         "arg5:i32{=0x00,0x10,0x40,-1}, "
         "arg6:ptr[0x40]:u8{0,1,2,0x61,0x62,0x63,0xff}, arg7:i32[0..8], arg8:ptr[0x10]:bytes, "
         "arg9:i32{=-1}) -> (eax); "
         "gfields={0x0063e88c:u8{=0x5c,0,0}, 0x00642bc8:u8{=0x2e,0,0}, 0x00643600:u8{=0x2e,0,0}}")
