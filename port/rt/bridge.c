/* port/rt/bridge.c - the lifted <-> native boundary (docs/LIFT_DESIGN.md section 8).
 *
 * Freestanding (/Zl): no CRT, no float, no x87, no volatile (I3). All guest register moves
 * happen in the naked functions below; the only C calls they make are the two leaf helpers
 * gp4l_current_cpu and gp4l_materialize_eflags, and only after every live guest register has
 * been captured.
 */
#include "bridge.h"
#include "flags_lazy.h"

static Cpu* g_current_cpu;

Cpu* __cdecl gp4l_current_cpu(void)
{
    return g_current_cpu;
}

void __cdecl gp4l_set_current_cpu(Cpu* c)
{
    g_current_cpu = c;
}

void __cdecl gp4l_init_cpu(Cpu* c, void* side_stack_base, uint32_t side_stack_size)
{
    /* Field stores, not a fill loop: /O2 may lower a 72-byte zeroing loop to memset, which
     * this file must not reference. */
    c->eax = 0; c->ecx = 0; c->edx = 0; c->ebx = 0;
    c->esp = 0; c->ebp = 0; c->esi = 0; c->edi = 0;
    c->eflags = 0x202u;
    c->cc_op = 0u;                              /* CC_NONE: eflags holds the bits */
    c->cc_a = 0; c->cc_b = 0; c->df = 0;
    c->ret_to = 0; c->ret_slot = 0; c->fs_base = 0;
    c->land = (struct gp4l_land*)0;
    c->host_sp = ((uint32_t)(uintptr_t)side_stack_base + side_stack_size) & ~15u;
}

uint32_t GP4L_FASTCALL gp4l_materialize_eflags(Cpu* c)
{
    return gp4l_eflags(c);
}

/* Native -> lifted entry. Entered via an E_ stub: [esp] = C_fn, [esp+4] = native ret addr,
 * [esp+8] = arg0; guest_esp = esp + 4. Captures all seven GPRs, the guest esp and EFLAGS into
 * *c without clobbering any of them (everything lands through the pushes), switches to the
 * side stack, saves the outer host_sp/ret_to/ret_slot, calls C_fn(c, guest_esp), then writes
 * a small exit frame below the returned guest esp: ret_to, eflags, c->ebx, c->esi, so that
 * `pop esi; pop ebx; popfd; ret` restores ebx/esi/flags and jumps to ret_to with esp set to
 * exactly the value C_fn produced. The FPU is never touched. */
__declspec(naked) void gp4l_enter_native(void)
{
    __asm {
        /* park every guest register under esp; pushes change no GPR and no flag */
        push eax
        push ecx
        push edx
        push ebx
        push ebp
        push esi
        push edi
        pushfd
        /* [esp]=eflags,+4=edi,+8=esi,+12=ebp,+16=ebx,+20=edx,+24=ecx,+28=eax,
           +32=C_fn,+36=native ret,+40=arg0 */
        call gp4l_current_cpu        /* eax = c (leaf; guest regs live in the block above) */
        mov ecx, eax                 /* ecx = c */
        mov eax, [esp + 28]
        mov [ecx + GP4L_CPU_EAX], eax
        mov eax, [esp + 24]
        mov [ecx + GP4L_CPU_ECX], eax
        mov eax, [esp + 20]
        mov [ecx + GP4L_CPU_EDX], eax
        mov eax, [esp + 16]
        mov [ecx + GP4L_CPU_EBX], eax
        mov eax, [esp + 12]
        mov [ecx + GP4L_CPU_EBP], eax
        mov eax, [esp + 8]
        mov [ecx + GP4L_CPU_ESI], eax
        mov eax, [esp + 4]
        mov [ecx + GP4L_CPU_EDI], eax
        lea eax, [esp + 36]          /* guest_esp = esp0 + 4 */
        mov [ecx + GP4L_CPU_ESP], eax
        mov edx, [esp]               /* pushed EFLAGS image */
        mov [ecx + GP4L_CPU_EFLAGS], edx
        shr edx, 10
        and edx, 1
        mov [ecx + GP4L_CPU_DF], edx
        mov dword ptr [ecx + GP4L_CPU_CC_OP], 0    /* CC_NONE */
        mov eax, [esp + 32]          /* C_fn */
        add esp, 32                  /* drop the parked block; esp = esp0 ([esp]=C_fn) */
        lea edx, [esp + 4]           /* edx = guest_esp (fastcall arg 2) */
        mov ebx, [ecx + GP4L_CPU_HOST_SP]
        mov esp, ebx                 /* switch to the side stack */
        push ebx                     /* outer host_sp */
        push dword ptr [ecx + GP4L_CPU_RET_TO]
        push dword ptr [ecx + GP4L_CPU_RET_SLOT]
        push ecx                     /* our own copy of c across the C_fn call */
        mov [ecx + GP4L_CPU_HOST_SP], esp
        call eax                     /* C_fn(c, guest_esp) -> eax = new_guest_esp */
        mov ebx, eax                 /* ebx = new_guest_esp */
        pop ebp                      /* ebp = c (survives the leaf calls below) */
        mov ecx, ebp
        call gp4l_materialize_eflags /* eax = guest EFLAGS (pushfd image) */
        mov edi, eax
        mov esi, [ebp + GP4L_CPU_RET_TO]
        pop eax                      /* outer ret_slot */
        mov [ebp + GP4L_CPU_RET_SLOT], eax
        pop eax                      /* outer ret_to */
        mov [ebp + GP4L_CPU_RET_TO], eax
        pop eax                      /* outer host_sp */
        mov [ebp + GP4L_CPU_HOST_SP], eax
        /* exit frame below new_guest_esp: [ebx-16]=esi, [ebx-12]=ebx, [ebx-8]=eflags,
           [ebx-4]=ret_to */
        mov [ebx - 4], esi
        mov [ebx - 8], edi
        mov eax, [ebp + GP4L_CPU_EBX]
        mov [ebx - 12], eax
        mov eax, [ebp + GP4L_CPU_ESI]
        mov [ebx - 16], eax
        mov eax, [ebp + GP4L_CPU_EAX]
        mov ecx, [ebp + GP4L_CPU_ECX]
        mov edx, [ebp + GP4L_CPU_EDX]
        mov edi, [ebp + GP4L_CPU_EDI]
        mov ebp, [ebp + GP4L_CPU_EBP]
        lea esp, [ebx - 16]
        pop esi
        pop ebx
        popfd
        ret                          /* eip = ret_to, esp = new_guest_esp */
    }
}

/* Lifted -> native call, flags clobbered (the common case). ecx = c, edx = guest_esp,
 * [esp+4] = target; runs on the side stack. Saves the callee-saved host registers, c,
 * guest_esp, *guest_esp (the guest return slot) and the outer c->host_sp on the side stack,
 * points c->host_sp at the frame (so a nested E_ callback runs below it), then executes the
 * native callee on the real guest stack and stores eax/ecx/edx/ebx/ebp/esi/edi back. */
__declspec(naked) uint32_t GP4L_FASTCALL gp4l_ncall_at(Cpu* c, uint32_t guest_esp, uint32_t target)
{
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [edx]               /* saved_ret_slot = *guest_esp */
        push eax
        push edx                     /* guest_esp */
        push ecx                     /* c */
        mov eax, [ecx + GP4L_CPU_HOST_SP]
        push eax                     /* outer host_sp */
        mov [ecx + GP4L_CPU_HOST_SP], esp
        /* [esp]=outer_hsp,+4=c,+8=gesp,+12=ret_slot,+16=edi,+20=esi,+24=ebx,+28=ebp,
           +32=ret,+36=target */
        mov eax, [esp + 36]
        mov [edx - 4], eax           /* target just below the guest return slot */
        mov ecx, [esp + 4]
        mov eax, [ecx + GP4L_CPU_EAX]
        mov ebx, [ecx + GP4L_CPU_EBX]
        mov ebp, [ecx + GP4L_CPU_EBP]
        mov esi, [ecx + GP4L_CPU_ESI]
        mov edi, [ecx + GP4L_CPU_EDI]
        mov edx, [ecx + GP4L_CPU_EDX]
        mov ecx, [ecx + GP4L_CPU_ECX]
        mov esp, [esp + 8]           /* guest_esp, from the side-stack slot */
        lea esp, [esp + 4]           /* esp = guest_esp + 4 (lea keeps flags) */
        call dword ptr [esp - 8]     /* [guest_esp-4]=target; host ret -> [guest_esp] */
        /* native callee returns here; esp = post_call_esp */
        pushfd
        push eax
        push ecx
        push edx
        /* [esp]=edx,+4=ecx,+8=eax,+12=eflags; post_call_esp = esp + 16 */
        lea eax, [esp + 16]
        push eax                     /* keep post_call_esp across the leaf call */
        call gp4l_current_cpu        /* eax = c */
        pop ecx                      /* ecx = post_call_esp */
        mov edx, [esp + 8]
        mov [eax + GP4L_CPU_EAX], edx
        mov edx, [esp + 4]
        mov [eax + GP4L_CPU_ECX], edx
        mov edx, [esp]
        mov [eax + GP4L_CPU_EDX], edx
        mov [eax + GP4L_CPU_EBX], ebx
        mov [eax + GP4L_CPU_EBP], ebp
        mov [eax + GP4L_CPU_ESI], esi
        mov [eax + GP4L_CPU_EDI], edi
        mov esp, [eax + GP4L_CPU_HOST_SP]
        pop edx                      /* outer host_sp */
        mov [eax + GP4L_CPU_HOST_SP], edx
        pop edx                      /* saved c (in eax already) */
        pop edx                      /* guest_esp */
        pop ebx                      /* saved_ret_slot */
        mov [edx], ebx               /* *guest_esp = saved_ret_slot */
        pop edi
        pop esi
        pop ebx
        pop ebp
        mov eax, ecx                 /* return post_call_esp */
        ret 4
    }
}

/* Lifted -> native call with flag transfer both ways (`_f`, section 3 "flags after
 * imports"): the guest EFLAGS are materialised and popfd'ed before the callee runs (DF
 * included), and the callee's EFLAGS are captured into *c afterwards (cc_op = CC_NONE). */
__declspec(naked) uint32_t GP4L_FASTCALL gp4l_ncall_at_f(Cpu* c, uint32_t guest_esp, uint32_t target)
{
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [edx]
        push eax
        push edx
        push ecx
        mov eax, [ecx + GP4L_CPU_HOST_SP]
        push eax
        mov [ecx + GP4L_CPU_HOST_SP], esp
        /* same frame layout as gp4l_ncall_at */
        call gp4l_materialize_eflags /* ecx = c -> eax = guest EFLAGS */
        mov edx, [esp + 8]           /* guest_esp (edx was clobbered by the call) */
        mov [edx - 8], eax           /* stash flags two slots below the return slot */
        mov eax, [esp + 36]
        mov [edx - 4], eax           /* target */
        mov ecx, [esp + 4]
        mov eax, [ecx + GP4L_CPU_EAX]
        mov ebx, [ecx + GP4L_CPU_EBX]
        mov ebp, [ecx + GP4L_CPU_EBP]
        mov esi, [ecx + GP4L_CPU_ESI]
        mov edi, [ecx + GP4L_CPU_EDI]
        mov edx, [ecx + GP4L_CPU_EDX]
        mov ecx, [ecx + GP4L_CPU_ECX]
        mov esp, [esp + 8]
        lea esp, [esp + 4]
        push dword ptr [esp - 12]    /* [guest_esp-8] = stashed guest EFLAGS */
        popfd
        call dword ptr [esp - 8]
        /* native callee returns here; esp = post_call_esp */
        pushfd
        push eax
        push ecx
        push edx
        lea eax, [esp + 16]
        push eax
        call gp4l_current_cpu
        pop ecx                      /* post_call_esp */
        mov edx, [esp + 8]
        mov [eax + GP4L_CPU_EAX], edx
        mov edx, [esp + 4]
        mov [eax + GP4L_CPU_ECX], edx
        mov edx, [esp]
        mov [eax + GP4L_CPU_EDX], edx
        mov [eax + GP4L_CPU_EBX], ebx
        mov [eax + GP4L_CPU_EBP], ebp
        mov [eax + GP4L_CPU_ESI], esi
        mov [eax + GP4L_CPU_EDI], edi
        mov edx, [esp + 12]          /* captured callee EFLAGS */
        mov [eax + GP4L_CPU_EFLAGS], edx
        shr edx, 10
        and edx, 1
        mov [eax + GP4L_CPU_DF], edx
        mov dword ptr [eax + GP4L_CPU_CC_OP], 0
        mov esp, [eax + GP4L_CPU_HOST_SP]
        pop edx
        mov [eax + GP4L_CPU_HOST_SP], edx
        pop edx
        pop edx
        pop ebx
        mov [edx], ebx
        pop edi
        pop esi
        pop ebx
        pop ebp
        mov eax, ecx
        ret 4
    }
}
