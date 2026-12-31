#include <signal.h>

#define ELF_NGREG 12
#define ELF_NFPREG 0
typedef unsigned long elf_greg_t, elf_gregset_t[ELF_NGREG];
typedef struct {} elf_fpregset_t;
