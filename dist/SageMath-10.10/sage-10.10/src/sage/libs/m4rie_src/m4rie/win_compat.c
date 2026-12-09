/* [local native-Windows patch] MSVC has no POSIX random(). */
#include <stdlib.h>

long random(void)
{
    return (long)rand();
}
