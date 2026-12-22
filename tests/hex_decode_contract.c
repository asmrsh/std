#include <assert.h>
#include <stddef.h>
#include <string.h>
extern long std_hex_decode(const char *, size_t, unsigned char *, size_t,
                           unsigned);
int main(void) {
  unsigned char out[] = {42, 42, 42, 42, 42};
  assert(std_hex_decode(0, 0, 0, 0, 0) == 0);
  assert(std_hex_decode("00fFaB", 6, out + 1, 3, 1) == 3);
  assert(out[0] == 42 && out[1] == 0 && out[2] == 255 && out[3] == 171 &&
         out[4] == 42);
  unsigned char saved[5];
  memcpy(saved, out, 5);
  assert(std_hex_decode("00abAz", 6, out + 1, 3, 1) == -1);
  assert(std_hex_decode("00Ff", 4, out + 1, 3, 0) == -1);
  assert(std_hex_decode("00a", 3, out + 1, 3, 1) == -1);
  assert(std_hex_decode("00ab", 4, out + 1, 1, 1) == -2);
  assert(std_hex_decode("00", 2, out + 1, 2, 2) == -1);
  assert(memcmp(saved, out, 5) == 0);
  unsigned char same[] = "00FFab";
  assert(std_hex_decode((char *)same, 6, same, 3, 1) == 3);
  assert(same[0] == 0 && same[1] == 255 && same[2] == 171);
}
