# Model: DirectSound enumeration and `IKsPropertySet` (L8, session 26)

Draft for the desktop to test and adopt. Nothing here is wired into `gp4re/`; the tables below are written in the
dialect of `gp4re/com_dx.py` (`M(name, nargs, ins=..., eff=..., fails=...)`) and `gp4re/stubs.py` (`STUBS`), but
they live here, outside the fence.

## What is missing today

| import / interface | GP4 users | today in the oracle |
|---|---|---|
| `dsound.dll!#2` **DirectSoundEnumerateA** (slot 0x005f0028, thunk 0x005a49a8, excluded) | 0x005ac930 (deferred), 0x004d5140 (todo) | not in `STUBS`: the run ends "external" at the call |
| **`IKsPropertySet`** (IID 31efac30-515c-11d0-a9aa-00aa0061be93 at 0x005f62b0) | 0x005ae370 (accepted-runtime), 0x005ae270 (deferred), 13 accepted EAX setters | not in `com_dx.IIDS`: `QueryInterface` for it raises `Unsupported` ("an IID outside this table still ends the run as external") |

The registry calls in 0x004d5140 are already stubbed (`stubs.py`, `RegOpenKeyExA` and friends; the module docstring
does not list them yet).

## The code that needs them

**0x005ac930** = slot 31 (+0x7c) of vtable 0x005f9c80, `CAAudioDriverDX8EAX`'s initialiser (deferred: "calls
DirectSoundEnumerateA (ends a case external), SEH, deferred callee 0x5ae270: needs a COM model for the enumeration
and IKsPropertySet", `docs/SESSION-2026-12-10-desktop.md`). In order:

1. `DirectSoundEnumerateA(0x005ac920, NULL)`, result ignored. The callback 0x005ac920 (accepted) is `mov eax, 1;
   ret 0x10`: it touches nothing.
2. `+0x288 = 0`; `DirectSoundCreate8(NULL, &this->+0x1a4, NULL)`; < 0 returns 0xbb8.
3. `IDirectSound8::SetCooperativeLevel(+0x198, 3)` (slot +0x18); < 0 returns 0xbb9.
4. `CreateSoundBuffer` (slot +0xc) of the primary buffer (DSBUFFERDESC {0x24, flags 0x11}) into +0x1cc; < 0 returns
   0xbba. `QueryInterface(IID_IDirectSound3DListener)` (0x005f62d0) into +0x1d0; < 0 returns 0xbbb. The listener's
   `GetAllParameters` (+0xc) into +0x1d4 (dwSize 0x40). `SetFormat` (+0x38) with 22,050 Hz, 2 channels, 16 bits
   (0x5622, 0x15888, 4, 0x10); < 0 returns 0xbbd.
5. **0x005ae370** (accepted-runtime, see below); if it returns 0, `+0x274 = GetEAXAvailablity()` (0x005ae270),
   else `+0x274 = 0`. Then `+0x288 = +0x274` and three virtual calls (+0x154, +0x158 with 1.0f, +0xe4 with 4, 4);
   `+0x3b = 1`, returns 0.

**0x005ae370** (accepted-runtime): `CreateSoundBuffer` of a tiny 3D buffer (DSBUFFERDESC {0x24, flags 0x200b6 =
STATIC | LOCHARDWARE | CTRL3D | CTRLFREQUENCY | CTRLVOLUME | MUTE3DATMAXDISTANCE, 10 bytes, 1 channel, 11,025 Hz, 8
bits, algorithm DS3DALG_DEFAULT c241333f-...}) into +0x27c (< 0: 0xbbc); `QueryInterface(IID_IDirectSound3DBuffer)`
(0x005f62c0) into +0x280 (< 0: release, 0xbbb); the sound buffer's `GetCaps` (+0xc on +0x27c, DSBCAPS dwSize 0x14,
result ignored); **`QueryInterface
(IID_IKsPropertySet)`** (0x005f62b0) on the 3D buffer into **+0x284** (< 0: release both, `+0x288 = 0`, 0xc80);
**`IKsPropertySet::QuerySupport(DSPROPSETID_EAX20_ListenerProperties, 1, &support)`** (+0x14; set 0306a6a8-b224-
11d2-99e5-0000e8d8c722 at 0x005fbb20). If it succeeds with `(support & 3) == 3` (GET and SET): `+0x289 = 1`,
returns 0; otherwise releases all three, `+0x288 = 0`, returns 1.

**0x005ae270** `CAAudioDriverDX8EAX::GetEAXAvailablity` (deferred): with +0x284 NULL it prints "...pEAXListener not
created!" (`OutputDebugStringA`, modelled) and returns 0; else the same `QuerySupport` call, returning
`(support & 3) == 3` (0 on a failed call).

**The 13 accepted EAX setters** (0x005adcc0, 0x005add50, 0x005adde0, 0x005ade50, 0x005adec0, 0x005adf20,
0x005adf90, 0x005ae000, 0x005ae060, 0x005ae0c0, 0x005ae120, 0x005ae180, 0x005ae1e0) each call
`IKsPropertySet::Set(set, id, NULL, 0, &value, 4)` (slot +0x10), on the EAX 2.0 listener set (0x005fbb20; 11 of them)
or buffer set (0x005fbb30, 0306a6a7-...; 0x005adcc0, 0x005add50). Their specs stand the interface in with a fake
vtable whose slot +0x10 is **0x005a82e0** (`mov eax, 1; ret 0x1c`). That keeps the stack right, but:
- the set GUID, the property id and the value sent are **never compared** (the stand-in reads nothing);
- the result is always 1, so the `S_OK` (0) path of `return result != 0` (0x005ae180's comment) was never run.

With an `IKsPropertySet` model these specs can use the model's object at +0x284 (`com=IKsPropertySet`) and become
full comparisons. That is a strengthening of 13 accepts, besides the three functions it unblocks.

**0x004d5140** (todo): `DirectSoundEnumerateA(0x004d4fd0, this)` with an accepted callback that records the
first device with a non-NULL GUID: `(GUID*, description, module, record)`, when `record->+4` is clear, stores
module at +0x13c, description at +0x140, GUID at +0x144 and sets +4. 0x004d5140 itself does not read them back
(it clears them before the call; later readers are elsewhere).

## The model

### 1. `DirectSoundEnumerateA` (stub `dsound.dll!#2`, 2 arguments: callback, context)

Logs `(callback, context)` (context normalised to "stack" like other stubs) and returns DS_OK (0), or
DSERR_NODRIVER (0x88780078) in about one case in eight, the same rate as `DirectSoundCreate8`.

Two levels; level (a) is enough for 0x005ac930:

- **(a) no callback**: the stub does not call the callback, which the API allows (a machine with no devices
  enumerates none). Sound for both users: the only memory effects of enumeration are the callbacks' own, and both
  callbacks are GP4 code the original and the reconstruction pass by address (the log compares the address and
  the context). 0x005ac930's callback writes nothing at all.
- **(b) with callbacks** (for 0x004d5140's record writes to be exercised): the stub calls the callback for each
  seeded device and resumes on its return, through a continuation trap the same way an import trap returns:
  push `(guid, description, module, context)` and a return address in the trap page, jump to the callback; at the
  trap, stop when eax is 0 or the list is done, else push the next device; finally return to the caller with DS_OK
  and the stdcall frame popped. Devices per case: 0 to 3. The first is always the primary driver (GUID NULL,
  "Primary Sound Driver", ""), as DirectSound reports it; the rest have a GUID and strings in stub-owned memory that
  stays mapped for the whole run (the API keeps them valid only during the callback; GP4's 0x004d4fd0 stores the
  pointers, so the model keeps them alive rather than faulting later readers). Log each callback's return value.

`com_dx.py`'s docstring says callbacks end a run as external. (b) is the first callback model, so it is the
desktop's call whether to build it now. (a) unblocks 0x005ac930 alone.

### 2. `IKsPropertySet` in `com_dx.py`

```python
# IIDS: one entry
_guid(0x31EFAC30, 0x515C, 0x11D0, 0xA9, 0xAA, 0x00, 0xAA, 0x00, 0x61, 0xBE, 0x93): "IKsPropertySet",

# QI_FROM: a sound buffer and its 3D interface hand it out (DirectSound gives property sets on buffers)
"IDirectSoundBuffer":   (..., "IKsPropertySet"),
"IDirectSoundBuffer8":  (..., "IKsPropertySet"),
"IDirectSound3DBuffer": (..., "IKsPropertySet"),
"IKsPropertySet":       ("IKsPropertySet",),

# a seeded refusal: on hardware without property-set support the QI fails. query_interface() today answers by
# table only; this needs one rate per IID, e.g. QI_REFUSE = {"IKsPropertySet": 4} -> E_NOINTERFACE (and *ppv =
# NULL) in about 1 case of 4, drawn from the model's rng like a method failure.

E_NOTIMPL = 0x80004001
KS_FAILS = (E_NOTIMPL, E_INVALIDARG)
KSPROPERTYSET = IUNKNOWN + [
    # Get(set, id, pInstance, cbInstance, pData, cbData, pcbReturned): data seeded, cbReturned = cbData
    M("Get", 7, ins=((0, 16), (2, lambda a: a[3])), eff=ks_get, fails=KS_FAILS),
    # Set(set, id, pInstance, cbInstance, pData, cbData): set GUID, instance and data bytes all hashed into the log
    M("Set", 6, ins=((0, 16), (2, lambda a: a[3]), (4, lambda a: a[5])), fails=KS_FAILS),
    # QuerySupport(set, id, pTypeSupport): KSPROPERTY_SUPPORT_GET 1 | SET 2
    M("QuerySupport", 3, ins=((0, 16),), eff=ks_query_support, fails=KS_FAILS),
]

def ks_query_support(model, this, a, ok):
    if ok and a[2]:
        model.put(a[2], struct.pack("<I", model.rng.choice((3, 3, 3, 0, 1, 2, 7))))   # 3 = EAX present; 7: extra bit

def ks_get(model, this, a, ok):
    if not ok or not a[4]:
        return None
    if not 0 < a[5] <= 0x1000:
        return E_INVALIDARG
    model.put(a[4], model.rng.randbytes(a[5]))
    if a[6]:
        model.put(a[6], struct.pack("<I", a[5]))

# EXTRA["IKsPropertySet"] = KSPROPERTYSET; the length assert gains 6.
```

Notes on the choices:
- `Set` takes no effect: it changes nothing GP4 can read back except through `Get`, and the log carries the data.
  With `ins` hashing the data (`&value`, 4 bytes), a reconstruction that sends a different value, id or set fails.
- `QuerySupport` draws `support` from {3 three times, 0, 1, 2, 7}, so both `(support & 3) == 3` outcomes occur, and
  7 checks the mask. The game zeroes `support` before each call (0x005ae277, 0x005ae4ba), so a failed call leaves
  it 0 in both runs.
- `pInstance` is NULL with `cbInstance` 0 in every GP4 call; `ins` hashing must accept a NULL pointer with size 0.
  If `_hash_in` rejects that, drop the instance entry.

### 3. Specs that change once the model exists

- 0x005ae370: drop its runtime skip; its own spec gets `+0x1a4` as an `IDirectSound8` from the model (it is called
  with an initialised driver).
- 0x005ae270 (deferred): `+0x284` nullable, filled with `com=IKsPropertySet`; every path then runs.
- 0x005ac930 (deferred): needs only stubs and COM objects (no layout beyond the driver object of 0x290 bytes and its
  vtable for the three virtual calls at the end, which `Class_005f9c80` / `CAAudioDriverDX8EAX.h` covers).
- The 13 EAX setters: `0x284:nptr[...]:{0:ptr[0x40]:{0x10:u32{=0x005a82e0}}}` becomes the model's object; their
  regress then compares the GUID, id and value of every `Set`, and runs the `S_OK` path.

## Counts

- Unblocked: 0x005ac930, 0x005ae270 (deferred), 0x005ae370 (accepted-runtime -> full), 0x004d5140 (todo; level (a)
  lets it run, level (b) also exercises its record). 0x005ac930 is a slot, so call edges show no game callers above
  it (session 25's figure of 7 for DirectSound came from the ordinal's thunk references and is superseded here).
- Strengthened: the 13 accepted setters above.

## Open points for the desktop

- Whether to build the callback continuation (level b) now or later: it is new machinery in the oracle.
- `IDirectSound8::SetCooperativeLevel` takes `+0x198` as the window handle (an int from the driver object); the
  existing model accepts any value.
- The DSBUFFERDESC with flags 0x200b6 asks for LOCHARDWARE: if the model ever ties `CreateSoundBuffer`'s outcome to
  flags, that is the place to fail it (no hardware 3D) and reach 0xbbc.
