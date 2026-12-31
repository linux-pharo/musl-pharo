#include <setjmp.h>

/* The machine remembers the function that called this one: a function's
 * state is not in memory, so there is nothing to store in the buffer but
 * the flag that says whether a signal mask was saved with it. */
long __pharo_setjmp(void *);

__attribute__((__noinline__))
int setjmp(jmp_buf buf)
{
	buf->__fl = 0;
	return __pharo_setjmp(buf);
}

weak_alias(setjmp, _setjmp);
weak_alias(setjmp, __setjmp);
