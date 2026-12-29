#include <gp4/gp4.h>

#define g_dwBridgeVar_878 GP4_GLOBAL(int32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_dwBridgeVar_888 GP4_GLOBAL(uint32_t, 0x00a69888)

#define TEXT_UMACHER GP4_ARRAY(const char, 0x006433c0)
#define TEXT_DE_LA_ROSA GP4_ARRAY(const char, 0x00643394)
#define FMT_C_S GP4_ARRAY(const char, 0x0065efec)
#define FMT_C_C_S GP4_ARRAY(const char, 0x0065efd0)
#define TEXT_P_DE_LA_ROSA GP4_ARRAY(const char, 0x0065efdc)

static void CallNoRegs(uint32_t addr) {
    gp4::Regs r = {};
    gp4::call_regs(addr, r);
}

static void CopyString(char* dst, const char* src) {
    int i = 0;
    for (;;) {
        char c = src[i];
        dst[i] = c;
        ++i;
        if (c == '\0') break;
    }
}

static int StringLength(const char* text) {
    int length = 0;
    while (text[length] != '\0') {
        ++length;
    }
    return length;
}

#pragma pack(push, 1)
struct Frame_004c2a30 {
    int32_t index;
    char name[0x18];
    char label[0x18];
};
#pragma pack(pop)

// Refreshes the 22 driver and team labels from the bridge data.
// FUNCTION: GP4 0x004c2a30
void __fastcall CGP4TVOverlay_RefreshAllDriverNames(uint8_t* self) {
    Frame_004c2a30 frame;
    frame.index = 0;
    for (;;) {
        g_dwBridgeVar_878 = frame.index;
        CallNoRegs(0x00516142);
        int32_t driverIndex = g_dwBridgeVar_878;
        const char* driverName =
            reinterpret_cast<const char*>(static_cast<uintptr_t>(g_dwBridgeVar_87C));
        CopyString(frame.name, driverName);

        if (gp4::cdecl_<0x005db400, const char*>(frame.name, TEXT_UMACHER) != nullptr) {
            const char* lastSpace =
                gp4::cdecl_<0x005db3d0, const char*>(frame.name, 0x20);
            gp4::cdecl_<0x005db088, int>(frame.label, FMT_C_S,
                                         static_cast<int>(frame.name[0]), lastSpace + 1);
        } else if (gp4::cdecl_<0x005db400, const char*>(frame.name, TEXT_DE_LA_ROSA) != nullptr) {
            gp4::cdecl_<0x005db088, int>(frame.label, TEXT_P_DE_LA_ROSA);
        } else {
            int length = StringLength(frame.name);
            if (length < 6) {
                CopyString(frame.label, frame.name);
            } else {
                const char* firstSpace =
                    gp4::cdecl_<0x005db7d0, const char*>(frame.name, 0x20);
                if (firstSpace == nullptr) {
                    int count = length;
                    if (count > 0xd) {
                        count = 0xd;
                    }
                    gp4::cdecl_<0x005dba30, char*>(frame.label, frame.name, count);
                    frame.label[count + 1] = '\0';
                } else {
                    const char* secondToken = firstSpace + 1;
                    const char* secondSpace =
                        gp4::cdecl_<0x005db7d0, const char*>(secondToken, 0x20);
                    if (secondSpace == nullptr) {
                        if (StringLength(secondToken) + 2 <= 0xd) {
                            gp4::cdecl_<0x005db088, int>(
                                frame.label, FMT_C_S, static_cast<int>(frame.name[0]),
                                secondToken);
                        } else {
                            gp4::cdecl_<0x005dba30, char*>(frame.label, frame.name, 0xd);
                            frame.label[0xe] = '\0';
                        }
                    } else {
                        const char* thirdToken = secondSpace + 1;
                        if (StringLength(thirdToken) + 4 <= 0xd) {
                            gp4::cdecl_<0x005db088, int>(
                                frame.label, FMT_C_C_S, static_cast<int>(frame.name[0]),
                                static_cast<int>(secondToken[0]), thirdToken);
                        } else {
                            gp4::cdecl_<0x005dba30, char*>(frame.label, frame.name, 0xd);
                            frame.label[0xe] = '\0';
                        }
                    }
                }
            }
        }

        uint8_t* inner = *reinterpret_cast<uint8_t**>(self + 4);
        uint16_t* words =
            gp4::thiscall_<0x00477af0, uint16_t*>(inner, frame.label);
        uint8_t* record = self + driverIndex * 0x98;
        gp4::cdecl_<0x005dd9b0, uint16_t*>(
            reinterpret_cast<uint16_t*>(record + 0x94), words);

        const char* teamName =
            reinterpret_cast<const char*>(static_cast<uintptr_t>(g_dwBridgeVar_880));
        CopyString(frame.label, teamName);
        words = gp4::thiscall_<0x00477af0, uint16_t*>(inner, frame.label);
        gp4::cdecl_<0x005dd9b0, uint16_t*>(
            reinterpret_cast<uint16_t*>(record + 0xb0), words);
        *reinterpret_cast<uint32_t*>(record + 0x88) = g_dwBridgeVar_884;
        *reinterpret_cast<uint32_t*>(record + 0x8c) = g_dwBridgeVar_888;

        ++frame.index;
        if (frame.index >= 0x16) break;
    }
}
GP4_IMPL(0x004c2a30, CGP4TVOverlay_RefreshAllDriverNames,
         "thiscall(ptr[0x2600]:{4:ptr[0x190]:bytes}) -> void; gfields={0x0066ff63*22/0x41c:u8[1..11],0x0066ff6c:u8{=1},0x00670388:u8{=2},0x006707a4:u8{=3},0x00670bc0:u8{=4},0x00670fdc:u8{=5},0x006713f8:u8{=6},0x00671814:u8{=7},0x00671c30:u8{=8},0x0067204c:u8{=9},0x00672468:u8{=10},0x00672884:u8{=11},0x00672ca0:u8{=12},0x006730bc:u8{=13},0x006734d8:u8{=14},0x006738f4:u8{=15},0x00673d10:u8{=16},0x0067412c:u8{=17},0x00674548:u8{=18},0x00674964:u8{=19},0x00674d80:u8{=20},0x0067519c:u8{=21},0x006755b8:u8{=22},0x007c2b6c:u8{=0x61},0x007c2b6d:u8{=0x62},0x007c2b6e:u8{=0},0x007c2b84:u8{=0x61},0x007c2b85:u8{=0x62},0x007c2b86:u8{=0x63},0x007c2b87:u8{=0x64},0x007c2b88:u8{=0x65},0x007c2b89:u8{=0x66},0x007c2b8a:u8{=0x67},0x007c2b8b:u8{=0x68},0x007c2b8c:u8{=0x69},0x007c2b8d:u8{=0},0x007c2b9c:u8{=0x61},0x007c2b9d:u8{=0x62},0x007c2b9e:u8{=0x63},0x007c2b9f:u8{=0x64},0x007c2ba0:u8{=0x65},0x007c2ba1:u8{=0x66},0x007c2ba2:u8{=0x67},0x007c2ba3:u8{=0x68},0x007c2ba4:u8{=0x69},0x007c2ba5:u8{=0x6a},0x007c2ba6:u8{=0x6b},0x007c2ba7:u8{=0x6c},0x007c2ba8:u8{=0x6d},0x007c2ba9:u8{=0x6e},0x007c2baa:u8{=0x6f},0x007c2bab:u8{=0x70},0x007c2bac:u8{=0},0x007c2bb4:u8{=0x61},0x007c2bb5:u8{=0x20},0x007c2bb6:u8{=0x62},0x007c2bb7:u8{=0x62},0x007c2bb8:u8{=0x62},0x007c2bb9:u8{=0x62},0x007c2bba:u8{=0x62},0x007c2bbb:u8{=0x62},0x007c2bbc:u8{=0x62},0x007c2bbd:u8{=0x62},0x007c2bbe:u8{=0x62},0x007c2bbf:u8{=0x62},0x007c2bc0:u8{=0x62},0x007c2bc1:u8{=0x62},0x007c2bc2:u8{=0},0x007c2bcc:u8{=0x61},0x007c2bcd:u8{=0x20},0x007c2bce:u8{=0x62},0x007c2bcf:u8{=0x62},0x007c2bd0:u8{=0x62},0x007c2bd1:u8{=0x62},0x007c2bd2:u8{=0x62},0x007c2bd3:u8{=0x62},0x007c2bd4:u8{=0x62},0x007c2bd5:u8{=0x62},0x007c2bd6:u8{=0x62},0x007c2bd7:u8{=0x62},0x007c2bd8:u8{=0x62},0x007c2bd9:u8{=0},0x007c2be4:u8{=0x61},0x007c2be5:u8{=0x20},0x007c2be6:u8{=0x62},0x007c2be7:u8{=0x20},0x007c2be8:u8{=0x63},0x007c2be9:u8{=0x63},0x007c2bea:u8{=0x63},0x007c2beb:u8{=0x63},0x007c2bec:u8{=0x63},0x007c2bed:u8{=0x63},0x007c2bee:u8{=0x63},0x007c2bef:u8{=0x63},0x007c2bf0:u8{=0x63},0x007c2bf1:u8{=0x63},0x007c2bf2:u8{=0},0x007c2bfc:u8{=0x61},0x007c2bfd:u8{=0x20},0x007c2bfe:u8{=0x62},0x007c2bff:u8{=0x20},0x007c2c00:u8{=0x63},0x007c2c01:u8{=0x63},0x007c2c02:u8{=0x63},0x007c2c03:u8{=0x63},0x007c2c04:u8{=0x63},0x007c2c05:u8{=0x63},0x007c2c06:u8{=0x63},0x007c2c07:u8{=0x63},0x007c2c08:u8{=0x63},0x007c2c09:u8{=0}}")
