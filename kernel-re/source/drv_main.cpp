#include <ntddk.h>
#include "sm.hpp"



extern "C" NTSTATUS 
drv_main(sm::sm_ctx_t* ctx) {
	if (!ctx) return STATUS_INVALID_PARAMETER;

	sm::sm_status_e status = sm::initilize(ctx);
	if(status != sm::sm_status_e::success)
		return STATUS_UNSUCCESSFUL;

	return STATUS_SUCCESS;
}