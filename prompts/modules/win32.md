# Module: Win32 imports in the emulator

Added when the function calls Win32 (or Bink) imports.

- Call through `GP4_IAT(fn_type, <slot from the packet>)(args)`; no `<windows.h>`.
- Modelled (gp4re/stubs.py): GetProcessHeap, HeapAlloc/HeapFree/HeapReAlloc/HeapSize,
  OutputDebugStringA, GetTickCount, timeGetTime, QueryPerformanceCounter/Frequency, Sleep,
  GlobalAlloc (fixed)/GlobalFree/GlobalHandle/GlobalMemoryStatus, GetLocalTime/GetSystemTime, a
  seeded fake file system (CreateFileA, ReadFile, WriteFile, SetFilePointer, GetFileSize,
  CloseHandle, FindFirstFileA/FindNextFileA/FindClose, DeleteFileA, GetFileAttributesA,
  CreateDirectoryA, Set/GetCurrentDirectoryA), MapVirtualKeyA, MessageBoxA/MessageBoxExA,
  PostMessageA, SelectObject/SetTextColor/SetBkColor/GetTextExtentPoint32A, GetKeyNameTextA,
  LoadCursorA/SetCursor/ShowCursor, GetLogicalDrives/GetDriveTypeA, MoveFileA (seeded success
  6 in 7; file names are not tracked, like DeleteFileA), GetAsyncKeyState (seeded key state on its
  own random stream: up 3 in 4, else 0x8000 with or without bit 0). ReadFile on a valid handle
  fails 1 call in 8 (returns 0, bytes read 0, buffer and file position untouched): that error path
  is reachable and must be covered, it is not dead code. For these there is no skip:
  the original's and your call sequence and arguments must match exactly (strings and written
  file data by content). File handles 0x3000..0x3ffc the run did not open are files a caller
  opened earlier (seeded size/contents): give handle globals such values.
- The oracle runs the CRT's `_cfltcvt_init` (0x5da8f7) before every case: sprintf %f/%g/%e work.
  Callers of the sprintf at 0x005db088 as `(buf, fmt, arg)` take the buffer as a stack argument:
  `ptr[0x100]:bytes`, not `i32`.
- Loaders: the first matching `files=` rule wins (narrow globs first; `?` and `*` only). Gfields 0x00a05c28 and 0x00a05c30 both 0
  keep File_OpenFromWadOrDisk on disk files through any number of closes. A memory FILE for fscanf: `ptr[0x60]:{0:ptr[0x200]:{text
  as dwords}, 4:count, 8:ptr, 0xc:9, 0x10:1, 0x18:0x1000}`. An object that points to itself: `u32{=<address>}` plus gfields there.
  A GP4MESHBIN image: the spec of 0x004569d0.
- Window, message, timer, joystick, palette and process calls are modelled in `gp4re/winstubs.py` (its table
  WINDOW_STUBS is the list): the calls are compared, but no window procedure runs and no timer fires.
  PeekMessageA/GetMessageA see an empty queue unless the spec says `env=messages` (zero to three messages, then a
  Sleep brings WM_ACTIVATE). Other opt-in pins, joined with `+`: `mouse` (GetDeviceData reports mouse events),
  `noqpc` (half the machines have no performance counter), `throw` (RaiseException ends the run, compared up to
  there). A loop that still never ends: `stop=<n>` with its callees modelled. Modelled since p11: GetFullPathNameA,
  GetPrivateProfileStringA, gdi32 fonts, DIB sections and icon bitmaps (GetIconInfo, GetObjectA, GetDIBits), read-only file
  mappings (CreateFileMappingA, MapViewOfFile: D3DX ...FromFile loaders run on `files=`), lstrcpyA/lstrcatA, GetWindowRect,
  MoveWindow, SetRect, GetClassLongA. A `pending in-game check` verdict means emulation was skipped or inconclusive: not a pass.
- Not modelled (Bink, others): a case reaching one ends
  "external". Add `; emu=skip:win32 <Api>` (several joined with `+`; Bink and other
  decorated imports by their decorated name, e.g. `_BinkGoto@12`). Each must be an import the
  original's call graph reaches. A skip still compares up to 64 cases: a mismatch or hidden input
  on a case that never reaches the API FAILS; only cases that stop AT the API are left to the
  in-game check (accepted-runtime). If the original faults or times out on any probe case, the
  try fails: fix the input domain. Never pin inputs just to route every case into the API.
  Skips that are models now: `emu=skip:win32 EnterCriticalSection` and `GetAsyncKeyState`. Delete
  the suffix (0x005b5a60, 0x0046b280, 0x0046b310, 0x00493aa0 moved to accepted that way on 20 Dec).
  Not modelled yet: FileTimeToLocalFileTime (CRT `_findfirst`, 0x0046b360).
- CRT stream wrappers (fread 0x005dc5a9, fseek 0x005dcb47, fclose paths) over the FILE* table
  0x00b476f8: `globals=layout=crt_stream_table_00b476f8` (combine: `fuzz:i32+layout=...`); a FILE*
  argument or field: `layout=crt_filex`. EnterCriticalSection/LeaveCriticalSection are stubbed:
  never `emu=skip` them (ckpt 8: 10 functions moved from accepted-runtime to accepted that way).
- fwrite/fread wrappers whose stream is a real CRT stream: pin it to an `_iob` slot,
  `u32{=0x9edc80}` plus `; globals=layout=crtw_009edc80` (buffered path, transfers of at most
  0x20 bytes; lane C batch 8, eight functions). A stream outside the `_iob` table
  [0x9edc80, 0x9edee0) locks a critical section inline at stream+0x20, so a fake FILE needs valid
  lock storage there (dv115). fscanf is the excluded CRT 0x005dd16e:
  `gp4::cdecl_<0x005dd16e, int>((int)stream, (int)fmt, (int)out)` (dv108).
- CRT helpers (strncpy, strstr, sprintf, qsort) are called by their original address with
  `gp4::cdecl_`; a qsort comparator is passed as `(Fn_t)0x<accepted addr>` (dv094).
- Front-end (R3) callers of the message box 0x53c8c8 reach full T1 without a skip: gfields
  `0x00a562e9:u8{=0}` plus a text table (`layout=script_all_00835846`, or
  `0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920`) and
  `0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}` (accepted 0x5356ef, 0x533730).
- The oracle initialises the CRT onexit table itself: do not put 0xb47e70/0xb47e74 in gfields.
