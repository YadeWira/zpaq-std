/* make PORTABLE=1 (the released Linux binaries). Since glibc 2.38 the headers send strtol, sscanf
   and friends to __isoc23_*, names that older systems do not have: a program built on a new system
   does not start on Debian 12 or Ubuntu 22.04. Here those names are defined inside the binary and
   call the functions of always. The only thing lost is C23's "0b101" with base 0 or 2, which
   zpaq-std does not use. Must be compiled as C99 without _GNU_SOURCE: that is what keeps the
   headers from redirecting these very calls. */
#undef _GNU_SOURCE
#undef _ISOC23_SOURCE
#undef _ISOC2X_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <sys/types.h>

#ifdef __GLIBC__
#define ZS_HIDDEN __attribute__((visibility("hidden")))
#if __GLIBC_PREREQ(2, 36)
/* the static libstdc++ (std::random_device) calls arc4random, of glibc 2.36; getentropy is of 2.25 */
extern int getentropy(void *, size_t);
ZS_HIDDEN unsigned int arc4random(void)
{
  unsigned int v;
  if (getentropy(&v, sizeof v) != 0) abort();
  return v;
}
#endif
#if __GLIBC_PREREQ(2, 38)
ZS_HIDDEN long __isoc23_strtol(const char *s, char **e, int b) { return strtol(s, e, b); }
ZS_HIDDEN long long __isoc23_strtoll(const char *s, char **e, int b) { return strtoll(s, e, b); }
ZS_HIDDEN unsigned long __isoc23_strtoul(const char *s, char **e, int b) { return strtoul(s, e, b); }
ZS_HIDDEN unsigned long long __isoc23_strtoull(const char *s, char **e, int b) { return strtoull(s, e, b); }
ZS_HIDDEN int __isoc23_sscanf(const char *s, const char *f, ...)
{
  va_list a; int r;
  va_start(a, f); r = vsscanf(s, f, a); va_end(a);
  return r;
}
ZS_HIDDEN int __isoc23_scanf(const char *f, ...)
{
  va_list a; int r;
  va_start(a, f); r = vscanf(f, a); va_end(a);
  return r;
}
#endif
#endif
typedef int zs_glibc_c23_not_empty;
