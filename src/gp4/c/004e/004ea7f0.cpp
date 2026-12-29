#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct AnimKey_004ea7f0 {               // 0x1c bytes
    float Position[3];
    float Rotation[4];                  // quaternion
};
struct Animation_004ea7f0 {             // 0x60 bytes
    char* MeshName;
    int32_t Mesh;                       // index of MeshName in the owner's MeshNames
    int32_t KeyCount;
    int32_t* KeyTimes;
    AnimKey_004ea7f0* Keys;
    float Matrix[16];
    int32_t Tail54[3];
};
struct AnimationSlots_004ea7f0 {
    int32_t First;
    int32_t Second;                     // the "_p2" file of the same name
};
struct AnimationSet_004ea7f0 {
    uint8_t Unknown00[4];
    int32_t MeshCount;
    uint8_t Unknown08[4];
    int32_t SecondaryBase;              // where the animations of the secondary name table start
    uint8_t Unknown10[4];
    int32_t LastFree;                   // "_p2" animations are stored from the end downwards
    AnimationSlots_004ea7f0* Slots;
    uint8_t Unknown1c[0x10];
    uint8_t Mirror;
    uint8_t Unknown2d[0xf];
    Animation_004ea7f0* Animations;
    uint8_t* Marks;                     // one byte per animation, from the caller
    uint8_t Unknown44[0x8930];
    const char** MeshNames;
    int32_t* MeshAnimations;            // per mesh: its first animation, or -1
};
struct AnimationNames_004ea7f0 {        // *0x00a539bc
    uint8_t Unknown000[0x16c];
    int32_t PrimaryCount;
    int32_t SecondaryCount;
    uint8_t Unknown174[0xf];
    uint8_t Flag183;
    uint8_t Unknown184[0x4bc];
    const char** PrimaryNames;
    const char** SecondaryNames;
};
#pragma pack(pop)

#define DAT_00a539bc GP4_GLOBAL(AnimationNames_004ea7f0*, 0x00a539bc)
#define DAT_005f06b0 GP4_GLOBAL(const float, 0x005f06b0)    // the mirroring factor
#define DAT_005f04dc GP4_GLOBAL(const float, 0x005f04dc)

static const int kFail = (int)0x80004005;   // E_FAIL
static const int kSecondaryNames = 1000;    // indices of the secondary name table start here
static const float kPi = 3.14159274f;

static void ReadFromFile(void* out, int size, int count, int file) {
    gp4::cdecl_<0x005dc726, int>(out, size, count, file);
}

static int FindName(const char** names, int count, const char* name) {
    return gp4::stdcall_<0x004fb960, int>(names, count, name);
}

static bool StringsEqual(const char* a, const char* b) {
    while (*a == *b) {
        if (*a == '\0') {
            return true;
        }
        a++;
        b++;
    }
    return false;
}

static void ScaleRow(float* matrix, int row) {
    for (int i = 0; i < 4; i++) {
        matrix[row * 4 + i] *= DAT_005f06b0;
    }
}

static void ScaleColumn(float* matrix, int column) {
    for (int i = 0; i < 4; i++) {
        matrix[i * 4 + column] *= DAT_005f06b0;
    }
}

// D3DXMatrixRotationX / D3DXMatrixRotationY by half a turn, then matrix = matrix * rotation.
static void HalfTurnAboutX(float* matrix) {
    float rotation[16];
    gp4::stdcall_<0x0055ce65, int>(rotation, kPi);
    gp4::stdcall_<0x0055c3ee, int>(matrix, matrix, rotation);
}

static void HalfTurnAboutY(float* matrix) {
    float rotation[16];
    gp4::stdcall_<0x0055cf02, int>(rotation, kPi);
    matrix[5] *= DAT_005f06b0;
    gp4::stdcall_<0x0055c3ee, int>(matrix, matrix, rotation);
}

// Mirrors one key: swaps the quaternion's components in pairs, then changes the sign of the third row and
// column of the rotation it stands for, and of the x position.
static void MirrorKey(AnimKey_004ea7f0* key) {
    float* rotation = key->Rotation;
    const float x = rotation[0];
    const float z = rotation[2];
    rotation[0] = rotation[1];
    rotation[1] = x;
    rotation[2] = rotation[3];
    rotation[3] = z;

    float matrix[16];
    gp4::stdcall_<0x0055d0b3, int>(matrix, rotation);    // D3DXMatrixRotationQuaternion
    ScaleColumn(matrix, 2);
    ScaleRow(matrix, 2);
    gp4::stdcall_<0x0055d941, int>(rotation, matrix);    // D3DXQuaternionRotationMatrix
    key->Position[0] *= DAT_005f06b0;
}

// Loads one animation file: the mesh it moves, a matrix, the keys (time, position, rotation) and three more
// dwords. The file's base name, looked up in the two global name tables, gives the animation's index; a "_p2"
// file goes to the end of the table instead. Every second and third animation of the secondary table gets one
// key fixed: the key before last is interpolated again after the last one was made equal to the first, or the
// first key is taken from the end of the previous animation.
// Returns 0, or E_FAIL when the file does not open or names an unknown mesh (the file is then closed twice).
// Name: provisional, from its debug strings ("Found second animation associated with already loaded animation",
// "Could not reference associated mesh") and its caller's "Failed to load prop animation file".
// FUNCTION: GP4 0x004ea7f0
int __fastcall AnimationSet_LoadFile(AnimationSet_004ea7f0* self, void* /*edx*/, const char* path, uint8_t mark,
                                     uint8_t keepOrientation) {
    int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(path),
                                              GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        return kFail;
    }
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    const OutputDebugStringA_t outputDebugStringA = GP4_IAT(OutputDebugStringA_t, 0x5f0290);

    uint8_t isSecond;
    char* name = gp4::thiscall_<0x004fb8a0, char*>(DAT_00a539bc, path, &isSecond);
    int index = FindName(DAT_00a539bc->PrimaryNames, DAT_00a539bc->PrimaryCount, name);
    const int cancel = FindName(DAT_00a539bc->PrimaryNames, DAT_00a539bc->PrimaryCount,
                                GP4_ARRAY(const char, 0x0066491c));   // "pc06_cancel"
    int phase = 0;
    bool turnAboutX = false;
    if (index == -1) {
        const int secondary = FindName(DAT_00a539bc->SecondaryNames, DAT_00a539bc->SecondaryCount, name);
        index = secondary + kSecondaryNames;
        phase = secondary % 3;
    } else if (DAT_00a539bc->Flag183 != 0) {
        turnAboutX = index >= cancel;
    } else {
        turnAboutX = index < cancel;
    }
    GP4_IAT(HeapFree_t, 0x5f02a0)(getProcessHeap(), 0, name);
    if (index >= kSecondaryNames) {
        index = index - kSecondaryNames + self->SecondaryBase;
    }

    const bool atEnd = isSecond != 0;
    if (atEnd) {
        outputDebugStringA(GP4_ARRAY(const char, 0x006648d8));
        self->Slots[index].Second = self->LastFree;
        index = self->LastFree;
    } else {
        self->Slots[index].First = index;
    }
    self->Marks[index] = mark;

    Animation_004ea7f0* animation = &self->Animations[index];
    int32_t nameLength;
    ReadFromFile(&nameLength, 4, 1, file);
    animation->MeshName = (char*)heapAlloc(getProcessHeap(), 0, nameLength + 1);
    ReadFromFile(animation->MeshName, 1, nameLength, file);
    animation->MeshName[nameLength] = '\0';

    ReadFromFile(animation->Matrix, 4, 16, file);
    if (self->Mirror != 0 && keepOrientation == 0) {
        ScaleRow(animation->Matrix, 0);
        ScaleColumn(animation->Matrix, 0);
        ScaleColumn(animation->Matrix, 1);
        ScaleColumn(animation->Matrix, 2);
        ScaleRow(animation->Matrix, 2);
    }

    ReadFromFile(&animation->KeyCount, 4, 1, file);
    animation->Keys = (AnimKey_004ea7f0*)heapAlloc(getProcessHeap(), 0, animation->KeyCount * 0x1c);
    animation->KeyTimes = (int32_t*)heapAlloc(getProcessHeap(), 0, animation->KeyCount * 4);
    for (int i = 0; i < animation->KeyCount; i++) {
        AnimKey_004ea7f0* key = &animation->Keys[i];
        ReadFromFile(&animation->KeyTimes[i], 4, 1, file);
        ReadFromFile(key->Position, 4, 3, file);
        ReadFromFile(key->Rotation, 4, 4, file);
        if (self->Mirror != 0 && keepOrientation == 0) {
            MirrorKey(key);
        }
        if (index >= 0x93 && index <= 0x94) {
            key->Position[1] += DAT_005f04dc;
        }
    }

    if (phase == 1) {
        AnimKey_004ea7f0* last = &animation->Keys[animation->KeyCount - 1];
        AnimKey_004ea7f0* fixed = last - 1;
        const AnimKey_004ea7f0* before = last - 2;
        const int32_t* times = &animation->KeyTimes[animation->KeyCount - 3];
        *last = animation->Keys[0];
        const float ratio = gp4::x87::narrow_f32(gp4::x87::ext_i32(times[1] - times[0]) /
                                                 gp4::x87::ext_i32(times[2] - times[0]));
        for (int axis = 0; axis < 3; axis++) {
            fixed->Position[axis] =
                (last->Position[axis] - before->Position[axis]) * ratio + before->Position[axis];
        }
        // D3DXQuaternionSlerp
        gp4::stdcall_<0x0055df83, int>(fixed->Rotation, before->Rotation, last->Rotation, ratio);
    } else if (phase == 2) {
        const Animation_004ea7f0* previous = animation - 1;
        animation->Keys[0] = previous->Keys[previous->KeyCount - 1];
    }
    ReadFromFile(animation->Tail54, 4, 3, file);
    gp4::stdcall_<0x0046b280, int>(file);

    int mesh = 0;
    while (mesh < self->MeshCount && !StringsEqual(self->MeshNames[mesh], animation->MeshName)) {
        mesh++;
    }
    if (mesh >= self->MeshCount) {
        outputDebugStringA(GP4_ARRAY(const char, 0x006648a8));
        gp4::stdcall_<0x0046b280, int>(file);
        return kFail;
    }
    animation->Mesh = mesh;
    if (self->MeshAnimations[mesh] == -1) {
        self->MeshAnimations[mesh] = index;
    }
    if (atEnd) {
        self->LastFree--;
    }

    if (DAT_00a539bc->Flag183 != 0) {
        if (animation->Mesh < 2) {
            HalfTurnAboutY(animation->Matrix);
            if (turnAboutX) {
                HalfTurnAboutX(animation->Matrix);
            }
        }
        if (animation->Mesh == 9 || animation->Mesh == 10) {
            HalfTurnAboutY(animation->Matrix);
        }
    } else if (animation->Mesh < 2 && turnAboutX) {
        HalfTurnAboutX(animation->Matrix);
    }
    return 0;
}
// Files a..d are primary names around "pc06_cancel", e..i secondary ones: f and i get the interpolated key,
// g the key of the previous animation. Mesh names are "ma".."mk" ("ml" is unknown). A full stream table
// (0x00b48ea0 = 0) makes the open fail.
#define HEAD(keys) "*bytes, 0:i32{=2}, 4:u8{=0x6d}, 5:u8{=0x61,0x61,0x62,0x65,0x6a,0x6a,0x6b,0x6c}, 6*16/4:f32, " \
    "0x46:i32{=" keys "}"
#define KEY0 ", 0x4a:i32[1..5], 0x4e*7/4:f32"
#define KEY1 KEY0 ", 0x6a:i32[6..10], 0x6e*7/4:f32"
#define KEY2 KEY1 ", 0x8a:i32[11..15], 0x8e*7/4:f32"
#define KEY3 KEY2 ", 0xaa:i32[16..20], 0xae*7/4:f32"
#define FILE0(name) name "*!:buf[0x56]:{" HEAD("0") "}"
#define FILE1(name) name "*!:buf[0x76]:{" HEAD("1") KEY0 "}"
#define FILE2(name) name "*!:buf[0x96]:{" HEAD("2") KEY1 "}"
#define FILE3(name) name "*!:buf[0xb6]:{" HEAD("3") KEY2 "}"
#define FILE4(name) name "*!:buf[0xd6]:{" HEAD("4") KEY3 "}"
#define NAME(offset, text) offset ":ptr[0x10]:{0:u32{=" text "}}"
#define CANCEL "8:ptr[0x10]:{0:u32{=0x36306370}, 4:u32{=0x6e61635f}, 8:u32{=0x006c6563}}"
GP4_IMPL(0x004ea7f0, AnimationSet_LoadFile,
    "thiscall(ptr[0x8980]:{*bytes, 4:i32{=11,11,11,11,11,0}, 0xc:i32{=5,0x91,0x92}, 0x14:i32{=4,0x93,0x95}, "
    "0x18:ptr[0x4c0]:bytes, 0x2c:u8{=0,1}, "
    "0x3c:ptr[0x3900]:{*bytes, 0xc8*7/0x60:i32[1..3], 0xd0*7/0x60:ptr[0x60]:f32, "
    "0x3608*7/0x60:i32[1..3], 0x3610*7/0x60:ptr[0x60]:f32}, "
    "0x40:ptr[0x98]:bytes, "
    "0x8974:ptr[0x2c]:{" NAME("0", "0x616d") ", " NAME("4", "0x626d") ", " NAME("8", "0x78") ", "
    NAME("0xc", "0x646d") ", " NAME("0x10", "0x656d") ", " NAME("0x14", "0x666d") ", " NAME("0x18", "0x676d") ", "
    NAME("0x1c", "0x686d") ", " NAME("0x20", "0x696d") ", " NAME("0x24", "0x6a6d") ", " NAME("0x28", "0x6b6d") "}, "
    "0x8978:ptr[0x2c]:i32{=-1,3}}, "
    "ptr[0x10]:{0:u8{=0x61,0x62,0x63,0x64,0x65,0x66,0x66,0x67,0x67,0x68,0x69}, "
    "1:u32{=0x0000782e,0x2e32705f}, 5:u8{=0x78}}, i32, u32{=0,0,0x100,1}) -> i32; "
    "gfields={0x00a539bc:ptr[0x650]:{0x16c:i32{=5}, 0x170:i32{=5}, 0x183:u8{=0,1}, "
    "0x640:ptr[0x14]:{" NAME("0", "0x61") ", " NAME("4", "0x62") ", " CANCEL ", " NAME("0xc", "0x63") ", "
    NAME("0x10", "0x64") "}, "
    "0x644:ptr[0x14]:{" NAME("0", "0x65") ", " NAME("4", "0x66") ", " NAME("8", "0x67") ", " NAME("0xc", "0x68") ", "
    NAME("0x10", "0x69") "}}, "
    "0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}, "
    "0x00b48ea0:u32{=0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0}}; "
    "files={" FILE1("a") ", " FILE2("b") ", " FILE0("c") ", " FILE3("d") ", " FILE2("e") ", " FILE4("f") ", "
    FILE2("g") ", " FILE1("h") ", " FILE3("i") "}; cases=300")
