#include <setjmp.h>
#include <signal.h>
#include "syscall.h"

/* The function that called setjmp or sigsetjmp with this buffer goes on
 * as if that call had returned the value. */
_Noreturn void __pharo_longjmp(void *, long);

_Noreturn void longjmp(jmp_buf buf, int ret)
{
	if (buf->__fl)
		__syscall(SYS_rt_sigprocmask, SIG_SETMASK, buf->__ss, 0, _NSIG/8);
	__pharo_longjmp(buf, ret ? ret : 1);
}

weak_alias(longjmp, _longjmp);
