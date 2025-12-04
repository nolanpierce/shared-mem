#include "utils.hpp"
#include <ntddk.h>
#include "crt/crt.hpp"
#include "ntoskrnl/ntoskrnl.hpp"




_EPROCESS* get_eproc(const char* proc_name)
{

	_LIST_ENTRY* head = &ntos_asm::get_current_eproc()->ActiveProcessLinks;
	_LIST_ENTRY* current = head;

	do {
		current = current->Flink;
		if (current == head) break;


		_EPROCESS* eproc = CONTAINING_RECORD(current, _EPROCESS, ActiveProcessLinks);
		if (!eproc) continue;

		char name[16];
		crt::ascii::init_str(name, sizeof(name),
			(const char*)eproc->ImageFileName,
			15);


		if (crt::ascii::cmp_str(name, proc_name) == 0) {
			return eproc;
		}

	} while (current != head);

	return 0;
}

unsigned long long get_dtb(_EPROCESS* eproc)
{
	return (unsigned long long)eproc->Pcb.DirectoryTableBase;
}

void* get_section_base(_EPROCESS* eproc)
{
	return (void*)eproc->SectionBaseAddress;
}

void* get_module_base(_EPROCESS* eproc, const wchar_t* module_name)
{
    if (!eproc || !module_name)
        return nullptr;

    _KAPC_STATE apc;
    PVOID result = nullptr;
    
    KeStackAttachProcess(eproc, &apc);
    __try
    {
        _PEB* peb = eproc->Peb;
        if (!peb || !peb->Ldr)
            __leave;

        _PEB_LDR_DATA* ldr = peb->Ldr;
        LIST_ENTRY* head = &ldr->InLoadOrderModuleList;
        LIST_ENTRY* cur = head->Flink;

        UNICODE_STRING target;
        RtlInitUnicodeString(&target, module_name);

        while (cur != head)
        {
            _LDR_DATA_TABLE_ENTRY* entry =
                CONTAINING_RECORD(cur, _LDR_DATA_TABLE_ENTRY, InLoadOrderLinks);

            UNICODE_STRING* base_name = &entry->BaseDllName;

            if (base_name->Buffer && base_name->Length)
            {
                if (RtlCompareUnicodeString(&target, base_name, TRUE) == 0)
                {
                    result = entry->DllBase;   // module base in this process
                    break;
                }
            }

            cur = cur->Flink;
        }
    }
    __finally
    {
        KeUnstackDetachProcess(&apc);   // 4) ALWAYS detach
    }

    return result;
}
