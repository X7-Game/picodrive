/* From the root: cc -O2 -fno-strict-aliasing -ffunction-sections -I. \
 *   tools/32x-test/merge_pp.c -Wl,--gc-sections -o merge-pp && ./merge-pp
 * Also try -DUSE_BGR555 and -DUSE_BGR565. Little endian only. */
#include <assert.h>
#include <pico/32x/draw.c>

struct Pico Pico;
struct Pico32x Pico32x;
static struct Pico32xMem mem;
struct Pico32xMem *Pico32xMem = &mem;

int main(void)
{
  u32 src[104], md[80], dst[160] ALIGNED(32);
  u8 *p = (u8 *)src, *m = (u8 *)md;
  int i, bg, pos;

  for (i = 0; i < 256; i++) {
    mem.pal_native[i] = (i << 6) | ((i & 1) ? PXPRIO : 0);
    Pico.est.HighPal[i] = 0xc000 | i;
  }
  // Single exceptions at each position, then a wholly uniform span.
  for (bg = 0; bg < 64; bg++)
  for (pos = 0; pos <= 16; pos++) {
    for (i = 0; i < 320; i++) {
      int block = i / 16;
      p[i] = block ^ ((block & 2) && (i & 15) == pos);
      m[i] = (bg ^ !!(block & 4) ^ ((block & 8) && (i & 15) == pos)) | ((i & 3) << 6);
    }
    merge_line_pp(dst, src, md, bg);
    for (i = 0; i < 320; i++) {
      u16 c = mem.pal_native[p[i ^ 1]];
      u16 ref = (c & PXPRIO) || (m[i] & 63) == bg ? c : Pico.est.HighPal[m[i]];
      assert(((u16 *)dst)[i] == ref);
    }
  }
}
