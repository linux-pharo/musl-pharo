#include <features.h>
#include "libc.h"

/* The compiler calls a main that takes (argc, argv) __main_argc_argv on
 * this machine, where a function can only be called with the arguments
 * it has; libc has a weak one for programs whose main takes none. */
int __main_argc_argv(int, char **);
weak void _init();
weak void _fini();
int __libc_start_main(int (*)(int, char **, char **), int, char **,
	void (*)(), void(*)(), void(*)());

static int start_main(int argc, char **argv, char **envp)
{
	return __main_argc_argv(argc, argv);
}

/* Called by the machine with the address of argc. */
void _start(long *p)
{
	int argc = p[0];
	char **argv = (void *)(p+1);
	__libc_start_main(start_main, argc, argv, _init, _fini, 0);
}
