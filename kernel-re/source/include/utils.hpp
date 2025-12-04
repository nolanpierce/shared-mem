#pragma once

#ifndef _UTILS_HPP
#define _UTILS_HPP
#include "ntoskrnl/system_types.hpp"

extern _EPROCESS*				get_eproc(const char* proc_name);
extern unsigned long long		get_dtb(_EPROCESS* eproc);
extern void*					get_section_base(_EPROCESS* eproc);
extern void*					get_module_base(_EPROCESS* eproc, const wchar_t* module_name);

#endif _UTILS_HPP