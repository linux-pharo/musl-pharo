#define _GNU_SOURCE
#include <stdarg.h>
#include <stdint.h>
#include "pthread_impl.h"
#include "syscall.h"

/* A child with a stack of its own does not continue in the calls of its
 * parent. It starts as a program does in _start: the machine calls a
 * function with the address of the top of the stack, where the first
 * word is the number of that function. What follows it is for the
 * function. */
struct start {
	void (*entry)(struct start *);
	int (*func)(void *);
	void *arg;
};

static void start_child(struct start *start)
{
	for (int status = start->func(start->arg);;)
		__syscall(SYS_exit, status);
}

int __clone(int (*func)(void *), void *stack, int flags, void *arg, ...)
{
	struct start *start = (void *)(((uintptr_t)stack & -16) - 16);
	va_list ap;
	pid_t *ptid, *ctid;
	void *tls;

	if (!stack) return -EINVAL;
	va_start(ap, arg);
	ptid = va_arg(ap, pid_t *);
	tls = va_arg(ap, void *);
	ctid = va_arg(ap, pid_t *);
	va_end(ap);
	*start = (struct start){ start_child, func, arg };
	return __syscall(SYS_clone, flags, start, ptid, ctid, tls);
}
