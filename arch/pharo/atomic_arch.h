/* One processor, and a thread is taken off it only where it makes a
 * call or jumps backwards. Nothing can run between the load and the
 * store below, so plain C is atomic here. */
#define a_cas a_cas
static inline int a_cas(volatile int *p, int t, int s)
{
	int old = *p;
	if (old == t) *p = s;
	return old;
}

#define a_barrier a_barrier
static inline void a_barrier()
{
}

/* Address 0 is memory like any other: a write to it does not stop the
 * process. Ask the kernel for the signal that it would have got. */
long __pharo_syscall(long, long, long, long, long, long, long);

#define a_crash a_crash
static inline void a_crash()
{
	/* kill(getpid(), SIGSEGV), then exit_group() should a handler return */
	__pharo_syscall(129, __pharo_syscall(172, 0, 0, 0, 0, 0, 0), 11, 0, 0, 0, 0);
	for (;;) __pharo_syscall(94, 128+11, 0, 0, 0, 0, 0);
}
