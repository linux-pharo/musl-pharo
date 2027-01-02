/* One processor, and a thread is taken off it only where it makes a
 * call or jumps backwards. The translator makes each of the compiler's
 * atomic operations a load and a store with neither in between, so no
 * loop is needed for any of them. */
#define a_cas a_cas
static inline int a_cas(volatile int *p, int t, int s)
{
	return __sync_val_compare_and_swap(p, t, s);
}

#define a_swap a_swap
static inline int a_swap(volatile int *p, int v)
{
	return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST);
}

#define a_fetch_add a_fetch_add
static inline int a_fetch_add(volatile int *p, int v)
{
	return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST);
}

#define a_fetch_and a_fetch_and
static inline int a_fetch_and(volatile int *p, int v)
{
	return __atomic_fetch_and(p, v, __ATOMIC_SEQ_CST);
}

#define a_fetch_or a_fetch_or
static inline int a_fetch_or(volatile int *p, int v)
{
	return __atomic_fetch_or(p, v, __ATOMIC_SEQ_CST);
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
