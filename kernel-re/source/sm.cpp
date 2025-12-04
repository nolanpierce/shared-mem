#include "sm.hpp"
#include <ntddk.h>
#include "ntoskrnl/system_types.hpp"
#include "ntoskrnl/ntoskrnl.hpp"


namespace sm {

	static int communication_thread(sm_host_ctx_t* ctx) {
		if (!ctx || !ctx->client_pid || !ctx->mem || ctx->size <= sizeof(sm_request_t)) return -1;
	
        DbgPrintEx(0, 0, "communication thread has started and pid -> %i/n", ctx->client_pid);
        //from here we handle all the communcitation request and make sure eveyrthing is working good
        while (true) {

        }
	}

	sm_status_e initilize(_In_ sm_ctx_t* ctx) {
        if (!ctx || !ctx->client_pid || !ctx->buffer || ctx->size < sizeof(sm_request_t))
            return sm_status_e::invalid_ctx;

		sm_host_ctx_t host_ctx = {.connected = false};

        _EPROCESS* eproc;
        NTSTATUS status = PsLookupProcessByProcessId(
            UlongToHandle(ctx->client_pid),
            &eproc
        );

        if (!NT_SUCCESS(status))  return sm_status_e::client_not_found;

		host_ctx.client_pid = ctx->client_pid; 

        // Attach once to build MDL for user buffer
        _KAPC_STATE apc;
        KeStackAttachProcess(eproc, &apc);

        host_ctx.mdl = IoAllocateMdl(
            ctx->buffer,
            (ULONG)ctx->size,
            FALSE,
            FALSE,
            nullptr
        );

        if (!host_ctx.mdl) {
            KeUnstackDetachProcess(&apc);
            ObDereferenceObject(eproc);
            return sm_status_e::failed;
        }

        __try {
            MmProbeAndLockPages(
                host_ctx.mdl,
                UserMode,
                IoModifyAccess
            );
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            KeUnstackDetachProcess(&apc);
            IoFreeMdl(host_ctx.mdl);
            ObDereferenceObject(eproc);
            return sm_status_e::failed;
        }

        host_ctx.mem = (sm_request_t*)MmMapLockedPagesSpecifyCache(
            host_ctx.mdl,
            KernelMode,
            MmNonCached,
            nullptr,
            FALSE,
            NormalPagePriority
        );

        KeUnstackDetachProcess(&apc);

        if (!host_ctx.mem) {
            MmUnlockPages(host_ctx.mdl);
            IoFreeMdl(host_ctx.mdl);
            ObDereferenceObject(eproc);
            return sm_status_e::failed;
        }

        // Initialize shared state
       host_ctx.mem->call = sm_call_e::none;
       host_ctx.mem->result = sm_result_e::success;

        // Spin up system thread
        HANDLE th = nullptr;
        status = PsCreateSystemThread(
            &th,
            THREAD_ALL_ACCESS,
            nullptr,
            nullptr,
            nullptr,
            (PKSTART_ROUTINE)communication_thread,
            &host_ctx
        );

        if (!NT_SUCCESS(status)) {
            MmUnmapLockedPages(host_ctx.mem, host_ctx.mdl);
            MmUnlockPages(host_ctx.mdl);
            IoFreeMdl(host_ctx.mdl);
            ObDereferenceObject(eproc);
            return sm_status_e::failed;
        }

        host_ctx.connected = true;
        return sm_status_e::success;
    }

}
