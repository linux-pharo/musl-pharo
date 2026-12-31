#include "pthread_impl.h"

void __pharo_set_tp(unsigned long);

int __set_thread_area(void *p)
{
	__pharo_set_tp((unsigned long)p);
	return 0;
}
