#include "ntoskrnl.hpp"
#include <ntddk.h>
#include <intrin.h>
#include "crt/crt.hpp"
#include "utils.hpp"

// WIP
void copy_apc_list(_KAPC_STATE* new_apc, _KAPC_STATE* old_apc) {
    
    //need to raise to dpc level probably to avoid being interrupted here

    crt::copy_mem(new_apc, old_apc, sizeof(_KAPC_STATE));
    if (IsListEmpty(&old_apc->ApcListHead[UserMode])) {
        InitializeListHead(&new_apc->ApcListHead[UserMode]);
    }
    else {
       new_apc->ApcListHead[UserMode].Blink = old_apc->ApcListHead[UserMode].Blink;
       new_apc->ApcListHead[UserMode].Flink = old_apc->ApcListHead[UserMode].Flink;
    }

    if (IsListEmpty(&old_apc->ApcListHead[KernelMode])) {
        InitializeListHead(&new_apc->ApcListHead[KernelMode]);
    }
    else {
        new_apc->ApcListHead[KernelMode].Blink = old_apc->ApcListHead[KernelMode].Blink;
        new_apc->ApcListHead[KernelMode].Flink = old_apc->ApcListHead[KernelMode].Flink;
    }
}

void change_apc_state(_KAPC_STATE* new_apc, _KAPC_STATE* old_apc) {
    crt::copy_mem(new_apc, old_apc, sizeof(_KAPC_STATE));
    copy_apc_list(new_apc, old_apc);
}

void stack_attach(_ETHREAD* thread, _EPROCESS* eproc, _KAPC_STATE* apc_state)
{
    _KAPC_STATE state = thread->Tcb.ApcState;
    if (thread->Tcb.WaitBlock != 0) return;

    change_apc_state(apc_state, &state);
    state.UserApcPending = 0;
    state.UserApcPendingAll = 0;
    state.KernelApcPending = 0;
    state.InProgressFlags = 0;
    
    __writecr3(eproc->Pcb.DirectoryTableBase);
}

void stack_detach(_ETHREAD* thread, _KAPC_STATE* apc_state)
{
    __writecr3(get_dtb((_EPROCESS*)apc_state->Process));
}
