/* The thread pointer is a variable of the machine, not a register. */
unsigned long __pharo_get_tp(void);

static inline uintptr_t __get_tp()
{
	return __pharo_get_tp();
}

#define MC_PC __ip
