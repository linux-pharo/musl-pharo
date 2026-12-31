#include <setjmp.h>
#include <signal.h>
#include "syscall.h"

long __pharo_setjmp(void *);

/* longjmp puts the mask back before it jumps. */
__attribute__((__noinline__))
int sigsetjmp(sigjmp_buf buf, int save)
{
	buf->__fl = save;
	if (save)
		__syscall(SYS_rt_sigprocmask, SIG_SETMASK, 0, buf->__ss, _NSIG/8);
	return __pharo_setjmp(buf);
}

weak_alias(sigsetjmp, __sigsetjmp);
