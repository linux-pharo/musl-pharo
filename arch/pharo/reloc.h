#define LDSO_ARCH "pharo"

/* Code is not in memory and nothing is relocated: there is no dynamic
 * linker for this machine. */
#define CRTJMP(pc,sp) a_crash()
