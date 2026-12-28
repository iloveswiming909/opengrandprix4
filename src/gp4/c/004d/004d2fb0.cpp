#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct EngineAudio_004d2fb0 {
    uint8_t Unknown00[0x6a];
    uint16_t FrequencyBase;
    int16_t AccAtt;
    int16_t AccMin;
    int16_t AccMax;
    uint16_t Unknown72;
    int16_t AccAccVolOffset;
    int16_t AccDecVolOffset;
    int16_t AccMasterVolOffset;
    int16_t DecAtt;
    int16_t DecMin;
    int16_t DecMax;
    uint16_t Unknown80;
    int16_t DecAccVolOffset;
    int16_t DecDecVolOffset;
    int16_t DecMasterVolOffset;
    uint16_t FrequencyOffset[8];
    uint8_t Unknown98[4];
    void* Sink9c;
    void* SinkA0;
    uint8_t UnknownA4[0x5c];
};
#pragma pack(pop)

// Original stack block, low to high address: highFade, lowFade, volumeOffset,
// high, frequencyOffset, low, mute. One struct fixes that relative layout.
struct SampleArrays_004d2fb0 {
    int16_t highFade[8];
    int16_t lowFade[8];
    int16_t volumeOffset[8];
    int16_t high[8];
    uint16_t frequencyOffset[8];
    int16_t low[8];
    int32_t mute[8];
};

#define STR_MUTE_004d2fb0 GP4_ARRAY(const char, 0x006602d0)
#define STR_VOLOFFSET_004d2fb0 GP4_ARRAY(const char, 0x006602d8)
#define STR_FREQOFFSET_004d2fb0 GP4_ARRAY(const char, 0x006602e4)
#define STR_LOWFADE_004d2fb0 GP4_ARRAY(const char, 0x006602f0)
#define STR_HIGHFADE_004d2fb0 GP4_ARRAY(const char, 0x006602fc)
#define STR_LOW_004d2fb0 GP4_ARRAY(const char, 0x00660308)
#define STR_HIGH_004d2fb0 GP4_ARRAY(const char, 0x00660310)
#define STR_SAMPLE4D_004d2fb0 GP4_ARRAY(const char, 0x00660318)
#define STR_SAMPLE3D_004d2fb0 GP4_ARRAY(const char, 0x00660324)
#define STR_SAMPLE2D_004d2fb0 GP4_ARRAY(const char, 0x00660330)
#define STR_SAMPLE1D_004d2fb0 GP4_ARRAY(const char, 0x0066033c)
#define STR_SAMPLE4A_004d2fb0 GP4_ARRAY(const char, 0x00660348)
#define STR_SAMPLE3A_004d2fb0 GP4_ARRAY(const char, 0x00660354)
#define STR_SAMPLE2A_004d2fb0 GP4_ARRAY(const char, 0x00660360)
#define STR_SAMPLE1A_004d2fb0 GP4_ARRAY(const char, 0x0066036c)
#define STR_VOLUMEFADE_004d2fb0 GP4_ARRAY(const char, 0x00660378)
#define STR_RPMDECEL_004d2fb0 GP4_ARRAY(const char, 0x00660384)
#define STR_RPMACCEL_004d2fb0 GP4_ARRAY(const char, 0x00660390)
#define STR_ENGINE_004d2fb0 GP4_ARRAY(const char, 0x0066039c)
#define STR_DECATT_004d2fb0 GP4_ARRAY(const char, 0x006603a8)
#define STR_DECMIN_004d2fb0 GP4_ARRAY(const char, 0x006603b4)
#define STR_DECMAX_004d2fb0 GP4_ARRAY(const char, 0x006603c0)
#define STR_DECDECVOLOFFSET_004d2fb0 GP4_ARRAY(const char, 0x006603cc)
#define STR_DECACCVOLOFFSET_004d2fb0 GP4_ARRAY(const char, 0x006603e0)
#define STR_DECMASTERVOLOFFSET_004d2fb0 GP4_ARRAY(const char, 0x006603f4)
#define STR_ACCATT_004d2fb0 GP4_ARRAY(const char, 0x0066040c)
#define STR_ACCMIN_004d2fb0 GP4_ARRAY(const char, 0x00660418)
#define STR_ACCMAX_004d2fb0 GP4_ARRAY(const char, 0x00660424)
#define STR_ACCDECVOLOFFSET_004d2fb0 GP4_ARRAY(const char, 0x00660430)
#define STR_ACCACCVOLOFFSET_004d2fb0 GP4_ARRAY(const char, 0x00660444)
#define STR_ACCMASTERVOLOFFSET_004d2fb0 GP4_ARRAY(const char, 0x00660458)
#define STR_ENGINE2_004d2fb0 GP4_ARRAY(const char, 0x00660470)
#define STR_DELIM_004d2fb0 GP4_ARRAY(const char, 0x0063e31c)
#define FLT_005f0e98 GP4_GLOBAL(float, 0x005f0e98)

static char* Find_004d2fb0(char* text, const char* needle) {
    return reinterpret_cast<char*>(gp4::cdecl_<0x005db400, int32_t>(text, needle));
}

static int32_t ToInt_004d2fb0(char* text) {
    return gp4::cdecl_<0x005ddbb4, int32_t>(text, 0, 10);
}

static int32_t Field_004d2fb0(char* section, const char* key, uint32_t valueOffset, int32_t* out) {
    char* field = Find_004d2fb0(section, key);
    if (field == 0) {
        return 0;
    }
    char* value = field + valueOffset;
    if (Find_004d2fb0(value, STR_DELIM_004d2fb0) == 0) {
        return 0;
    }
    *out = ToInt_004d2fb0(value);
    return 1;
}

// Parses the audio INI text ([Engine]/[SampleN]/[Engine2] sections); the stack
// locals below are intentionally left uninitialised exactly as in the original.
// FUNCTION: GP4 0x004d2fb0
int32_t __fastcall FUN_004d2fb0(EngineAudio_004d2fb0* self, void* /*edx*/, char* text, int32_t /*unused*/) {
    int32_t volumeFade = 0;
    char* engine = Find_004d2fb0(text, STR_ENGINE_004d2fb0);
    if (engine != 0) {
        int32_t ignored = 0;
        Field_004d2fb0(engine, STR_RPMACCEL_004d2fb0, 9, &ignored);
        Field_004d2fb0(engine, STR_RPMDECEL_004d2fb0, 9, &ignored);
        Field_004d2fb0(engine, STR_VOLUMEFADE_004d2fb0, 0xb, &volumeFade);
    }

    SampleArrays_004d2fb0 arrays;
    int16_t (&highFade)[8] = arrays.highFade;
    int16_t (&lowFade)[8] = arrays.lowFade;
    int16_t (&volumeOffset)[8] = arrays.volumeOffset;
    int16_t (&high)[8] = arrays.high;
    uint16_t (&frequencyOffset)[8] = arrays.frequencyOffset;
    int16_t (&low)[8] = arrays.low;
    int32_t (&mute)[8] = arrays.mute;

    for (uint32_t i = 0; i < 8; ++i) {
        char* section = 0;
        switch (i) {
        case 0: section = Find_004d2fb0(text, STR_SAMPLE1A_004d2fb0); break;
        case 1: section = Find_004d2fb0(text, STR_SAMPLE2A_004d2fb0); break;
        case 2: section = Find_004d2fb0(text, STR_SAMPLE3A_004d2fb0); break;
        case 3: section = Find_004d2fb0(text, STR_SAMPLE4A_004d2fb0); break;
        case 4: section = Find_004d2fb0(text, STR_SAMPLE1D_004d2fb0); break;
        case 5: section = Find_004d2fb0(text, STR_SAMPLE2D_004d2fb0); break;
        case 6: section = Find_004d2fb0(text, STR_SAMPLE3D_004d2fb0); break;
        case 7: section = Find_004d2fb0(text, STR_SAMPLE4D_004d2fb0); break;
        }
        if (section == 0) {
            continue;
        }

        int32_t value = 0;
        if (Field_004d2fb0(section, STR_HIGH_004d2fb0, 5, &value)) {
            high[i] = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(section, STR_LOW_004d2fb0, 4, &value)) {
            low[i] = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(section, STR_HIGHFADE_004d2fb0, 9, &value)) {
            highFade[i] = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(section, STR_LOWFADE_004d2fb0, 8, &value)) {
            lowFade[i] = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(section, STR_FREQOFFSET_004d2fb0, 0xb, &value)) {
            frequencyOffset[i] = static_cast<uint16_t>(value);
        }
        if (Field_004d2fb0(section, STR_VOLOFFSET_004d2fb0, 0xa, &value)) {
            volumeOffset[i] = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(section, STR_MUTE_004d2fb0, 5, &value)) {
            mute[i] = value;
        }
    }

    char* engine2 = Find_004d2fb0(text, STR_ENGINE2_004d2fb0);
    if (engine2 != 0) {
        int32_t value = 0;
        if (Field_004d2fb0(engine2, STR_ACCMASTERVOLOFFSET_004d2fb0, 0x14, &value)) {
            self->AccMasterVolOffset = static_cast<int16_t>(value * 100);
        }
        if (Field_004d2fb0(engine2, STR_ACCACCVOLOFFSET_004d2fb0, 0x11, &value)) {
            self->AccAccVolOffset = static_cast<int16_t>(value * 100);
        }
        if (Field_004d2fb0(engine2, STR_ACCDECVOLOFFSET_004d2fb0, 0x11, &value)) {
            self->AccDecVolOffset = static_cast<int16_t>(value * 100);
        }
        if (Field_004d2fb0(engine2, STR_ACCMAX_004d2fb0, 8, &value)) {
            self->AccMax = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(engine2, STR_ACCMIN_004d2fb0, 8, &value)) {
            self->AccMin = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(engine2, STR_ACCATT_004d2fb0, 8, &value)) {
            self->AccAtt = static_cast<int16_t>(value * 100);
        }
        if (Field_004d2fb0(engine2, STR_DECMASTERVOLOFFSET_004d2fb0, 0x14, &value)) {
            self->DecMasterVolOffset = static_cast<int16_t>(value * 100);
        }
        if (Field_004d2fb0(engine2, STR_DECACCVOLOFFSET_004d2fb0, 0x11, &value)) {
            self->DecAccVolOffset = static_cast<int16_t>(value * 100);
        }
        if (Field_004d2fb0(engine2, STR_DECDECVOLOFFSET_004d2fb0, 0x11, &value)) {
            self->DecDecVolOffset = static_cast<int16_t>(value * 100);
        }
        if (Field_004d2fb0(engine2, STR_DECMAX_004d2fb0, 8, &value)) {
            self->DecMax = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(engine2, STR_DECMIN_004d2fb0, 8, &value)) {
            self->DecMin = static_cast<int16_t>(value);
        }
        if (Field_004d2fb0(engine2, STR_DECATT_004d2fb0, 8, &value)) {
            self->DecAtt = static_cast<int16_t>(value * 100);
        }
    }

    int32_t scaledVolumeFade = volumeFade * 100;
    void* event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->Sink9c, 7));
    if (event != 0) {
        float value = static_cast<float>(scaledVolumeFade & 0xffff);
        gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&value));
    }
    event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(self->SinkA0, 7));
    if (event != 0) {
        float value = static_cast<float>(scaledVolumeFade & 0xffff);
        gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&value));
    }

    for (uint32_t i = 0; i < 8; ++i) {
        void* sink = i < 4 ? self->Sink9c : self->SinkA0;
        uint32_t slot = i & 3;
        uint32_t base = slot * 7;
        event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(sink, base + 8));
        if (event != 0) {
            float value = static_cast<float>(high[i]);
            gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&value));
        }
        event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(sink, base + 9));
        if (event != 0) {
            float value = static_cast<float>(low[i]);
            gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&value));
        }
        event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(sink, base + 0xa));
        if (event != 0) {
            float value = static_cast<float>(highFade[i]);
            gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&value));
        }
        event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(sink, base + 0xb));
        if (event != 0) {
            float value = static_cast<float>(lowFade[i]);
            gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&value));
        }
        event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(sink, base + 0xd));
        if (event != 0) {
            int16_t scaled = static_cast<int16_t>(volumeOffset[i] * 100);
            float value = static_cast<float>(scaled);
            gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&value));
        }

        self->FrequencyOffset[i] = frequencyOffset[i];
        float frequency = 0.0f;
        if (frequencyOffset[i] != 0) {
            int32_t divisor = self->FrequencyBase / static_cast<uint32_t>(frequencyOffset[i]);
            frequency = static_cast<float>(divisor) * FLT_005f0e98;
        }
        event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(sink, base + 0xc));
        if (event != 0) {
            gp4::thiscall_<0x005ab5e0, int32_t>(event, *reinterpret_cast<int32_t*>(&frequency));
        }

        event = reinterpret_cast<void*>(gp4::thiscall_<0x005ab750, int32_t>(sink, (slot + 2) * 7));
        if (event != 0) {
            gp4::thiscall_<0x005ab5c0, int32_t>(event, mute[i] == 1);
        }
    }
    return 0;
}

GP4_IMPL(0x004d2fb0, FUN_004d2fb0, "thiscall(ptr[0xa8]:{*bytes, 0x9c:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=64}, 6:u16{=40}, 8:ptr[0x100]:{0*36/4:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}}, 0xa0:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=64}, 6:u16{=40}, 8:ptr[0x100]:{0*36/4:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}}}, ptr[0x3e0]:{0:u32{=0x676e455b,0x41414141}, 4:u32{=0x5d656e69}, 8:u32{=0x50520a0d}, 12:u32{=0x6363414d,0x41414141}, 16:u32{=0x313d6c65}, 20:u32{=0x50520a0d}, 24:u32{=0x6365444d,0x41414141}, 28:u32{=0x323d6c65}, 32:u32{=0x6f560a0d}, 36:u32{=0x656d756c,0x41414141}, 40:u32{=0x65646146}, 44:u32{=0x0a0d333d}, 48:u32{=0x6d61535b}, 52:u32{=0x31656c70}, 56:u32{=0x0a0d5d41}, 60:u32{=0x68676948,0x41414141}, 64:u32{=0x0d30313d}, 68:u32{=0x776f4c0a}, 72:u32{=0x0d31313d}, 76:u32{=0x6769480a}, 80:u32{=0x64614668,0x41414141}, 84:u32{=0x32313d65}, 88:u32{=0x6f4c0a0d}, 92:u32{=0x64614677,0x41414141}, 96:u32{=0x33313d65}, 100:u32{=0x72460a0d}, 104:u32{=0x664f7165,0x41414141}, 108:u32{=0x74657366}, 112:u32{=0x0d34313d}, 116:u32{=0x6c6f560a}, 120:u32{=0x7366664f,0x41414141}, 124:u32{=0x313d7465}, 128:u32{=0x4d0a0d35}, 132:u32{=0x3d657475,0x41414141}, 136:u32{=0x5b0a0d31}, 139:u32{=0x6d61535b}, 143:u32{=0x32656c70}, 147:u32{=0x0a0d5d41}, 151:u32{=0x68676948}, 155:u32{=0x0d30313d}, 159:u32{=0x776f4c0a}, 163:u32{=0x0d31313d}, 167:u32{=0x6769480a}, 171:u32{=0x64614668}, 175:u32{=0x32313d65}, 179:u32{=0x6f4c0a0d}, 183:u32{=0x64614677}, 187:u32{=0x33313d65}, 191:u32{=0x72460a0d}, 195:u32{=0x664f7165}, 199:u32{=0x74657366}, 203:u32{=0x0d34313d}, 207:u32{=0x6c6f560a}, 211:u32{=0x7366664f}, 215:u32{=0x313d7465}, 219:u32{=0x4d0a0d35}, 223:u32{=0x3d657475}, 227:u32{=0x5b0a0d31}, 230:u32{=0x6d61535b}, 234:u32{=0x33656c70}, 238:u32{=0x0a0d5d41}, 242:u32{=0x68676948}, 246:u32{=0x0d30313d}, 250:u32{=0x776f4c0a}, 254:u32{=0x0d31313d}, 258:u32{=0x6769480a}, 262:u32{=0x64614668}, 266:u32{=0x32313d65}, 270:u32{=0x6f4c0a0d}, 274:u32{=0x64614677}, 278:u32{=0x33313d65}, 282:u32{=0x72460a0d}, 286:u32{=0x664f7165}, 290:u32{=0x74657366}, 294:u32{=0x0d34313d}, 298:u32{=0x6c6f560a}, 302:u32{=0x7366664f}, 306:u32{=0x313d7465}, 310:u32{=0x4d0a0d35}, 314:u32{=0x3d657475}, 318:u32{=0x5b0a0d31}, 321:u32{=0x6d61535b}, 325:u32{=0x34656c70}, 329:u32{=0x0a0d5d41}, 333:u32{=0x68676948}, 337:u32{=0x0d30313d}, 341:u32{=0x776f4c0a}, 345:u32{=0x0d31313d}, 349:u32{=0x6769480a}, 353:u32{=0x64614668}, 357:u32{=0x32313d65}, 361:u32{=0x6f4c0a0d}, 365:u32{=0x64614677}, 369:u32{=0x33313d65}, 373:u32{=0x72460a0d}, 377:u32{=0x664f7165}, 381:u32{=0x74657366}, 385:u32{=0x0d34313d}, 389:u32{=0x6c6f560a}, 393:u32{=0x7366664f}, 397:u32{=0x313d7465}, 401:u32{=0x4d0a0d35}, 405:u32{=0x3d657475}, 409:u32{=0x5b0a0d31}, 412:u32{=0x6d61535b}, 416:u32{=0x31656c70}, 420:u32{=0x0a0d5d44}, 424:u32{=0x68676948}, 428:u32{=0x0d30313d}, 432:u32{=0x776f4c0a}, 436:u32{=0x0d31313d}, 440:u32{=0x6769480a}, 444:u32{=0x64614668}, 448:u32{=0x32313d65}, 452:u32{=0x6f4c0a0d}, 456:u32{=0x64614677}, 460:u32{=0x33313d65}, 464:u32{=0x72460a0d}, 468:u32{=0x664f7165}, 472:u32{=0x74657366}, 476:u32{=0x0d34313d}, 480:u32{=0x6c6f560a}, 484:u32{=0x7366664f}, 488:u32{=0x313d7465}, 492:u32{=0x4d0a0d35}, 496:u32{=0x3d657475}, 500:u32{=0x5b0a0d31}, 503:u32{=0x6d61535b}, 507:u32{=0x32656c70}, 511:u32{=0x0a0d5d44}, 515:u32{=0x68676948}, 519:u32{=0x0d30313d}, 523:u32{=0x776f4c0a}, 527:u32{=0x0d31313d}, 531:u32{=0x6769480a}, 535:u32{=0x64614668}, 539:u32{=0x32313d65}, 543:u32{=0x6f4c0a0d}, 547:u32{=0x64614677}, 551:u32{=0x33313d65}, 555:u32{=0x72460a0d}, 559:u32{=0x664f7165}, 563:u32{=0x74657366}, 567:u32{=0x0d34313d}, 571:u32{=0x6c6f560a}, 575:u32{=0x7366664f}, 579:u32{=0x313d7465}, 583:u32{=0x4d0a0d35}, 587:u32{=0x3d657475}, 591:u32{=0x5b0a0d31}, 594:u32{=0x6d61535b}, 598:u32{=0x33656c70}, 602:u32{=0x0a0d5d44}, 606:u32{=0x68676948}, 610:u32{=0x0d30313d}, 614:u32{=0x776f4c0a}, 618:u32{=0x0d31313d}, 622:u32{=0x6769480a}, 626:u32{=0x64614668}, 630:u32{=0x32313d65}, 634:u32{=0x6f4c0a0d}, 638:u32{=0x64614677}, 642:u32{=0x33313d65}, 646:u32{=0x72460a0d}, 650:u32{=0x664f7165}, 654:u32{=0x74657366}, 658:u32{=0x0d34313d}, 662:u32{=0x6c6f560a}, 666:u32{=0x7366664f}, 670:u32{=0x313d7465}, 674:u32{=0x4d0a0d35}, 678:u32{=0x3d657475}, 682:u32{=0x5b0a0d31}, 685:u32{=0x6d61535b}, 689:u32{=0x34656c70}, 693:u32{=0x0a0d5d44}, 697:u32{=0x68676948}, 701:u32{=0x0d30313d}, 705:u32{=0x776f4c0a}, 709:u32{=0x0d31313d}, 713:u32{=0x6769480a}, 717:u32{=0x64614668}, 721:u32{=0x32313d65}, 725:u32{=0x6f4c0a0d}, 729:u32{=0x64614677}, 733:u32{=0x33313d65}, 737:u32{=0x72460a0d}, 741:u32{=0x664f7165}, 745:u32{=0x74657366}, 749:u32{=0x0d34313d}, 753:u32{=0x6c6f560a}, 757:u32{=0x7366664f}, 761:u32{=0x313d7465}, 765:u32{=0x4d0a0d35}, 769:u32{=0x3d657475}, 773:u32{=0x5b0a0d31}, 776:u32{=0x676e455b,0x41414141}, 780:u32{=0x32656e69}, 784:u32{=0x410a0d5d}, 788:u32{=0x4d5f6363,0x41414141}, 792:u32{=0x65747361}, 796:u32{=0x6c6f5672}, 800:u32{=0x5366664f}, 804:u32{=0x313d7465}, 808:u32{=0x63410a0d}, 812:u32{=0x63415f63,0x41414141}, 816:u32{=0x6c6f5663}, 820:u32{=0x5366664f}, 824:u32{=0x323d7465}, 828:u32{=0x63410a0d}, 832:u32{=0x65445f63,0x41414141}, 836:u32{=0x6c6f5663}, 840:u32{=0x5366664f}, 844:u32{=0x333d7465}, 848:u32{=0x63410a0d}, 852:u32{=0x614d5f63,0x41414141}, 856:u32{=0x0d343d78}, 860:u32{=0x6363410a}, 864:u32{=0x6e694d5f,0x41414141}, 868:u32{=0x0a0d353d}, 872:u32{=0x5f636341}, 876:u32{=0x3d747441,0x41414141}, 880:u32{=0x440a0d36}, 884:u32{=0x4d5f6365,0x41414141}, 888:u32{=0x65747361}, 892:u32{=0x6c6f5672}, 896:u32{=0x5366664f}, 900:u32{=0x373d7465}, 904:u32{=0x65440a0d}, 908:u32{=0x63415f63,0x41414141}, 912:u32{=0x6c6f5663}, 916:u32{=0x5366664f}, 920:u32{=0x383d7465}, 924:u32{=0x65440a0d}, 928:u32{=0x65445f63,0x41414141}, 932:u32{=0x6c6f5663}, 936:u32{=0x5366664f}, 940:u32{=0x393d7465}, 944:u32{=0x65440a0d}, 948:u32{=0x614d5f63,0x41414141}, 952:u32{=0x30313d78}, 956:u32{=0x65440a0d}, 960:u32{=0x694d5f63,0x41414141}, 964:u32{=0x31313d6e}, 968:u32{=0x65440a0d}, 972:u32{=0x74415f63,0x41414141}, 976:u32{=0x32313d74}, 980:u32{=0x00000a0d,0x0000000d}}, i32{=0x3d8}) -> i32")
