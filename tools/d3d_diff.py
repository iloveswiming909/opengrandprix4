"""Compare two D3D8 call-stream logs (hook/src/d3dlog.cpp): original vs reconstruction (review N1 pilot).

Each run logs `frames` Present calls of the same fixed scene (a paused replay). Calls are attributed to
the GP4 function that made them: a return address inside GP4.exe -> the ledger function containing it;
one inside the hook DLL -> the reconstruction's symbol in build/hook/dinput8.map -> its address. Then,
for every frame both runs logged, the per-function call sequences (slot, args, data hash) must match.

    python tools/d3d_diff.py runA/d3dcalls.log runB/d3dcalls.log [--map build/hook/dinput8.map]
        [--funcs 0x4a1230,0x4a2000] [--frame 1]

Exit 0 when every compared function's stream is identical. A paused scene should give the same
stream every frame; frame 0 may start mid-frame, so the default compares from frame 1.
"""
from __future__ import annotations

import argparse
import bisect
import re
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SLOTS = ("QueryInterface AddRef Release TestCooperativeLevel GetAvailableTextureMem ResourceManagerDiscardBytes "
         "GetDirect3D GetDeviceCaps GetDisplayMode GetCreationParameters SetCursorProperties SetCursorPosition "
         "ShowCursor CreateAdditionalSwapChain Reset Present GetBackBuffer GetRasterStatus SetGammaRamp GetGammaRamp "
         "CreateTexture CreateVolumeTexture CreateCubeTexture CreateVertexBuffer CreateIndexBuffer CreateRenderTarget "
         "CreateDepthStencilSurface CreateImageSurface CopyRects UpdateTexture GetFrontBuffer SetRenderTarget "
         "GetRenderTarget GetDepthStencilSurface BeginScene EndScene Clear SetTransform GetTransform MultiplyTransform "
         "SetViewport GetViewport SetMaterial GetMaterial SetLight GetLight LightEnable GetLightEnable SetClipPlane "
         "GetClipPlane SetRenderState GetRenderState BeginStateBlock EndStateBlock ApplyStateBlock CaptureStateBlock "
         "DeleteStateBlock CreateStateBlock SetClipStatus GetClipStatus GetTexture SetTexture GetTextureStageState "
         "SetTextureStageState ValidateDevice GetInfo SetPaletteEntries GetPaletteEntries SetCurrentTexturePalette "
         "GetCurrentTexturePalette DrawPrimitive DrawIndexedPrimitive DrawPrimitiveUP DrawIndexedPrimitiveUP "
         "ProcessVertices CreateVertexShader SetVertexShader GetVertexShader DeleteVertexShader SetVertexShaderConstant "
         "GetVertexShaderConstant GetVertexShaderDeclaration GetVertexShaderFunction SetStreamSource GetStreamSource "
         "SetIndices GetIndices CreatePixelShader SetPixelShader GetPixelShader DeletePixelShader SetPixelShaderConstant "
         "GetPixelShaderConstant GetPixelShaderFunction DrawRectPatch DrawTriPatch DeletePatch").split()


class Attributor:
    def __init__(self, map_path: Path | None):
        con = sqlite3.connect(f"file:{(ROOT / 'state' / 'gp4re.sqlite').as_posix()}?mode=ro", uri=True)
        rows = sorted(con.execute("SELECT addr, end_addr FROM functions WHERE kind != 'data'"))
        self.starts = [r[0] for r in rows]
        self.ends = [r[1] for r in rows]
        self.byname = {n: a for a, n in con.execute("SELECT addr, name FROM names")}
        self.dll: list[tuple[int, int]] = []          # (va, gp4 addr) sorted
        if map_path and map_path.exists():
            base = 0
            for ln in map_path.read_text(errors="replace").splitlines():
                m = re.match(r"\s*Preferred load address is ([0-9a-fA-F]+)", ln)
                if m:
                    base = int(m.group(1), 16)
                m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s", ln)
                if not m:
                    continue
                sym, va = m.group(1), int(m.group(2), 16)
                core = re.sub(r"^[_?@]+", "", sym).split("@")[0]
                h = re.search(r"FUN_([0-9a-fA-F]{8})", core)
                gp4 = int(h.group(1), 16) if h else self.byname.get(core)
                if gp4:
                    self.dll.append((va, gp4))
            self.dll.sort()
            self.base = base

    def __call__(self, caller: int) -> str:
        k = bisect.bisect_right(self.starts, caller) - 1
        if k >= 0 and caller < self.ends[k]:
            return f"0x{self.starts[k]:08x}"
        j = bisect.bisect_right(self.dll, (caller, 1 << 33)) - 1
        if j >= 0:
            return f"0x{self.dll[j][1]:08x}*"         # * = through the reconstruction (DLL)
        return f"?{caller:08x}"


def read(path: Path, attr) -> dict[int, dict[str, list[str]]]:
    frames: dict[int, dict[str, list[str]]] = {}
    cur = None
    for ln in path.read_text(errors="replace").splitlines():
        if ln.startswith("F "):
            cur = frames.setdefault(int(ln[2:]), defaultdict(list))
        elif ln.startswith("C ") and cur is not None:
            parts = ln.split()
            idx, caller = int(parts[1]), int(parts[2], 16)
            fn = attr(caller).rstrip("*")
            name = SLOTS[idx] if idx < len(SLOTS) else str(idx)
            cur[fn].append(" ".join([name] + parts[3:]))
    return frames


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--map", default=str(ROOT / "build" / "hook" / "dinput8.map"))
    ap.add_argument("--funcs", help="only these functions (comma-separated hex)")
    ap.add_argument("--frame", type=int, default=1, help="first frame compared")
    a = ap.parse_args()
    attr = Attributor(Path(a.map))
    fa, fb = read(Path(a.a), attr), read(Path(a.b), attr)
    want = {f"0x{int(x, 16):08x}" for x in a.funcs.split(",")} if a.funcs else None
    frames = sorted(set(fa) & set(fb))
    frames = [f for f in frames if f >= a.frame]
    bad = 0
    summary = defaultdict(lambda: [0, 0])     # fn -> [frames equal, frames different]
    for f in frames:
        for fn in sorted(set(fa[f]) | set(fb[f])):
            if want and fn not in want:
                continue
            sa, sb = fa[f].get(fn, []), fb[f].get(fn, [])
            if sa == sb:
                summary[fn][0] += 1
                continue
            summary[fn][1] += 1
            if summary[fn][1] == 1:
                k = next((i for i, (x, y) in enumerate(zip(sa, sb)) if x != y), min(len(sa), len(sb)))
                print(f"frame {f} {fn}: {len(sa)} vs {len(sb)} calls; first difference at call {k}:")
                print(f"   A: {sa[k] if k < len(sa) else '(none)'}")
                print(f"   B: {sb[k] if k < len(sb) else '(none)'}")
            bad += 1
    print(f"{len(frames)} frames compared (from frame {a.frame}); {len(summary)} functions")
    for fn, (eq, ne) in sorted(summary.items(), key=lambda kv: (-kv[1][1], kv[0])):
        if ne or want:
            print(f"  {fn}: {eq} frames identical, {ne} different")
    print("IDENTICAL" if not bad else f"DIFFERENT in {bad} function-frames")
    sys.exit(0 if not bad else 1)


if __name__ == "__main__":
    main()
