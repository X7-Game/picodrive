/* Compare whole time slices against FAME with an ordinary read callback. */
#include <assert.h>
#include "core.h"
#include "fame.h"
#include <pico/memory.h>

uint8_t memory[MEM_SIZE], memory_dirty[DIRTY_PAGES];
uptr m68k_read16_map[MEM_SIZE >> M68K_MEM_SHIFT];
static int reads, changing;

static unsigned read_word(unsigned a)
{
    reads++;
    return changing && reads >= 3 ? 1 : mem_read16(a);
}

u32 m68k_read16(u32 a)
{
    return read_word(a);
}

int main(void)
{
    struct m68k_core *core = fame_core_create();
    M68K_CONTEXT *cpu = core->ctx;
    struct m68k_state start = { .sr = 0x2710 }, ref, got;

    mem_write16(0, 0xb678); /* CMP.W (abs.w),D3 */
    mem_write16(4, 0x6efa); /* BGT.S -6 */
    for (int mode = 0; mode < 4; mode++) {
        unsigned addr = mode == 2 ? 0x2000 : 0xffff8000;
        changing = mode == 1 || mode == 2;
        m68k_read16_map[255] = mode == 1 ? MAP_FLAG : 0;
        mem_write16(2, addr);
        mem_write16(addr, 0x8000);
        start.d[3] = mode == 3 ? 0x8000 : 0;
        for (int budget = 1; budget <= 256; budget++) {
            int n, cycles;
            core->set_state(cpu, &start);
            cpu->read_word = read_word;
            reads = 0;
            cycles = fm68k_emulate(cpu, budget, fm68k_reason_emulate);
            core->get_state(cpu, &ref);
            n = reads;

            core->set_state(cpu, &start);
            cpu->read_word = m68k_read16;
            reads = 0;
            int used = fm68k_emulate(cpu, budget, fm68k_reason_emulate);
            core->get_state(cpu, &got);
            assert(used == cycles && got.pc == ref.pc && got.sr == ref.sr);
            assert(got.d[3] == ref.d[3] && reads == (mode ? n : 1));
        }
    }
    core->destroy(cpu);
    free(core);
}
