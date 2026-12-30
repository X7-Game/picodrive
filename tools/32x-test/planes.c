/* From the root: mipsel-linux-gcc -O2 -mdspr2 -DMIPS_PREF30 -fno-strict-aliasing
 *   -ffunction-sections -I. tools/32x-test/planes.c -Wl,--gc-sections -o planes */
#include <assert.h>
#include <pico/pico_int.h>

// PREF 30 can discard a whole line. QEMU treats it as a no-op.
#if defined(__mips__) && defined(MIPS_PREF30)
static unsigned prepared;
static void prepare(u16 *p)
{
  assert(!((uintptr_t)p & 31));
  assert(p == (u16 *)Pico.est.DrawLineDest + 16 * prepared);
  memset(p, 0, 32);
  prepared++;
}
#undef PREPARE32
#define PREPARE32(p) prepare(p)
#endif
#include <pico/draw.c>

struct Pico Pico;
struct PicoMem PicoMem ALIGNED(32);
PicoInterface PicoIn;
void PicoDoHighPal555SMS(void) { assert(0); }

static void palette_rows(void)
{
  u16 dst[384] ALIGNED(32), ref[384];
  for (int i = 0; i < 256; i++)
    Pico.est.HighPal[i] = 0x8000 | i;
  for (int i = 0; i < 320; i++)
    Pico.est.HighCol[8+i] = i;
  for (int wide = 0; wide <= 1; wide++)
  for (int off = 16; off < 32; off++) {
    int start = off + (wide ? 0 : 32);
    Pico.video.reg[12] = wide;
    Pico.est.rendstatus = PDRAW_BORDER_32;
    Pico.est.DrawLineDest = dst + off;
    DrawLineDestIncrement = 640;
    memset(dst, 0xa5, sizeof(dst));
    memcpy(ref, dst, sizeof(dst));
    for (int i = 0; i < (wide ? 320 : 256); i++)
      ref[start+i] = Pico.est.HighPal[i & 255];
    FinalizeLine555(0, 0, &Pico.est);
    assert(!memcmp(dst, ref, sizeof(dst)));
#if defined(__mips__) && defined(MIPS_PREF30)
    assert(prepared == (wide && off == 16 ? 20 : 0));
    prepared = 0;
#endif
  }
}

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
  palette_rows();
}
