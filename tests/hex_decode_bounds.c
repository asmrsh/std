#include <assert.h>
#include <stddef.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
extern long std_hex_decode(const char *, size_t, unsigned char *, size_t,
                           unsigned);
static int digit(int c, int upper) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (upper && c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}
int main(void) {
  size_t pages = (size_t)sysconf(_SC_PAGESIZE), n = 65536;
  assert(n % pages == 0);
  unsigned char *src =
      mmap(0, n * 2 + pages * 2, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  unsigned char *dst =
      mmap(0, n + pages * 2, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  assert(src != MAP_FAILED && dst != MAP_FAILED);
  src += pages;
  dst += pages;
  assert(mprotect(src, n * 2, PROT_READ | PROT_WRITE) == 0);
  assert(mprotect(dst, n, PROT_READ | PROT_WRITE) == 0);
  memset(src, 'F', n * 2);
  memset(dst, 0x55, n);
  assert(std_hex_decode((char *)src, n * 2, dst, n - 1, 1) == -2);
  for (size_t i = 0; i < n; i++)
    assert(dst[i] == 0x55);
  src[n * 2 - 1] = 'g';
  assert(std_hex_decode((char *)src, n * 2, dst, n, 1) == -1);
  for (size_t i = 0; i < n; i++)
    assert(dst[i] == 0x55);
  src[n * 2 - 1] = 'F';
  assert(std_hex_decode((char *)src, n * 2, dst, n, 1) == (long)n);
  for (size_t i = 0; i < n; i++)
    assert(dst[i] == 0xff);
  for (int mode = 0; mode < 2; mode++)
    for (int a = 0; a < 256; a++)
      for (int b = 0; b < 256; b++) {
        char p[2] = {(char)a, (char)b};
        unsigned char out = 0x55;
        int hi = digit(a, mode), lo = digit(b, mode);
        long ret = std_hex_decode(p, 2, &out, 1, mode);
        if (hi < 0 || lo < 0)
          assert(ret == -1 && out == 0x55);
        else
          assert(ret == 1 && out == (unsigned char)(hi * 16 + lo));
      }
}
