"""Which of ecx / edx (and eax, when asked) an original function provably leaves unchanged.

A reconstruction written as an ordinary C function (cdecl, thiscall, fastcall, stdcall) may clobber
ecx and edx, but GP4 has callers that rely on an original keeping them: 0x0044d8b8 calls 0x44d290
twice with `mov ecx, esi` only before the first call, and in game the second call got a garbage
`this` from the reconstruction. The emulator gate compares only ebx/esi/edi/ebp for these
conventions, so the hook restores ecx / edx after a reconstruction whose original never writes them.

"Provably": every instruction reachable from the start inside the function's extent, following
branches, writes neither register (explicitly or implicitly: rep, loop, cdq, mul, div, ...), and the
code makes no indirect call, no indirect jump and no jump out of the extent (a callee could write
them). A direct call is allowed only when ``callee(target)`` is given and says the callee keeps the
register too (gp4re/liveness.py passes its own recursive proof); without it any call fails the proof.
The hook's restore set is decided in gp4re/liveness.py (`compared`): the live registers this proves.
"""
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone import x86 as X

_md = Cs(CS_ARCH_X86, CS_MODE_32)
_md.detail = True
_REGS = {"ecx": {X.X86_REG_ECX, X.X86_REG_CX, X.X86_REG_CL, X.X86_REG_CH},
         "edx": {X.X86_REG_EDX, X.X86_REG_DX, X.X86_REG_DL, X.X86_REG_DH},
         "eax": {X.X86_REG_EAX, X.X86_REG_AX, X.X86_REG_AL, X.X86_REG_AH}}


def preserved(read, addr: int, end: int, max_insn: int = 4000, callee=None,
              regs: tuple = ("ecx", "edx")) -> set[str]:
    """read(va, n) -> bytes. Returns the subset of `regs` (of ecx, edx, eax) no reachable instruction
    writes. callee(target) -> set: what a directly called function keeps (None: calls end the proof)."""
    keep = set(regs)
    todo, seen, n = [addr], set(), 0
    while todo:
        pc = todo.pop()
        while pc not in seen:
            if not (addr <= pc < end) or n > max_insn:
                return set()
            seen.add(pc)
            n += 1
            insn = next(_md.disasm(read(pc, 16), pc), None)
            if insn is None:
                return set()
            _, written = insn.regs_access()
            for name in list(keep):
                if _REGS[name] & set(written):
                    keep.discard(name)
            if not keep:
                return set()
            m = insn.mnemonic
            if m == "call" and callee is not None and insn.operands and insn.operands[0].type == X.X86_OP_IMM:
                keep &= set(callee(insn.operands[0].imm))
                if not keep:
                    return set()
                pc = insn.address + insn.size
                continue
            if m == "call" or m.startswith("int") or m in ("sysenter", "syscall"):
                return set()
            if m in ("ret", "retf", "iret", "iretd", "hlt", "ud2"):
                break
            if m == "jmp" or (m.startswith("j") or m.startswith("loop")):
                op = insn.operands[0] if insn.operands else None
                if op is None or op.type != X.X86_OP_IMM:
                    return set()                        # indirect jump: targets unknown
                todo.append(op.imm)
                if m == "jmp":
                    break
            pc = insn.address + insn.size
    return keep
