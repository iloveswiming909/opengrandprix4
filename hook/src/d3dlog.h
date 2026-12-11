// D3D8 call-stream log (review N1, pilot): every IDirect3DDevice8 call with its arguments.
#pragma once

namespace d3dlog {
// Reads [d3dlog] from `ini`; when enabled=1, redirects GP4's Direct3DCreate8 import so the device it
// creates gets logging thunks in all 97 vtable slots. Logging starts at the first F9 mark
// (`mark` counts them) and stops after `frames` Present calls. Output: <dir>\d3dcalls.log.
// Returns true when installed.
bool install(const char* dir, const char* ini, volatile long* mark, void (*log)(const char* fmt, ...));
void shutdown();
}  // namespace d3dlog
