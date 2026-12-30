/* From the root: mipsel-linux-gcc -O2 -mdspr2 -fno-strict-aliasing
 *   -ffunction-sections -I. tools/32x-test/planes.c -Wl,--gc-sections -o planes */
#include <assert.h>
#include <pico/draw.c>

struct Pico Pico;
struct PicoMem PicoMem ALIGNED(32);
PicoInterface PicoIn;

int main(void)
{
  u8 pixels[2][336] ALIGNED(32);
  u16 *v = PicoMem.vram, *row = v + 0x4000;
  u8 *r = Pico.video.reg;
  unsigned status[2], opt = POPT_ACC_SPRITES;
  Pico.est.Pico = &Pico;
  Pico.est.PicoOpt = &opt;
  Pico.est.PicoMem_vram = v;
  r[2] = 0x20;
  r[12] = r[16] = 1;
  r[13] = 0x3f;
  v[16] = 0x1203;
  v[17] = 0x4567;

  // A shared map must draw like two copies, even if B scrolls differently.
  for (int scroll = 0; scroll < 3; scroll++)
  for (int pos = 0; pos <= 40; pos++)
  for (int high = 0; high <= 1; high++) {
    memset(row, 0, 128 * sizeof(*row));
    if (pos < 40)
      row[pos] = 1 | (high << 15);
    memcpy(v + 0x5000, row, 128 * sizeof(*row));
    v[0x7e01] = scroll == 1 ? 3 : 0;
    PicoMem.vsram[1] = scroll == 2 ? 8 : 0;
    for (int copy = 1; copy >= 0; copy--) {
      r[4] = 4 + copy;
      memset(pixels[copy], 0x38, sizeof(pixels[copy]));
      Pico.est.HighCol = pixels[copy];
      Pico.est.rendstatus = 0;
      DrawDisplay(0);
      status[copy] = Pico.est.rendstatus;
      if (!scroll)
        for (int i = 0; i < 40; i++)
          assert(pixels[copy][8 + 8*i] == (i == pos ? 1 : 0x38));
    }
    assert(status[0] == status[1]);
    assert(!memcmp(pixels[0], pixels[1], sizeof(pixels[0])));
  }
}
