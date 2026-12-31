#include "pthread_impl.h"
#include "syscall.h"

/* A thread that unmaps its own stack and exits. The stack holds no
 * return addresses on this machine, so nothing else is needed. */
_Noreturn void __unmapself(void *base, size_t size)
{
	__syscall(SYS_munmap, base, size);
	for (;;) __syscall(SYS_exit, 0);
}
