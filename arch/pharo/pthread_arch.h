/* The thread pointer is a variable of the machine, not a register. */
unsigned long __pharo_get_tp(void);

static inline uintptr_t __get_tp()
{
	return __pharo_get_tp();
}

/* A program has no program headers in its memory. What a thread's copies
 * of the thread-local variables start with lies between two symbols that
 * the translator defines, as a linker would; the address of the third is
 * the alignment of the copies. */
extern hidden const char __tls_start[], __tls_end[], __tls_align[];
#define TLS_SEGMENT { .p_type = PT_TLS, .p_vaddr = (uintptr_t)__tls_start, \
	.p_filesz = (uintptr_t)__tls_end - (uintptr_t)__tls_start, \
	.p_memsz = (uintptr_t)__tls_end - (uintptr_t)__tls_start, \
	.p_align = (uintptr_t)__tls_align }

#define MC_PC __ip
