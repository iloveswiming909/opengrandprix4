// The null checks after its 40 allocations are waived: the callee reads through the null pointer (specs/coverage_waivers.tsv).
#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);

const uint32_t kScreenSize = 0x68;
const int kScreenCount = 0x28;
const int kEndOfItems = -1;

#pragma pack(push, 1)
struct LcdMember {                    // built by 0x0046bba0, which stamps a vtable
    uint32_t Vtable00;
    uint8_t Unknown04[0x2c];
};

// The steering-wheel display. The texts at +0x48..+0x12d are filled in elsewhere and drawn by the
// position items that get their addresses here.
struct GP4Lcd {
    void* Engine00;
    int32_t Unknown04;
    void* Session08;                  // language number at +0x10, folder and file name strings after it
    uint8_t Unknown0c[0x30];
    uint32_t Unknown3c;
    uint32_t Unknown40;
    uint32_t Unknown44;
    char LapsToGo48[10];
    char Fuel52[5];
    char CarNumber57[10];
    char NumberOfLaps61[10];
    char Runners6b[10];
    char PreviousLapRecord75[15];
    char TargetRecord84[15];
    char TimeToGo93[15];
    char SplitTimeA2[15];
    char TimeDifferenceB1[15];
    char LapTimeC0[15];
    char PitStopsToGoCF[5];
    char GapTimeUpD4[14];
    char GapTimeDownE2[14];
    char GapDriverUpF0[15];
    char GapDriverDownFF[15];
    char TyreSelection10E[8][4];
    uint8_t Unknown12E[2];
    LcdMember Member130;
    LcdMember Member160;
    uint8_t Unknown190[0xc];
    void* Screens19C[kScreenCount];
    int32_t Language23C;
};
#pragma pack(pop)
static_assert(offsetof(GP4Lcd, TyreSelection10E) == 0x10e, "TyreSelection10E");
static_assert(offsetof(GP4Lcd, Screens19C) == 0x19c, "Screens19C");
static_assert(sizeof(GP4Lcd) == 0x240, "size");

#define VTBL_LcdMember160 0x005f0818
#define LCD_STR(address) GP4_ARRAY(const char, address)

// Allocates a screen of the display and gives it its number.
#define NEW_SCREEN(slot, number)                                                                             \
    memory = heapAlloc(getHeap(), 0, kScreenSize);                                                           \
    screen = memory != nullptr ? gp4::thiscall_<0x0047ecf0, void*>(memory, number, self->Language23C,        \
                                                                   self->Engine00, self->Session08)          \
                               : nullptr;                                                                    \
    self->Screens19C[slot] = screen

// Appends items to the new screen: (number, label, object) for a text, (number, label, object, buffer) for
// a position; numbers from 0x34 up are positions.
template <class... Items>
static __forceinline void AddItems(void* target, Items... items) {
    gp4::cdecl_<0x0047edb0, int>(target, items..., kEndOfItems);
}

// Builds the in-car display: its 40 screens and the text and position items of each.
// FUNCTION: GP4 0x004798b0
GP4Lcd* __fastcall CGP4Lcd_Ctor(GP4Lcd* self, void* /*edx*/, int32_t unknown04, void* session, void* engine) {
    self->Unknown04 = unknown04;
    self->Engine00 = engine;
    self->Session08 = session;
    gp4::thiscall_<0x0046bba0, int>(&self->Member130);
    gp4::thiscall_<0x0046bba0, int>(&self->Member160);
    self->Member160.Vtable00 = VTBL_LcdMember160;
    self->Unknown44 = 0;
    self->Language23C = gp4::thiscall_<0x00476310, int>(session);
    for (int i = 0; i < kScreenCount; i++) self->Screens19C[i] = nullptr;
    const uint32_t lcd = gp4::thiscall_<0x00457200, uint32_t>(self->Engine00, LCD_STR(0x006418bc));  // "LCD"
    self->Unknown3c = 0;
    self->Unknown40 = 0;

    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    void* memory;
    void* screen;

    NEW_SCREEN(0, 0);
    AddItems(screen,0, LCD_STR(0x00643344), lcd,                               // "TEXT_FUEL"
              1, LCD_STR(0x00643350), lcd,                               // "TEXT_TYRES_LAPPED"
              2, LCD_STR(0x00643364), lcd,                               // "TEXT_LEAVE_THE_PITS"
              3, LCD_STR(0x00643378), lcd);                              // "TEXT_CAR_SETUP"
    NEW_SCREEN(1, 1);
    AddItems(screen,4, LCD_STR(0x006432f0), lcd,                               // "TEXT_SELECT_FUEL_FOR"
              0x2a, LCD_STR(0x00643308), lcd,                            // "TEXT_LESS_THAN"
              0x2b, LCD_STR(0x00643318), lcd,                            // "TEXT_GREATER_THAN"
              6, LCD_STR(0x0064332c), lcd,                               // "TEXT_LAP"
              0x38, LCD_STR(0x00643338), lcd, self->Fuel52);             // "POS_FUEL"
    NEW_SCREEN(2, 2);
    AddItems(screen,7, LCD_STR(0x00643294), lcd,                               // "TEXT_LAP_RACE"
              8, LCD_STR(0x006432a4), lcd,                               // "TEXT_CAR"
              9, LCD_STR(0x006432b0), lcd,                               // "TEXT_RUNNERS"
              0x35, LCD_STR(0x006432c0), lcd, self->Runners6b,           // "POS_RUNNERS"
              0x36, LCD_STR(0x006432cc), lcd, self->NumberOfLaps61,      // "POS_NUMBER_OF_LAPS"
              0x37, LCD_STR(0x006432e0), lcd, self->CarNumber57);        // "POS_CAR_NUMBER"
    NEW_SCREEN(3, 3);
    AddItems(screen,0xa, LCD_STR(0x0064327c), lcd,                             // "TEXT_ACCELERATED_TIME"
              0, LCD_STR(0x00643344), lcd,                               // "TEXT_FUEL"
              1, LCD_STR(0x00643350), lcd,                               // "TEXT_TYRES_LAPPED"
              2, LCD_STR(0x00643364), lcd,                               // "TEXT_LEAVE_THE_PITS"
              3, LCD_STR(0x00643378), lcd);                              // "TEXT_CAR_SETUP"
    NEW_SCREEN(4, 4);
    AddItems(screen,0x39, LCD_STR(0x00643264), lcd, self->PreviousLapRecord75);  // "POS_PREVIOUS_LAP_RECORD"
    NEW_SCREEN(5, 5);
    AddItems(screen,0xb, LCD_STR(0x00643234), lcd,                             // "TEXT_DATALOGGER_LINE1"
              0xc, LCD_STR(0x0064324c), lcd);                            // "TEXT_DATALOGGER_LINE2"
    NEW_SCREEN(6, 6);
    AddItems(screen,0xd, LCD_STR(0x0064321c), lcd);                            // "TEXT_SUSPENSION_FAILURE"
    NEW_SCREEN(7, 7);
    AddItems(screen,0xe, LCD_STR(0x00643208), lcd);                            // "TEXT_LOOSE_WHEEL"
    NEW_SCREEN(8, 8);
    AddItems(screen,0xf, LCD_STR(0x006431f8), lcd);                            // "TEXT_PUNCTURES"
    NEW_SCREEN(9, 9);
    AddItems(screen,0x10, LCD_STR(0x006431e4), lcd);                           // "TEXT_ENGINE_PROBLEM"
    NEW_SCREEN(0xa, 0xa);
    AddItems(screen,0x11, LCD_STR(0x006431c8), lcd);                           // "TEXT_TRANSMISSION_PROBLEM"
    NEW_SCREEN(0xb, 0xb);
    AddItems(screen,0x12, LCD_STR(0x006431b8), lcd);                           // "TEXT_OIL_LEAK"
    NEW_SCREEN(0xc, 0xc);
    AddItems(screen,0x13, LCD_STR(0x006431a0), lcd);                           // "TEXT_THROTTLE_PROBLEM"
    NEW_SCREEN(0xd, 0xd);
    AddItems(screen,0x14, LCD_STR(0x00643188), lcd);                           // "TEXT_ELECTRICAL_PROBLEM"
    NEW_SCREEN(0xe, 0xd);  // the original repeats number 0xd here
    AddItems(screen,0x15, LCD_STR(0x00643178), lcd);                           // "TEXT_WATER_LEAK"
    NEW_SCREEN(0xf, 0xf);
    AddItems(screen,0x16, LCD_STR(0x00643164), lcd);                           // "TEXT_BRAKE_PROBLEM"
    NEW_SCREEN(0x10, 0x10);
    AddItems(screen,8, LCD_STR(0x006432a4), lcd,                               // "TEXT_CAR"
              9, LCD_STR(0x006432b0), lcd,                               // "TEXT_RUNNERS"
              0x35, LCD_STR(0x006432c0), lcd, self->Runners6b,           // "POS_RUNNERS"
              0x37, LCD_STR(0x006432e0), lcd, self->CarNumber57);        // "POS_CAR_NUMBER"
    NEW_SCREEN(0x11, 0x11);
    AddItems(screen,0x24, LCD_STR(0x00643140), lcd,                            // "TEXT_SPLIT_TIME"
              0x3a, LCD_STR(0x00643150), lcd, self->TargetRecord84);     // "POS_TARGET_RECORD"
    NEW_SCREEN(0x21, 0x21);
    AddItems(screen,0x17, LCD_STR(0x00643134), lcd,                            // "TEXT_BEST"
              0x3a, LCD_STR(0x00643150), lcd, self->TargetRecord84);     // "POS_TARGET_RECORD"
    NEW_SCREEN(0x12, 0x12);
    AddItems(screen,0x18, LCD_STR(0x00643114), lcd,                            // "TEXT_LAPS_TO_GO"
              0x3b, LCD_STR(0x00643124), lcd, self->LapsToGo48);         // "POS_LAPS_TO_GO"
    NEW_SCREEN(0x13, 0x13);
    AddItems(screen,0x19, LCD_STR(0x006430f4), lcd,                            // "TEXT_TIME_TO_GO"
              8, LCD_STR(0x006432a4), lcd,                               // "TEXT_CAR"
              9, LCD_STR(0x006432b0), lcd,                               // "TEXT_RUNNERS"
              0x35, LCD_STR(0x006432c0), lcd, self->Runners6b,           // "POS_RUNNERS"
              0x3c, LCD_STR(0x00643104), lcd, self->TimeToGo93,            // "POS_TIME_TO_GO"
              0x37, LCD_STR(0x006432e0), lcd, self->CarNumber57);        // "POS_CAR_NUMBER"
    NEW_SCREEN(0x14, 0x14);
    AddItems(screen,0x1a, LCD_STR(0x006430e4), lcd);                           // "TEXT_WORN_TYRES"
    NEW_SCREEN(0x15, 0x15);
    AddItems(screen,0x1b, LCD_STR(0x006430cc), lcd);                           // "TEXT_MUST_COME_IN_NOW"
    NEW_SCREEN(0x16, 0x16);
    AddItems(screen,0x1c, LCD_STR(0x006430b8), lcd);                           // "TEXT_DISQUALIFIED"
    NEW_SCREEN(0x17, 0x17);
    AddItems(screen,0x1d, LCD_STR(0x006430a8), lcd);                           // "TEXT_FUEL_LOW"
    NEW_SCREEN(0x18, 0x18);
    AddItems(screen,0x1e, LCD_STR(0x00643098), lcd);                           // "TEXT_DRY_SOFT"
    NEW_SCREEN(0x19, 0x19);
    AddItems(screen,0x1f, LCD_STR(0x00643088), lcd);                           // "TEXT_DRY_HARD"
    NEW_SCREEN(0x1a, 0x1a);
    AddItems(screen,0x20, LCD_STR(0x00643074), lcd);                           // "TEXT_INTERMEDIATE"
    NEW_SCREEN(0x1b, 0x1b);
    AddItems(screen,0x21, LCD_STR(0x00643064), lcd);                           // "TEXT_WET_HARD"
    NEW_SCREEN(0x1c, 0x1c);
    AddItems(screen,0x22, LCD_STR(0x00643054), lcd);                           // "TEXT_WET_SOFT"
    NEW_SCREEN(0x1d, 0x1d);
    AddItems(screen,0x23, LCD_STR(0x00643044), lcd);                           // "TEXT_MONSOON"
    NEW_SCREEN(0x1e, 0x1e);
    AddItems(screen,0x24, LCD_STR(0x00643140), lcd,                            // "TEXT_SPLIT_TIME"
              0x3d, LCD_STR(0x00643034), lcd, self->SplitTimeA2);        // "POS_SPLIT_TIME"
    NEW_SCREEN(0x1f, 0x1f);
    AddItems(screen,0x3e, LCD_STR(0x00643020), lcd, self->TimeDifferenceB1);   // "POS_TIME_DIFFERENCE"
    NEW_SCREEN(0x20, 0x20);
    AddItems(screen,0x25, LCD_STR(0x00643000), lcd,                            // "TEXT_LAPTIME"
              0x3f, LCD_STR(0x00643010), lcd, self->LapTimeC0);          // "POS_LAP_TIME"
    NEW_SCREEN(0x22, 0x22);
    AddItems(screen,0x42, LCD_STR(0x00642fdc), lcd, self->GapTimeUpD4,         // "POS_GAPTIME_UP"
              0x40, LCD_STR(0x00642fec), lcd, self->GapDriverUpF0);      // "POS_GAP_DRIVER_UP"
    NEW_SCREEN(0x23, 0x23);
    AddItems(screen,0x43, LCD_STR(0x00642fb4), lcd, self->GapTimeDownE2,       // "POS_GAPTIME_DOWN"
              0x41, LCD_STR(0x00642fc8), lcd, self->GapDriverDownFF);    // "POS_GAP_DRIVER_DOWN"
    NEW_SCREEN(0x24, 0x24);
    AddItems(screen,0x28, LCD_STR(0x00642eb8), lcd,                            // "TEXT_TYRE_TYPE"
              0x2a, LCD_STR(0x00643308), lcd,                            // "TEXT_LESS_THAN"
              0x2b, LCD_STR(0x00643318), lcd,                            // "TEXT_GREATER_THAN"
              0x30, LCD_STR(0x00642ec8), lcd,                            // "TEXT_SELECT_TYRE_SET"
              0x31, LCD_STR(0x00642ee0), lcd,                            // "TEXT_COMPLETED_LAPS"
              0x44, LCD_STR(0x00642ef4), lcd, self->TyreSelection10E[0],   // "POS_TYRE_SELECTION_STR1" to 8
              0x46, LCD_STR(0x00642f0c), lcd, self->TyreSelection10E[1],
              0x47, LCD_STR(0x00642f24), lcd, self->TyreSelection10E[2],
              0x48, LCD_STR(0x00642f3c), lcd, self->TyreSelection10E[3],
              0x49, LCD_STR(0x00642f54), lcd, self->TyreSelection10E[4],
              0x4a, LCD_STR(0x00642f6c), lcd, self->TyreSelection10E[5],
              0x4b, LCD_STR(0x00642f84), lcd, self->TyreSelection10E[6],
              0x4c, LCD_STR(0x00642f9c), lcd, self->TyreSelection10E[7]);
    NEW_SCREEN(0x25, 0x25);
    AddItems(screen,0x28, LCD_STR(0x00642eb8), lcd,                            // "TEXT_TYRE_TYPE"
              0x27, LCD_STR(0x00642e38), lcd,                            // "TEXT_FUEL_LAPS"
              0x45, LCD_STR(0x00642e48), lcd, self->PitStopsToGoCF,      // "POS_PITSTOPS_TO_GO"
              0x26, LCD_STR(0x00642e5c), lcd,                            // "TEXT_PITSTOPS_TO_GO"
              0x28, LCD_STR(0x00642eb8), lcd,                            // "TEXT_TYRE_TYPE"
              0x2c, LCD_STR(0x00642e70), lcd,                            // "TEXT_LESS_THAN1"
              0x2d, LCD_STR(0x00642e80), lcd,                            // "TEXT_GREATER_THAN1"
              0x2e, LCD_STR(0x00642e94), lcd,                            // "TEXT_LESS_THAN2"
              0x2f, LCD_STR(0x00642ea4), lcd,                            // "TEXT_GREATER_THAN2"
              0x38, LCD_STR(0x00643338), lcd, self->Fuel52);             // "POS_FUEL"
    NEW_SCREEN(0x26, 0x26);
    AddItems(screen,0x29, LCD_STR(0x00642e2c), lcd);                           // "TEXT_FIRE"
    NEW_SCREEN(0x27, 0x27);
    AddItems(screen,0x32, LCD_STR(0x00642e00), lcd,                            // "TEXT_ACCELERATED_TIME_MESSAGE"
              0x33, LCD_STR(0x00642e20), lcd);                           // "TEXT_CANCEL"
    return self;
}
GP4_IMPL(0x004798b0, CGP4Lcd_Ctor,
         "thiscall(ptr[0x248]:bytes, i32, ptr[0x60]:{0x10:u32{=0,1}, "
         "0x18*3/0x10:ptr[0x20]+1:{0:u8{=0,1,0xfd,0xfe,0xff}, 1*0x1f/1:u8{=0x41,0x42,0x43}}, "
         "0x1c*3/0x10:u32{=0,1,2,3,5,8}, 0x20*3/0x10:u32{=0x1f}}, "
         "ptr[0x1e0]:{0x1b0:u32[0..4], 0x1d0:ptr[0x220]:{0*4/0x88:u32{=0x0044434c,0x0064636c,0x41}}}) -> u32; "
         "files={*.uni!:empty, *.pos!:text[0..3]{POS_FUEL|#|TEXT_FUEL|#.5}}; maxinsn=400000000; cases=40; wall=3600")
