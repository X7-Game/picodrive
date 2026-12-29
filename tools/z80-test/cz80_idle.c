/* A single-step test can't check how JR -2 consumes a whole time slice. */
#include <assert.h>
#include "cz80.h"

static UINT8 mem[65536];

static void write_byte(UINT32 addr, UINT8 data)
{
    mem[addr] = data;
}

int main(void)
{
    cz80_struc cpu;

    Cz80_Init(&cpu);
    Cz80_Set_Fetch(&cpu, 0, 0xffff, (FPTR)mem);
    Cz80_Set_WriteB(&cpu, write_byte);
    mem[0] = 0x18;
    mem[1] = 0xfe;
    for (int budget = 1; budget <= 4096; budget++) {
        unsigned turns = (budget + 11) / 12;
        Cz80_Reset(&cpu);
        Cz80_Set_Reg(&cpu, CZ80_R, 0xfe);
        int used = Cz80_Exec(&cpu, budget);
        assert(used == (int)(12 * turns));
        assert(Cz80_Get_Reg(&cpu, CZ80_PC) == 0);
        assert(Cz80_Get_Reg(&cpu, CZ80_R) == (0x80 | ((0x7e + turns) & 0x7f)));
    }

    /* DJNZ shares the branch code, but must decrement B every time. */
    mem[0] = 0x10;
    Cz80_Reset(&cpu);
    Cz80_Set_Reg(&cpu, CZ80_BC, 0x0300);
    int used = Cz80_Exec(&cpu, 34);
    assert(used == 34 && Cz80_Get_Reg(&cpu, CZ80_PC) == 2);
    assert(Cz80_Get_Reg(&cpu, CZ80_BC) == 0 && Cz80_Get_Reg(&cpu, CZ80_R) == 3);

    /* EI; JR -2 must take a pending interrupt after just one JR. */
    mem[0] = 0xfb;
    mem[1] = 0x18;
    mem[2] = 0xfe;
    Cz80_Reset(&cpu);
    Cz80_Set_Reg(&cpu, CZ80_SP, 0x8000);
    Cz80_Set_Reg(&cpu, CZ80_IM, 1);
    Cz80_Set_IRQ(&cpu, 0, HOLD_LINE);
    used = Cz80_Exec(&cpu, 29);
    assert(used == 29 && Cz80_Get_Reg(&cpu, CZ80_PC) == 0x38);
    assert(mem[0x7ffe] == 1 && mem[0x7fff] == 0);
    assert(Cz80_Get_Reg(&cpu, CZ80_R) == 2);
}
