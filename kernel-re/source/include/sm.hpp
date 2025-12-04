#pragma once
#ifndef _SM_HPP
#define _SM_HPP
#include <stdint.h>
namespace sm {
	enum class sm_call_e : uint32_t {
		none = 0,
		ping = 12,
		unload = 999,
	};

	enum class sm_result_e : uint32_t {
		success = 0,
		unknown_call = 1,
		invalid_data = 2,
		failed = 3,
	};

	typedef enum class sm_status_e : uint32_t {
		success = 0,
		failed = 1,
		invalid_ctx = 2,
		client_not_found = 3,
	};
#define sm_status_success (sm_status) ((sm_status) == sm_status_e::success)

	struct sm_ping_request_t {
		uint32_t	in;
		uint32_t	out;
	};

	struct sm_base_request_t {
		uint32_t _In_  pid;
		uint64_t _Out_ base_address;
	};

	struct sm_module_request_t {
		uint32_t	_In_	pid;
		wchar_t		_In_	name[260];
		uint64_t	_Out_	base_address;
	};

	struct sm_read_request_t {
		uint32_t	_In_	pid;
		uint64_t	_In_	address;
		void*		_Out_	buffer;
		size_t		_In_	size;
	};

	struct sm_write_request_t {
		uint32_t	_In_	pid;
		uint64_t	_In_	address;
		void*		_In_	buffer;
		size_t		_In_	size;
	};

	struct sm_request_t {
		sm_call_e	call;
		sm_result_e result;
		void*		buffer;
		size_t		size;
	};

	struct sm_host_ctx_t {
		uint32_t	  client_pid;
		MDL*		  mdl;
		sm_request_t* mem;
		size_t		  size;
		bool	      connected;
	};

	struct sm_ctx_t {
		uint32_t  client_pid;
		void*	  buffer;
		size_t	  size;
	};

	sm_status_e initilize( sm_ctx_t* ctx );
}

#endif //_SM_HPP