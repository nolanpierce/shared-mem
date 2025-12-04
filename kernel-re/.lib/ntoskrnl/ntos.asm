

PUBLIC get_current_eproc
PUBLIC get_current_thread

.code

get_current_eproc PROC
	mov rax, gs:[188h] ;KTHREAD
	mov rax, [rax + 220h] ;KPROCESS
	ret
get_current_eproc ENDP

get_current_thread PROC
	mov rax, gs:[188h]
	ret
get_current_thread ENDP

END