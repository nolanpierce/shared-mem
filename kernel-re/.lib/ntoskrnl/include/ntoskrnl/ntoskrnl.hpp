#pragma once

#ifndef _NTOSKRNL_HPP
#define _NTOSKRNL_HPP
#include "system_types.hpp"


namespace ntos_asm {
	extern "C" {
		_EPROCESS*	get_current_eproc(void);
		_ETHREAD*	get_current_thread(void);
	}
}

extern "C" {

		NTSYSAPI
			VOID
			NTAPI
			KeStackAttachProcess(
				_In_  _EPROCESS*  Process,
				_Out_ _KAPC_STATE* ApcState
			);

		NTSYSAPI
			VOID
			NTAPI
			KeUnstackDetachProcess(
				_In_ _KAPC_STATE* ApcState
			);


		NTSTATUS NTAPI PsLookupProcessByProcessId(IN HANDLE 	ProcessId,
			OUT PEPROCESS* Process
		);

} // extern "C"




//not perfect as we are messing with cr3 and can still be interrupted
extern	   void			stack_attach(_ETHREAD* thread, _EPROCESS* eproc, _KAPC_STATE* apc_state);
extern	   void			stack_detach(_ETHREAD* thread, _KAPC_STATE* apc_state);

#endif