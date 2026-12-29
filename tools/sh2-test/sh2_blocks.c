/* Whole-block tests for the MIPS recompiler. */
#include <assert.h>
#include <string.h>
#include "core.h"
#include <pico/pico_int.h>
#include <pico/memory.h>
#include "compiler.h"

static int reads;

static u32 REGPARM(2) port(u32 a, SH2 *sh2)
{
	(void)a;
	(void)sh2;
	return ++reads == 3 ? -1 : 0;
}

static int run(u32 pc, u32 addr, u32 count, int budget, struct sh2_state *out)
{
	int left;

	msh2.pc = pc;
	msh2.sr = 0x3f3;
	msh2.r[1] = count;
	msh2.r[2] = addr;
	reads = 0;
	left = sh2_execute_drc(&msh2, budget);
	sh2_core_get(out);
	out->pc -= pc;
	return left;
}

/* Compare a counted poll with the equivalent, unoptimized CMP/EQ loop. */
static void counted_poll(void)
{
	const u32 pc = 0x02002000;
	const u32 counts[] = { 0, 1, 2, 3, 57, ~0u };
	const u32 bases[] = { 0x06000000, 0x26000000, 0x07fffffe };
	u16 code[] = {
		0x8521, 0x2008, 0x8b02, /* MOV.W @(2,R2),R0; TST R0,R0; BF out */
		0x4110, 0x8bfa, 0x0009, /* DT R1; BF loop; NOP */
		0xaffe, 0x0009          /* out: BRA out; NOP */
	};
	u32 mask;

	memcpy(p32x_sh2_get_mem_ptr(pc, &mask, &msh2), code, sizeof(code));
	code[1] = 0x8800; /* CMP/EQ #0,R0 */
	memcpy(p32x_sh2_get_mem_ptr(pc + 32, &mask, &msh2), code, sizeof(code));
	msh2.p_sdram = Pico32xMem->sdram;
	msh2.fast_map[3][0] = (uptr)msh2.p_sdram;
	msh2.fast_map[3][2] = 0x3fffe;
	msh2.fast_map[4][2] = msh2.fast_map[0x13][2] = (uptr)port | MAP_FLAG;

	for (unsigned i = 0; i < ARRAY_SIZE(bases); i++)
	for (unsigned j = 0; j < ARRAY_SIZE(counts); j++)
	for (int budget = 1; budget <= 512; budget++) {
		struct sh2_state ref, got;
		int cycles = run(pc + 32, bases[i], counts[j], budget, &ref);
		int n = reads;
		int used = run(pc, bases[i], counts[j], budget, &got);
		assert(used == cycles && reads == n);
		assert(!memcmp(&got, &ref, sizeof(got)));
	}
}

static void execute(SH2 *sh2, u32 pc, u32 value)
{
	sh2->pc = pc;
	sh2->sr = 1;
	sh2->r[0] = 0;
	sh2_execute_drc(sh2, 6);
	assert(sh2->r[0] == value);
}

static unsigned cached(SH2 *sh2, u32 pc)
{
	unsigned n = 0;
	for (unsigned i = 0; i < ARRAY_SIZE(sh2->branch_cache); i++)
		n += sh2->branch_cache[i].pc == pc;
	return n;
}

static void overlapping_blocks(void)
{
	const u32 pc = 0x06002000;
	/* BT pc; NOP; MOV #1,R0; BRA .; NOP */
	const u16 code[] = { 0x8900, 0x0009, 0xe001, 0xaffe, 0x0009 };
	u32 mask;
	u16 *p = p32x_sh2_get_mem_ptr(pc, &mask, &msh2);

	ssh2.is_slave = 1;
	int ret = sh2_drc_init(&ssh2);
	assert(ret == 0);
	sh2_drc_mem_setup(&ssh2);
	memcpy(p - 2, code, sizeof(code));
	execute(&msh2, pc, 1);
	execute(&msh2, pc, 1);
	execute(&ssh2, pc, 1);
	assert(cached(&msh2, pc) == 2 && cached(&ssh2, pc) == 2);

	/* A new entry at pc must invalidate only the hash lookup on both CPUs. */
	execute(&msh2, pc - 4, 1);
	assert(cached(&msh2, pc) == 1 && cached(&ssh2, pc) == 1);
	p[0] = 0xe002;
	sh2_drc_wcheck_ram(pc, 2, &msh2);
	assert(!cached(&msh2, pc) && !cached(&ssh2, pc));
	execute(&ssh2, pc, 2);
	execute(&msh2, pc, 2);
}

static void run_block(u32 pc, int words, u32 value)
{
	u32 mask;
	u16 *p = p32x_sh2_get_mem_ptr(pc, &mask, &msh2);

	p[0] = 0xe000 | value; /* MOV #value,R0 */
	for (int i = 1; i < words - 2; i++)
		p[i] = 0x7001 | ((1 + i % 15) << 8); /* ADD #1,R1..R15 */
	p[words - 2] = 0xaffe; /* BRA . */
	p[words - 1] = 0x0009;
	execute(&msh2, pc, value); /* translate */
	execute(&msh2, pc, value); /* populate the caches */
}

static void evict_all(void)
{
	const u32 pc = 0xc0000000;

	for (int n = 1; n <= 2; n++) {
		sh2_drc_flush_all();
		for (int i = 0; i < n; i++)
			run_block(pc + 512*i, 256, i + 1);
		/* Reserving 1022*128 bytes empties the 128 KiB data-array cache. */
		run_block(pc + 0x800, 1022, 3);
		for (unsigned i = 0; i < ARRAY_SIZE(msh2.branch_cache); i++)
			assert(msh2.branch_cache[i].pc >= pc + 0x800);
		run_block(pc, 256, 4);
	}
}

int main(void)
{
	sh2_core_init();
	counted_poll();
	overlapping_blocks();
	evict_all();
}
