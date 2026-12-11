#include <cstdio>
int main(){
#ifdef __SIZEOF_INT128__
  printf("HAS_INT128 %d\n", (int)__SIZEOF_INT128__);
  unsigned __int128 a = 1; a <<= 100; a += 12345;
  unsigned long long lo = (unsigned long long)a;
  printf("lo=%llu\n", lo);
#else
  printf("NO_INT128\n");
#endif
  printf("sizeof(long)=%d\n", (int)sizeof(long));
  return 0;
}
