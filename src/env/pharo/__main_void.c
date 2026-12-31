#include "libc.h"

/* For a program whose main takes no arguments. One that takes
 * (argc, argv) defines __main_argc_argv itself. */
int main(void);

weak int __main_argc_argv(int argc, char **argv)
{
	return main();
}
