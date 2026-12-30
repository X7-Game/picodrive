/* From the root: mipsel-linux-gcc -O2 -mdspr2 -DEMU_F68K -D_USE_CZ80
 *   -ffunction-sections -fdata-sections -fno-strict-aliasing -I.
 *   tools/32x-test/fm-queue.c pico/sound/ym2612.c pico/misc.c
 *   -Wl,--gc-sections -lm -o fm-queue */
#include <assert.h>
#include <pico/memory.c>
#include <pico/sound/sound.c>

struct Pico Pico;
PicoInterface PicoIn;
M68K_CONTEXT PicoCpuFM68k;
cz80_struc CZ80;
void PicoSyncZ80(unsigned int cycles) { assert(0); }
void z80_reset(void) { assert(0); }
void lprintf(const char *fmt, ...) { assert(0); }

static void reg(unsigned addr, unsigned value)
{
  unsigned port = (addr & 0x100) ? 2 : 0;
  ym2612_write_local(port, addr & 255, 1);
  ym2612_write_local(port + 1, value, 1);
  assert(ym2612.REGS[addr] == value);
}

static void render(int batched)
{
  static s16 out[2 * 735];
  memset(&Pico, 0, sizeof(Pico));
  memset(PsndBuffer, 0, sizeof(PsndBuffer));
  PicoIn.AHW = batched ? PAHW_32X : 0;
  PicoIn.opt = POPT_EN_FM | POPT_EN_STEREO;
  PicoIn.sndOut = out;
  Pico.snd.len = 735;
  Pico.snd.clkz_mult = 1 << 14;
  PsndFMUpdate = YM2612UpdateONE;
  YM2612Init_(OSC_NTSC / 7, 44100, ST_SSG);
  timers_reset();
  PsndStartFrame();
  assert(fm_queue_enabled == batched);

  for (int s = 0; s < 4; s++)
    reg(0x50 + 4*s, 0x1f);
  reg(0xb0, 7);
  reg(0xa4, 0x22);
  reg(0xa0, 0x7c);
  reg(0x28, 0xf0);
  assert(ym2612_read_local_z80(0) & 0x80);
  assert(!!fm_count == batched);

  // Cross two full queues, change banks and repeat some sample times.
  for (int i = 0; i < 150; i++) {
    Pico.t.z80c_aim = (i & ~1) * 192;
    reg(i & 1 ? 0x140 : 0x40, i & 127);
  }
  reg(0x27, 0x40);
  assert(!fm_count && ym2612.OPN.ST.mode == 0x40);
  reg(0x1b6, 0x40);
  reg(0x2b, 0x80);
  assert(!fm_count && ym2612.dacen);

  // A flush must preserve an address written without a data byte.
  PsndStartFrame();
  Pico.t.z80c_aim += 640;
  reg(0xb4, 0x80);
  ym2612_write_local(2, 0xa4, 1);
  PsndFlushFM();
  assert(!fm_count && !fm_queue_enabled);
  assert(ym2612.addr_A1 == 1 && ym2612.OPN.ST.address == 0xa4);
  PsndDoFM(735 * 64);
}

int main(void)
{
  s32 samples[ARRAY_SIZE(PsndBuffer)];
  YM2612 state;
  int audible = 0;
  render(0);
  for (unsigned i = 0; i < ARRAY_SIZE(PsndBuffer); i++)
    audible |= PsndBuffer[i];
  assert(audible);
  memcpy(samples, PsndBuffer, sizeof(samples));
  memcpy(&state, &ym2612, sizeof(state));
  render(1);
  assert(!memcmp(samples, PsndBuffer, sizeof(samples)));
  assert(!memcmp(&state, &ym2612, sizeof(state)));

  PicoIn.AHW |= PAHW_MCD;
  PsndStartFrame();
  assert(!fm_queue_enabled);
  PicoIn.AHW = PAHW_32X;
  PicoIn.opt &= ~POPT_EN_FM;
  PsndStartFrame();
  assert(!fm_queue_enabled);
  PicoIn.opt |= POPT_EN_FM;
  PsndStartFrame();
  reg(0x28, 0xf1);
  assert(fm_count == 1);
  ctl_write_z80reset(0);
  assert(!fm_count && !fm_queue_enabled && !ym2612.slot_mask);

  // Inverted SSG-EG can go negative on key-off before the attack.
  u8 buf[4096];
  Pico.t.z80c_aim = 0;
  PsndStartFrame();
  reg(0x90, 0x0c);
  reg(0x28, 0x10);
  reg(0x28, 0);
  PsndFlushFM();
  int volume = ym2612.CH[0].SLOT[0].volume;
  assert(volume < 0);
  size_t len = YM2612PicoStateSave3(buf, sizeof(buf));
  YM2612ResetChip_();
  YM2612PicoStateLoad3(buf, len);
  assert(ym2612.CH[0].SLOT[0].volume == volume);
}
