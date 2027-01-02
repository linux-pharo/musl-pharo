#define _GNU_SOURCE
#include <string.h>
#include "pthread_impl.h"
#include "syscall.h"

/* src/thread/pthread_cancel.c for a machine where code has no addresses.
 * There, the signal handler looks whether the program counter is between
 * two labels around the system call of a cancellation point, and moves it
 * to a third one. Here, the cancellation point has a word in memory that
 * says how far its system call is, and the machine makes the call through
 * __pharo_syscall_cp, which
 * - makes the call, or makes it again after a signal, only while the word
 *   is CP_WAITING, and returns -EINTR otherwise;
 * - writes CP_DONE as soon as the kernel has given a result other than
 *   that the call was interrupted, before any handler runs. */
enum { CP_DONE, CP_WAITING, CP_CANCELED };

long __pharo_syscall_cp(volatile int *, long, long, long, long, long, long, long);

hidden long __cancel(), __syscall_cp_c();

/* The word of the cancellation point the thread is in, if it is in one. */
static _Thread_local volatile int *volatile current;

long __cancel()
{
	pthread_t self = __pthread_self();
	if (self->canceldisable == PTHREAD_CANCEL_ENABLE || self->cancelasync)
		pthread_exit(PTHREAD_CANCELED);
	self->canceldisable = PTHREAD_CANCEL_DISABLE;
	return -ECANCELED;
}

/* The word is all that this function has on the stack, so the stack
 * pointer is at it while the system call waits. */
static __attribute__((noinline)) long cancellation_point(pthread_t self,
	syscall_arg_t nr, syscall_arg_t u, syscall_arg_t v, syscall_arg_t w,
	syscall_arg_t x, syscall_arg_t y, syscall_arg_t z)
{
	volatile int *outer = current;
	volatile int state = CP_WAITING;
	long r;

	current = &state;
	if (self->cancel) state = CP_CANCELED;
	r = __pharo_syscall_cp(&state, nr, u, v, w, x, y, z);
	current = outer;
	return state == CP_CANCELED ? __cancel() : r;
}

long __syscall_cp_c(syscall_arg_t nr,
                    syscall_arg_t u, syscall_arg_t v, syscall_arg_t w,
                    syscall_arg_t x, syscall_arg_t y, syscall_arg_t z)
{
	pthread_t self;
	long r;
	int st;

	if ((st=(self=__pthread_self())->canceldisable)
	    && (st==PTHREAD_CANCEL_DISABLE || nr==SYS_close))
		return __syscall(nr, u, v, w, x, y, z);

	r = cancellation_point(self, nr, u, v, w, x, y, z);
	if (r==-EINTR && nr!=SYS_close && self->cancel &&
	    self->canceldisable != PTHREAD_CANCEL_DISABLE)
		r = __cancel();
	return r;
}

static void _sigaddset(sigset_t *set, int sig)
{
	unsigned s = sig-1;
	set->__bits[s/8/sizeof *set->__bits] |= 1UL<<(s&8*sizeof *set->__bits-1);
}

static void cancel_handler(int sig, siginfo_t *si, void *ctx)
{
	pthread_t self = __pthread_self();
	ucontext_t *uc = ctx;
	volatile int *state = current;

	a_barrier();
	if (!self->cancel || self->canceldisable == PTHREAD_CANCEL_DISABLE) return;

	_sigaddset(&uc->uc_sigmask, SIGCANCEL);

	if (self->cancelasync) {
		pthread_sigmask(SIG_SETMASK, &uc->uc_sigmask, 0);
		__cancel();
	}

	/* Not in another handler that runs on top of the cancellation point:
	 * the signal comes again when that one returns. */
	if (state && (uintptr_t)state - uc->uc_mcontext.__sp < 16
	    && *state != CP_DONE) {
		*state = CP_CANCELED;
		return;
	}

	__syscall(SYS_tkill, self->tid, SIGCANCEL);
}

void __testcancel()
{
	pthread_t self = __pthread_self();
	if (self->cancel && !self->canceldisable)
		__cancel();
}

static void init_cancellation()
{
	struct sigaction sa = {
		.sa_flags = SA_SIGINFO | SA_RESTART | SA_ONSTACK,
		.sa_sigaction = cancel_handler
	};
	memset(&sa.sa_mask, -1, _NSIG/8);
	__libc_sigaction(SIGCANCEL, &sa, 0);
}

int pthread_cancel(pthread_t t)
{
	static int init;
	if (!init) {
		init_cancellation();
		init = 1;
	}
	a_store(&t->cancel, 1);
	if (t == pthread_self()) {
		if (t->canceldisable == PTHREAD_CANCEL_ENABLE && t->cancelasync)
			pthread_exit(PTHREAD_CANCELED);
		return 0;
	}
	return pthread_kill(t, SIGCANCEL);
}
