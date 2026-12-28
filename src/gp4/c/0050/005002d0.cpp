#include <gp4/gp4.h>

#pragma pack(push, 1)
// The GUI event the poller hands in: event type, control-mapping id, pointer to the event's value,
// id of the GUI control it came from and one more argument.
struct GuiEvent {
    uint32_t Unknown00;
    uint32_t Type;
    uint32_t Id;
    uint32_t* Value;
    uint32_t Control;
    uint32_t Argument;
};
// One queued menu event.
struct MenuEvent {
    int32_t Code;
    uint32_t Id;
    uint32_t* Value;
    uint32_t Control;
    uint32_t Argument;
};
struct ControlMapping {
    uint32_t Id;
    int32_t Value;
};
// Node of the current menu's item list.
struct MenuItemNode {
    MenuItemNode* Next;
    uint8_t Unknown04[0xa];
    uint32_t Value0e;
    uint8_t Unknown12[0xc];
    int8_t Flags1e;
};
struct NameEntry {
    char Name[0x18];
};
struct JoyAxisBlock {
    uint32_t Dwords[0x18];
};
#pragma pack(pop)

#define g_szTimeFormat GP4_ARRAY(const char, 0x0066a5c0)
#define g_adwDriverSelectIds GP4_ARRAY(const uint32_t, 0x0066a050)
#define g_nMenuEventCurrentScreenID GP4_GLOBAL(uint32_t, 0x0066a200)
#define g_anJoyAxisCal_Dev1 GP4_GLOBAL(JoyAxisBlock, 0x007ab02c)
#define g_anJoyAxisCal_Dev2 GP4_GLOBAL(JoyAxisBlock, 0x007ab08c)
#define g_nGfx_CurrentResolutionMode GP4_GLOBAL(uint32_t, 0x007ad87c)
#define trackIndex GP4_GLOBAL(uint32_t, 0x007ad894)
#define g_aDriverNames GP4_ARRAY(NameEntry, 0x007c2b3c)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)
#define g_nDriverSelect_SelectedTeamIndex GP4_GLOBAL(int32_t, 0x00823690)
#define g_szTextInput_Buffer GP4_ARRAY(char, 0x0082811f)
#define g_dwMenu_CurrentMenuDefPtr GP4_GLOBAL(MenuItemNode**, 0x0082fd34)
#define g_bMenu_KeyQueueEnabled GP4_GLOBAL(uint8_t, 0x0082fd49)
#define g_bMenuInput_HeldDeviceBits GP4_GLOBAL(uint8_t, 0x0082fd6b)
#define g_bMenu_NavKeysEnabledLatched GP4_GLOBAL(uint8_t, 0x0082fd79)
#define g_szChat_InputText GP4_ARRAY(char, 0x0083055f)
#define g_dwBridgeVar_878 GP4_GLOBAL(MenuItemNode*, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_dwMenuBridge_CurControlMapPtr GP4_GLOBAL(const ControlMapping*, 0x00aa2d38)
#define DAT_00aa3568 GP4_GLOBAL(uint32_t, 0x00aa3568)
#define g_bMenuBridge_PopupOpen GP4_GLOBAL(uint8_t, 0x00aa3570)
#define g_aMenuBridge_EventQueue GP4_ARRAY(MenuEvent, 0x00abbc90)
#define g_savedJoyAxisCal_Dev1 GP4_GLOBAL(JoyAxisBlock, 0x00abbfa0)
#define g_savedJoyAxisCal_Dev2 GP4_GLOBAL(JoyAxisBlock, 0x00abc000)
#define g_nMenuBridge_QueueWriteIdx GP4_GLOBAL(uint32_t, 0x00abc068)
#define g_nMenuBridge_ScreenChangePending GP4_GLOBAL(uint32_t, 0x00abc070)
#define g_nMenuBridge_ScreenChangeFromScreenId GP4_GLOBAL(uint32_t, 0x00abc074)
#define g_dwMenuBridge_SliderValueFromGui GP4_GLOBAL(uint32_t, 0x00abc080)
#define g_nGuiChoice_SelectedValue GP4_GLOBAL(int32_t, 0x00abc084)
#define g_nGuiList_ClickedRowIndex GP4_GLOBAL(int32_t, 0x00abc088)
#define DAT_00abc08c GP4_GLOBAL(uint32_t, 0x00abc08c)
#define DAT_00abc0a0 GP4_GLOBAL(uint32_t, 0x00abc0a0)
#define DAT_00abc0a4 GP4_GLOBAL(uint32_t, 0x00abc0a4)
#define DAT_00abc0ac GP4_GLOBAL(uint8_t, 0x00abc0ac)
#define DAT_00abc0b4 GP4_GLOBAL(uint32_t, 0x00abc0b4)

static void QueueMenuEvent(int32_t code, uint32_t id, uint32_t* value, uint32_t control, uint32_t argument) {
    uint32_t index = g_nMenuBridge_QueueWriteIdx;
    if (index >= 0x20) {
        index = 0;
    }
    MenuEvent* entry = &g_aMenuBridge_EventQueue[index];
    entry->Code = code;
    entry->Value = value;
    entry->Id = id;
    entry->Control = control;
    entry->Argument = argument;
    g_bMenuInput_HeldDeviceBits |= 5;
    g_bMenu_KeyQueueEnabled = 0xff;
    g_bMenu_NavKeysEnabledLatched = 0xff;
    g_nMenuBridge_QueueWriteIdx = index + 1;
}

static void RequestScreenChange() {
    if (g_nMenuBridge_ScreenChangePending == 0) {
        g_nMenuBridge_ScreenChangeFromScreenId = g_nMenuEventCurrentScreenID;
        g_nMenuBridge_ScreenChangePending = 1;
    }
}

// Turns one GUI event into menu-bridge state: queued menu events, option values and text buffers.
// FUNCTION: GP4 0x005002d0
int32_t __stdcall MenuBridge_HandleGuiEvent(GuiEvent* event) {
    const uint32_t id = event->Id;
    uint32_t* const value = event->Value;
    const uint32_t control = event->Control;
    const uint32_t argument = event->Argument;

    switch (event->Type) {
    case 13: {
        int32_t code = gp4::stdcall_<0x004fd570, int32_t>(g_dwMenuBridge_CurControlMapPtr, id);
        if (code > 0 && g_dwMenu_CurrentMenuDefPtr != 0) {
            int32_t steps = code - 1;
            MenuItemNode* node = *g_dwMenu_CurrentMenuDefPtr;
            while (steps != 0 && node != 0) {
                node = node->Next;
                --steps;
            }
            if (node != 0 && node->Flags1e < 0) {
                DAT_00abc08c = event->Id;
                DAT_00abc08c = event->Id;
                return 1;
            }
        }
        gp4::cdecl_<0x005b4d80, void>(event->Id, 1);
        DAT_00abc08c = 0;
        DAT_00abc08c = event->Id;
        return 1;
    }
    case 4:
    case 5:
        if (!(DAT_00abc0a0 != 0 && id == DAT_00abc0a0)) {
            if (DAT_00abc0a4 == 0 || id != DAT_00abc0a4) {
                return 1;
            }
        }
        // fall through
    case 2:
    case 6: {
        const ControlMapping* table = g_dwMenuBridge_CurControlMapPtr;
        if (table == 0) {
            return 1;
        }
        if (DAT_00abc0b4 != 0) {
            gp4::Regs r = {};
            r.eax = (uint32_t)table;
            const uint32_t args[1] = {id};
            gp4::call_regs_cdecl(0x005b4eb0, r, args);
            return 1;
        }
        if (g_nMenuBridge_ScreenChangePending != 0) {
            return 1;
        }
        int32_t code = gp4::stdcall_<0x004fd570, int32_t>(table, id);
        if (code == 0) {
            RequestScreenChange();
            return 1;
        }
        if (code == -1) {
            return 1;
        }
        if (g_bMenuBridge_PopupOpen != 0) {
            gp4::cdecl_<0x005b4ab0, void>();
            const uint32_t box = DAT_00aa3568;
            g_bMenuBridge_PopupOpen = 0;
            if (box == 0x0081da6f && code == 1) {
                code = 0;
            }
            if (box == 0x00829bc0) {
                code = 0;
            }
            if (code == 1 || box == 0x00827e15) {
                gp4::cdecl_<0x005b4d80, void>(DAT_00abc08c, 1);
                DAT_00abc08c = 0;
            }
        }
        if (code != 0 && g_nMenuBridge_ScreenChangePending == 0) {
            QueueMenuEvent(code, id, value, control, argument);
        }
        return 1;
    }
    case 7:
        if (id == 0x8b6 && *value == 0) {
            g_nGuiList_ClickedRowIndex = 0;
            if (g_nMenuBridge_ScreenChangePending == 0) {
                QueueMenuEvent(0x10, id, value, control, argument);
            }
        }
        return 1;
    case 17:
        if (DAT_00abc0b4 != 0) {
            int32_t code = gp4::stdcall_<0x004fd570, int32_t>(g_dwMenuBridge_CurControlMapPtr, DAT_00abc0b4);
            if (code >= 0) {
                if (code != 0 && g_nMenuBridge_ScreenChangePending == 0) {
                    QueueMenuEvent(code, id, value, control, argument);
                }
                DAT_00abc0b4 = 0;
            }
        }
        DAT_00abc0ac = 0xff;
        return 1;
    case 16: {
        for (int32_t i = 0; i < 0x16; ++i) {
            if (id == g_adwDriverSelectIds[i]) {
                g_nDriverSelect_SelectedTeamIndex = i / 2;
                break;
            }
        }
        const uint32_t pressed = event->Id;
        if (pressed == 0x20047 || pressed == 0x101b9) {
            int32_t code = gp4::stdcall_<0x004fd570, int32_t>(g_dwMenuBridge_CurControlMapPtr, pressed);
            if (code == 0) {
                RequestScreenChange();
            } else if (code != -1) {
                if (g_nMenuBridge_ScreenChangePending == 0) {
                    QueueMenuEvent(code, id, value, control, argument);
                }
                DAT_00abc0b4 = event->Id;
            }
        }
        const uint32_t button = event->Id;
        if (button == 0x110cf) {
            g_savedJoyAxisCal_Dev1 = g_anJoyAxisCal_Dev1;
            g_savedJoyAxisCal_Dev2 = g_anJoyAxisCal_Dev2;
        } else if (button == 0x1146e) {
            g_anJoyAxisCal_Dev1 = g_savedJoyAxisCal_Dev1;
            g_anJoyAxisCal_Dev2 = g_savedJoyAxisCal_Dev2;
        }
        return 1;
    }
    case 10:
        gp4::cdecl_<0x00503c50, void>();
        return 1;
    case 9: {
        if (g_dwMenuBridge_CurControlMapPtr == 0) {
            return 1;
        }
        if (id == 0x1fc) {
            gp4::cdecl_<0x00502f50, void>();
        }
        const uint32_t item = event->Id;
        if (item == 1) {
            const uint32_t half = *event->Value >> 1;
            g_nDriverSelect_SelectedTeamIndex = half < 0xb ? half : 0;
        } else {
            const int32_t source = (int32_t)event->Control;
            if (source >= 0x118a && source <= 0x119f) {
                gp4::stdcall_<0x004fdca0, void>(*event->Value, g_szTextInput_Buffer, 0x40);
                const char* from = g_szTextInput_Buffer;
                char* to = g_aDriverNames[(int32_t)event->Control - 0x118a].Name;
                char c;
                do {
                    c = *from++;
                    *to++ = c;
                } while (c != 0);
            } else if (item == 0x29 || item == 0x2a || item == 0x2b || item == 0x2c) {
                gp4::stdcall_<0x00503190, void>(item, *event->Value);
            } else if (item == 0x25 || item == 0x26 || item == 0x27 || item == 0x28) {
                gp4::stdcall_<0x005032c0, void>(item, *event->Value);
            } else if (item == 0x2d || item == 0x2e) {
                gp4::stdcall_<0x00503230, void>(item, *event->Value);
            } else if (item == 0xf3) {
                gp4::stdcall_<0x00503140, void>(*event->Value);
            } else if (source == 0x15a0) {
                trackIndex = *event->Value;
                return 1;
            } else if (item == 0x16e) {
                const uint32_t wideResult = gp4::stdcall_<0x004fdca0, uint32_t>(*event->Value, g_szChat_InputText, 0x40);
                if (g_szChat_InputText[0] == 0) {
                    return 1;
                }
                gp4::Regs r = {};
                r.eax = (wideResult & 0xffffff00u) | (uint8_t)g_szChat_InputText[0];
                const uint32_t first[1] = {0xda7};
                gp4::call_regs_cdecl(0x005b4eb0, r, first);
                gp4::call_regs(0x005b4ef0, r);
                MenuItemNode* node = 0;
                if (g_dwMenu_CurrentMenuDefPtr != 0) {
                    node = *g_dwMenu_CurrentMenuDefPtr;
                    int32_t steps = 1;
                    while (steps != 0 && node != 0) {
                        node = node->Next;
                        --steps;
                    }
                }
                g_dwBridgeVar_878 = node;
                const uint32_t itemValue = node->Value0e;
                g_dwBridgeVar_87C = itemValue;
                g_dwBridgeVar_880 = 5;
                r.eax = itemValue;
                gp4::call_regs(0x0053d2c1, r);
                const uint32_t second[1] = {0xda4};
                gp4::call_regs_cdecl(0x005b4ed0, r, second);
                return 1;
            } else if (item == 0x5b) {
                // The original pushes the value's low byte over the upper bytes of the value pointer.
                const uint32_t text = ((uint32_t)value & 0xffffff00u) | *(const uint8_t*)event->Value;
                gp4::cdecl_<0x00503e40, int32_t>(text);
            } else if (source == 0xc21 || source == 0xc22 || source == 0xc23) {
                int32_t* const time = (int32_t*)event->Value;
                const int32_t tenths = (*time / 3) * 3;
                *time = tenths;
                const int32_t sprinted = gp4::cdecl_<0x005db088, int32_t>(
                    g_szMenuDraw_NumberTextBuf, g_szTimeFormat, tenths / 3600,
                    (tenths % 3600) / 600, ((tenths % 3600) % 600) / 60,
                    (((tenths % 3600) % 600) % 60) / 10,
                    (((tenths % 3600) % 600) % 60) % 10);
                gp4::Regs r = {};
                r.eax = (uint32_t)sprinted;
                const uint32_t args[2] = {0x282, (uint32_t)g_szMenuDraw_NumberTextBuf};
                gp4::call_regs_cdecl(0x005b4b50, r, args);
            }
        }

        uint32_t source = event->Control;
        if (source == 0 || source == 9999) {
            return 1;
        }
        if (g_nMenuBridge_ScreenChangePending != 0) {
            gp4::cdecl_<0x00500d30, void>(event->Id, event->Value, source);
            return 1;
        }
        int32_t code = gp4::stdcall_<0x004fd570, int32_t>(g_dwMenuBridge_CurControlMapPtr, source);
        if (event->Control == 0x150e || event->Control == 0x15e9) {
            if (event->Id == 0x1c0) {
                code = *event->Value + 0xd;
            } else {
                code = *event->Value + 0x23;
            }
            gp4::Regs r = {};
            r.eax = event->Id == 0x1c0 ? (uint32_t)event->Value : event->Control;
            const uint32_t args[2] = {0x70, 4};
            gp4::call_regs_cdecl(0x005b4b30, r, args);
        }
        if (code == 0) {
            RequestScreenChange();
            return 1;
        }
        if (code == -1) {
            gp4::cdecl_<0x00500d30, void>(event->Id, event->Value, event->Control);
            return 1;
        }
        gp4::Regs r = {};
        r.eax = event->Control;
        const uint32_t query[1] = {event->Control};
        gp4::call_regs_cdecl(0x005b4ce0, r, query);
        const uint32_t type = r.eax;
        if (type == 10) {
            g_dwMenuBridge_SliderValueFromGui = *event->Value;
        } else if (type == 14) {
            const int32_t choice = *event->Value;
            g_nGuiChoice_SelectedValue = choice;
            const uint32_t which = event->Control;
            if (which == 0x1545) {
                code += choice;
            } else if (which == 0x8ae) {
                g_nGuiChoice_SelectedValue = choice + 1;
            } else {
                const uint32_t mapping = event->Id;
                if (mapping == 0xa4) {
                    g_nGuiChoice_SelectedValue = choice + 2;
                } else if (which == 0x1483) {
                    const uint32_t previous = g_nGfx_CurrentResolutionMode;
                    code += choice;
                    if (gp4::cdecl_<0x00500ec0, uint8_t>(choice) == 0) {
                        gp4::cdecl_<0x00500ec0, uint8_t>(previous);
                    }
                } else if (mapping == 0x177 && choice == 0) {
                    g_nGuiChoice_SelectedValue = 9;
                }
            }
        } else if (type == 15) {
            const int32_t row = *event->Value;
            g_nGuiList_ClickedRowIndex = row;
            if (event->Control == 0x1320) {
                code += row;
            }
        } else if (type == 3) {
            gp4::stdcall_<0x004fdca0, void>(*event->Value, g_szTextInput_Buffer, 0x40);
        }
        if (code != 0 && g_nMenuBridge_ScreenChangePending == 0) {
            QueueMenuEvent(code, id, value, control, argument);
        }
        return 1;
    }
    case 18:
        gp4::cdecl_<0x005429b2, void>();
        return 1;
    default:
        return 1;
    }
}

// The spec's event is one of twelve complete records at fixed unused addresses of the track-data buffer:
// whether Value holds a number or a wide string depends on the event's id and control.
GP4_IMPL(0x005002d0, MenuBridge_HandleGuiEvent,
         "stdcall(i32{=0x007d0000,0x007d0000,0x007d0000,0x007d0000,0x007d02c0,0x007d02c0,0x007d0040,0x007d0080,0x007d00c0,0x007d0100,0x007d0100,0x007d0140,0x007d0140,0x007d0180,0x007d0180,0x007d01c0,0x007d0200,0x007d0240,0x007d0280}) -> i32; seed=11; cases=1500; gfields={"
         // menu buttons
         "0x007d0004:u32{=2,2,2,4,5,6,17}, 0x007d0008:u32{=1,1,2,3,3,4,0x1fc,0x8b6,0x20047,0xa4,0x29}, 0x007d000c:ptr[8]:{0:u32[0..5]}, 0x007d0010:u32, 0x007d0014:u32, "
         // menu item selection
         "0x007d02c4:u32{=13}, 0x007d02c8:u32{=1,2,3,3,4,0x1fc,0x8b6,0x20047,0x29}, 0x007d02cc:ptr[8]:{0:u32}, 0x007d02d0:u32, 0x007d02d4:u32, "
         // list click
         "0x007d0044:u32{=7}, 0x007d0048:u32{=0x8b6,0x8b6,0x8b6,1}, 0x007d004c:ptr[8]:{0:u32{=0,0,0,1}}, 0x007d0050:u32, 0x007d0054:u32, "
         // button released
         "0x007d0084:u32{=16}, 0x007d0088:u32{=0x20047,0x20047,0x101b9,0x110cf,0x1146e,1,0x29}, 0x007d008c:ptr[8]:{0:u32}, 0x007d0090:u32, 0x007d0094:u32, "
         // events without operands
         "0x007d00c4:u32{=10,18,17,3,19,0,1}, 0x007d00c8:u32{=1,2,3}, 0x007d00cc:ptr[8]:{0:u32}, 0x007d00d0:u32, 0x007d00d4:u32, "
         // numeric options with a formatted text
         "0x007d0104:u32{=9}, 0x007d0108:u32{=1,0x25,0x26,0x27,0x28,0x29,0x2a,0x2b,0x2c,0x2d,0x2e,0xf3,0x1fc,2}, 0x007d010c:ptr[8]:{0:u32[0..10]}, 0x007d0110:u32{=0,9999,1,2,4,0x15a0,0xc21,0xc22,0xc23}, 0x007d0114:u32, "
         // sliders, choices, lists and times
         "0x007d0144:u32{=9}, 0x007d0148:u32{=1,2,0x1fc,0xa4,0x177}, 0x007d014c:ptr[8]:{0:i32{=0xfffffffd,0xfffffff0,0,1,2,5,10,99,1234,54321}}, 0x007d0150:u32{=1,2,4,0x8ae,0x1545,0x1320,0x15a0,0xc21,0xc22,0xc23}, 0x007d0154:u32, "
         // text boxes
         "0x007d0184:u32{=9}, 0x007d0188:u32{=0x16e,0x16e,2,3}, 0x007d018c:ptr[8]:{0:ptr[0x84]:{0*64/2:u16{=0,0x0a,0x1f,0x20,0x41,0x61,0x7f,0x80,0xff,0x141,0xff00,0x42,0x43}}}, 0x007d0190:u32{=0,3,3,0x1189,0x118a,0x118b,0x119f}, 0x007d0194:u32, "
         // choices with an offset
         "0x007d01c4:u32{=9}, 0x007d01c8:u32{=0xa4,0x177,0x177}, 0x007d01cc:ptr[8]:{0:u32{=0,0,1,2}}, 0x007d01d0:u32{=4}, 0x007d01d4:u32, "
         // resolution: negative choices, so that 0x00500ec0 keeps the mode
         "0x007d0204:u32{=9}, 0x007d0208:u32{=2,0x177}, 0x007d020c:ptr[8]:{0:u32{=0xfffffffe,0xfffffffd,0xffffffff}}, 0x007d0210:u32{=0x1483}, 0x007d0214:u32, "
         // choices that are their own event code
         "0x007d0244:u32{=9}, 0x007d0248:u32{=0x1c0,2}, 0x007d024c:ptr[8]:{0:u32{=0xfffffff3,0xfffffff2,0xffffffdd,0xffffffdc,0,1,5}}, 0x007d0250:u32{=0x150e,0x15e9}, 0x007d0254:u32, "
         // the byte option
         "0x007d0284:u32{=9}, 0x007d0288:u32{=0x5b}, 0x007d028c:ptr[8]:{0:u32}, 0x007d0290:u32{=0,1,2}, 0x007d0294:u32, "
         // control map
         "0x00aa2d38:nptr[0x100]:{0:u32{=1}, 4:u32{=0,1,2,3,0xffffffff}, 8:u32{=2}, 0xc:u32{=0,1,2,3,0xffffffff}, 0x10:u32{=3}, 0x14:u32{=1,2,3}, 0x18:u32{=0x1fc}, 0x1c:u32{=0,1,2,3}, 0x20:u32{=0x8b6}, 0x24:u32{=0,1,2,0x10}, 0x28:u32{=0x20047}, 0x2c:u32{=0,1,1,2,3,0xffffffff}, 0x30:u32{=0x101b9}, 0x34:u32{=0,1,1,2,3,0xffffffff}, 0x38:u32{=0x150e}, 0x3c:u32{=0,1,2,3}, 0x40:u32{=0x1545}, 0x44:u32{=1,2,3}, 0x48:u32{=0x8ae}, 0x4c:u32{=1,2,3}, 0x50:u32{=0x1483}, 0x54:u32{=1,2,3,4}, 0x58:u32{=0x1320}, 0x5c:u32{=1,2,3}, 0x60:u32{=0xc21}, 0x64:u32{=1,2,3}, 0x68:u32{=0x118a}, 0x6c:u32{=1,2,3}, 0x70:u32{=0x119f}, 0x74:u32{=0,1,2}, 0x78:u32{=0xc22}, 0x7c:u32{=0,1,2}, 0x80:u32{=4}, 0x84:u32{=1,2,3}, 0x88:u32{=0xa4}, 0x8c:u32{=1,4,9}}, "
         // current menu: two or three items
         "0x0082fd34:ptr[8]:{0:ptr[0x40]:{0:ptr[0x40]:{0:nptr[0x40]:{0x1a:u32{=0x00502f72}, 0x1e:u8{=0,0x80}}, 0xe:u32, 0x1a:u32{=0x00502f72}, 0x1e:u8{=0,0x80}, 0x1f:u8}, 0x1e:u8{=0,0x80}}}, "
         // bridge state
         "0x0066a200:u32{=0,1,0x55}, 0x00abc0a0:u32{=0,0x1fc,0x8b6,1}, 0x00abc0a4:u32{=0,2,0xa4,1}, 0x00abc0b4:u32{=0,0,0,0,0,0,1,2,0x20047,0x77}, 0x00abc070:u32{=0,0,0,0,0,1}, 0x00abc068:u32{=0,1,31,32,33}, 0x00aa3570:u8{=0,1}, 0x00aa3568:u32{=0x0081da6f,0x00829bc0,0x00829bc0,0x00827e15,0x1000}, 0x00abc08c:u32{=0,1,2}, 0x0066a050*22/4:u32{=1,0x1fc,0x29,0x8b6,0x20047,0x101b9,0x110cf}, 0x007ab02c*48/4:u32, 0x00abbfa0*48/4:u32, 0x0082fd6b:u8, 0x00a69878:u32{=0}, 0x00836036:u32{=0}, "
         // 0x00500ec0 fails at an empty back-buffer format list
         "0x007ad87c:u32{=0,1,2,3,0xffffffff}, 0x0066d0f8:u32{=0}, 0x00a4a2d4:u32{=1}, 0x00a6fe68:u32{=0}, 0x00a562e9:u8{=0}, 0x00abc0b0:u32{=0}, "
         // GUI manager, texts and controls
         "0x00b2dd0c:ptr[0x2800]:{0x26c8:ptr[0x100]:{0x1c:u32{=0}}}, "
         "0x00b471c4:ptr[0x1400]:{0x800:ptr[0x40]:{0:ptr[0x50]:{0x44:u32{=0x0046b3c0}}, 4:u32{=4}}, "
         "0x1d0:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=1}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}, "
         "0xb2c:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=4,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}, "
         "0xa18*11/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=3}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x80]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}, "
         "0xb38*4/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=3}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x80]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, "
         "0x00b3d530:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=10,14,15}}, 0x00b3d534:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=10,14,15,0}}, 0x00b3d538:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=3}}, 0x00b3d53c:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=14}}, "
         "0x00b3d5c0*10/4:ptr[0x200]:{0:u32{=0x005fa138}}, 0x00b3d648:ptr[0x200]:{0:u32{=0x005fa138}}, 0x00b3d698:ptr[0x200]:{0:u32{=0x005fa138}}, 0x00b3d7bc:ptr[0x200]:{0:u32{=0x005fa138}}, 0x00b3dd1c:ptr[0x200]:{0:u32{=0x005fa138}}, 0x00b3f804:ptr[0x200]:{0:u32{=0x005fa138}}, "
         "0x00b40bbc:ptr[0x400]:{0:u32{=0x005fa138}, 0x30:i32{=0}, 0x3c4:i32{=0}}, 0x00b40bc8:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=0}}, "
         "0x00b41b54:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=3}}, 0x00b42a40:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=14}}, 0x00b3f7e4:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=14}}, 0x00b42738:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=14}}, 0x00b421ac:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=15}}, 0x00b42964:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=10,14,15}}, 0x00b42cd0:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=10,14}}, 0x00b405b0:ptr[0x200]:{0:u32{=0x005fa138}, 0x30:i32{=10}}, 0x00b35afc*2/4:ptr[0x40]:{0x1c:u32{=0}}}")
