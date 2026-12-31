#define _GNU_SOURCE
#include <errno.h>
#include <sched.h>
#include <stdarg.h>
#include "pthread_impl.h"
#include "syscall.h"

/* Only a child that the parent waits for (CLONE_VFORK): it continues in a
 * copy of the calls that led here and runs func on the parent's stack,
 * below what the parent uses; the stack that was passed is not needed.
 * A thread would need an instance of its own in the image. */
int __clone(int (*func)(void *), void *stack, int flags, void *arg, ...)
{
	va_list ap;
	pid_t *ptid, *ctid;
	void *tls;
	long pid;

	if ((flags & (CLONE_VM | CLONE_VFORK)) != (CLONE_VM | CLONE_VFORK) ||
	    (flags & CLONE_THREAD))
		return -ENOSYS;
	va_start(ap, arg);
	ptid = va_arg(ap, pid_t *);
	tls = va_arg(ap, void *);
	ctid = va_arg(ap, pid_t *);
	va_end(ap);
	pid = __syscall(SYS_clone, flags, 0, ptid, ctid, tls);
	if (pid)
		return pid;
	__syscall(SYS_exit, func(arg));
	for (;;);
}
