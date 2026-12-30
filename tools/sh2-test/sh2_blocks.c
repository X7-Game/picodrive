/* Whole-block tests for the MIPS recompiler. */
#include <assert.h>
#include <string.h>
#include <sys/mman.h>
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

/* Check the carry through an in-place swap, and both ends of 48-bit MAC.L. */
static void arithmetic(void)
{
	const u32 pc = 0x02004000;
	const u16 code[] = {
		0x311e, 0x6118, 0x0229, /* ADDC R1,R1; SWAP.B R1,R1; MOVT R2 */
		0x045f, 0xaffe, 0x0009  /* MAC.L @R5+,@R4+; BRA .; NOP */
	};
	const struct {
		u32 hi, lo, factor, out_hi, out_lo, sr;
	} cases[] = {
		{ 0x12345678, ~0u, 1, 0x12345679, 0, 0 },
		{ 0xdead7fff, ~0u, 1, 0x7fff, ~0u, 2 },
		{ 0xbeef8000, 0, ~0u, 0x8000, 0, 2 },
		{ 0xffff8000, 1, ~0u, 0xffff8000, 0, 2 },
	};
	u32 mask, *data = msh2.p_sdram;

	memcpy(p32x_sh2_get_mem_ptr(pc, &mask, &msh2), code, sizeof(code));
	data[0] = CPU_BE2(1);
	for (unsigned i = 0; i < ARRAY_SIZE(cases); i++) {
		data[1] = CPU_BE2(cases[i].factor);
		msh2.pc = pc;
		msh2.sr = cases[i].sr | 1;
		msh2.r[1] = (i & 1) ? 0x92345678 : 0x12345678;
		msh2.r[4] = 0x06000000;
		msh2.r[5] = 0x06000004;
		msh2.mach = cases[i].hi;
		msh2.macl = cases[i].lo;
		sh2_execute_drc(&msh2, 1);
		assert(msh2.r[1] == 0x2468f1ac && msh2.r[2] == (i & 1));
		assert(msh2.sr == (cases[i].sr | (i & 1)));
		assert(msh2.mach == cases[i].out_hi && msh2.macl == cases[i].out_lo);
	}
}

/* Stop at the next block entry, including any cycle debt in the check. */
static void run_group(u32 pc, int cycles, struct sh2_state *out)
{
	msh2.pc = pc;
	msh2.macl = msh2.mach = 0;
	int left = sh2_execute_drc(&msh2, 1);
	assert(left == 1 - cycles);
	sh2_core_get(out);
	out->pc -= pc;
}

/* Compare each fast path and its fallback with an equivalent scalar block. */
static void data_groups(void)
{
	const u32 pc = 0x02006000;
	u32 mask;
	u16 *code = p32x_sh2_get_mem_ptr(pc, &mask, &msh2);
	u16 *src = msh2.p_sdram, *dst = Pico32xMem->dram[0];
	struct sh2_state ref, got;
	/* CLRMAC; MAC.L @R10+,@R1+ interleaved with ADD #8,R1; BRA .; NOP */
	const u16 mac[] = { 0x0028, 0x01af, 0x7108, 0x01af, 0x7108, 0x01af,
			    0x7108, 0x01af, 0xaffe, 0x0009 };
	/* ADDC R13,R8; MOV.W @(R0,R0),R1; ADDC R14,R0; MOV.W R1,@-R6 */
	const u16 step[] = { 0x38de, 0x010d, 0x30ee, 0x2615 };

	msh2.p_dram = dst;
	for (unsigned i = 0; i < 0x20000; i++)
		src[i] = (i * 0x9e37) & ((i & 3) ? 0xffff : 0xff00);
	memcpy(code, mac, sizeof(mac));
	memcpy(code + 16, mac, sizeof(mac));
	code[16] = 0x0009; /* NOP: accumulator already zero */
	for (int i = 0; i < 32; i++) {
		for (int alt = 0; alt < 2; alt++) {
			msh2.sr = i & 3; /* S requires saturation after each product */
			msh2.r[1] = 0x06000000 + i;
			msh2.r[10] = 0x0603fff0 + (i & 7);
			run_group(pc + alt*32, 16, alt ? &ref : &got);
		}
		assert(!memcmp(&ref, &got, sizeof(got)));
	}

	/* Also stop after the last load and ADDC, without the last store. */
	for (int tail = 0; tail <= 1; tail++)
	for (int n = 3; n <= 8-tail; n++) {
		int slot = n + 8*tail, len = 4*n + 3*tail;
		u16 words[8], *p = code + 128*slot;
		for (int i = 0; i < n; i++) {
			memcpy(p + 4*i, step, sizeof(step));
			memcpy(p + 64 + 4*i, step, sizeof(step));
			if (i & 1)
				p[64 + 4*i] = 0x38ce; /* same addend in R12 breaks the run */
		}
		if (tail) {
			memcpy(p + 4*n, step, 3 * sizeof(*p));
			memcpy(p + 64 + 4*n, step, 3 * sizeof(*p));
		}
		p[len] = p[64 + len] = 0xaffe;
		p[len+1] = p[64 + len+1] = 0x0009;
		for (int i = 0; i < 128; i++) {
			for (int alt = 0; alt < 2; alt++) {
				memset(dst, 0xa5, sizeof(words));
				msh2.sr = i & 3;
				msh2.r[0] = 0x0301ffc0 + i;
				msh2.r[6] = 0x24020010;
				msh2.r[8] = 0xffffffc0 + i;
				msh2.r[12] = msh2.r[13] = (i & 4) ? ~0u : 0x87654321;
				msh2.r[14] = (i >> 3) - 8;
				run_group(pc + 256*slot + alt*128, len, alt ? &ref : &got);
				if (!alt)
					memcpy(words, dst, sizeof(words));
			}
			assert(!memcmp(&ref, &got, sizeof(got)));
			assert(!memcmp(words, dst, sizeof(words)));
		}
	}
}

/* The two row loops both use ADDC R4,R3. Substituting an equal R8 in
 * the second copy breaks the pattern without changing the result. */
static void row_groups(void)
{
	const u32 pc = 0x02008000;
	const u16 bytes[] = { 0x621c, 0x4118, 0x221b, 0x2025, 0x334e, 0x6170, 0x375e, 0x2625 };
	const u16 swap[] = { 0x6218, 0x334e, 0x010d, 0x305e, 0x2625,
			     0x6218, 0x2625, 0x334e, 0x010d, 0x305e };
	struct sh2_state ref, got;
	u16 *src = msh2.p_sdram, *dst = Pico32xMem->dram[0];
	u32 mask;

	msh2.p_dram = dst;
	msh2.fast_map[3][1] = 0x3ffff;
	for (int i = 0; i < 256; i++)
		src[i] = (i & 1) ? 0x8001 : (i & 2) ? 0x3400 : 0;
	for (int dual = 0; dual < 2; dual++) {
		const u16 *seq = dual ? bytes : swap;
		int len = dual ? ARRAY_SIZE(bytes) : ARRAY_SIZE(swap);
		int words = len * (dual ? 4 : 2);
		u16 *p = p32x_sh2_get_mem_ptr(pc + 256*dual, &mask, &msh2);
		for (int i = 0; i < words; i += len)
			memcpy(p + i, seq, len * sizeof(*p));
		p[words] = 0xaffe;
		p[words + 1] = 0x0009;
		memcpy(p + 64, p, (words + 2) * sizeof(*p));
		p[64 + len + (dual ? 4 : 1)] = 0x338e;

		for (int i = 0; i < 64; i++) {
			u16 want[16];
			for (int alt = 0; alt < 2; alt++) {
				memset(dst, 0xa5, sizeof(want));
				msh2.sr = i & 3;
				msh2.r[0] = dual ? 0x24020010 : 0x03000040 + i;
				msh2.r[1] = (i & 2) ? 0x80000012 : 0x3400;
				msh2.r[3] = 0xfffffffe;
				msh2.r[4] = msh2.r[8] = (i & 4) ? ~0u : 1;
				msh2.r[5] = (i >> 3) - 4;
				msh2.r[6] = (i & 1) ? 0x2402000e : 0x24020020;
				msh2.r[7] = 0x06000040 + i;
				run_group(pc + 256*dual + 128*alt, words, alt ? &ref : &got);
				if (!alt)
					memcpy(want, dst, sizeof(want));
			}
			assert(!memcmp(&ref, &got, sizeof(got)));
			assert(!memcmp(want, dst, sizeof(want)));
		}
	}
}

/* Either flagged halfword must send MOV.L to the write handler. */
static void long_access(void)
{
	const u32 pc = 0x02005000;
	const u16 code[] = { 0x2212, 0x6322, 0xaffe, 0x0009 }; /* store R1, load R3 via R2 */
	const u32 bases[] = { 0x06000000, 0x26000000, 0xc0000000 };
	u32 mask;

	memcpy(p32x_sh2_get_mem_ptr(pc, &mask, &msh2), code, sizeof(code));
	for (unsigned i = 0; i < ARRAY_SIZE(bases); i++) {
		int da = i == 2;
		u32 off = da ? 0xffc : 0x3fffc;
		u8 *flags = da ? msh2.p_drcblk_da : msh2.p_drcblk_ram;
		u32 *mem = da ? (void *)msh2.data_array : msh2.p_sdram;
		u32 *map = msh2.fast_map[bases[i] >> SH2_READ_SHIFT];
		map[0] = (uptr)mem;
		map[3] = off;
		for (int j = 0; j < 4; j++) {
			msh2.drcblk_any[off >> SH2_DRCBLK_ANY_SHIFT] = j != 0;
			flags[off >> 1] = j == 2;
			flags[(off >> 1) + 1] = j == 3 ? 0x80 : 0;
			mem[off >> 2] = CPU_BE2(0x12345678);
			msh2.r[1] = 0x89abcdef;
			msh2.r[2] = bases[i] + off + (j & 1);
			sh2_bus = (struct sh2_bus){ .have_write = 1, .write_size = 4,
				.write_addr = msh2.r[2], .write_val = msh2.r[1] };
			msh2.pc = pc;
			int left = sh2_execute_drc(&msh2, 1);
			assert(left == -1 && sh2_bus.writes == (j >= 2) && !sh2_bus.reads);
			assert(!sh2_bus.addr_errors && !sh2_bus.size_errors && !sh2_bus.value_errors);
			assert(msh2.r[3] == (j >= 2 ? 0x12345678 : 0x89abcdef));
			assert(mem[off >> 2] == CPU_BE2(msh2.r[3]));
		}
		flags[(off >> 1) + 1] = 0;
		msh2.drcblk_any[off >> SH2_DRCBLK_ANY_SHIFT] = 0;
	}
}

/* MOVA keeps these PC-relative loads out of the constant pool. */
static void live_literals(void)
{
	const u16 code[] = {
		0xc77e, 0x91fc, 0xd27d, /* MOVA $ffc; MOV.W $ffe,R1; MOV.L $ffc,R2 */
		0x93fb, 0xd47d,         /* MOV.W and MOV.L from the mirror at $1000 */
		0xaffe, 0x0009          /* BRA .; NOP */
	};
	u32 mask;

	for (int pass = 0; pass < 4; pass++) {
		SH2 *sh2 = &sh2s[pass & 1];
		int handler = pass == 2;
		u32 pc = pass < 2 ? 0xc0000e00 : 0xc1000e00;
		u32 *map = sh2->fast_map[pc >> SH2_READ_SHIFT];
		u16 *mem = pass == 3 ? (void *)Pico32xMem->sdram : (void *)sh2->data_array;

		memcpy(p32x_sh2_get_mem_ptr(pc, &mask, sh2), code, sizeof(code));
		map[0] = (uptr)mem;
		map[2] = handler ? (uptr)port | MAP_FLAG : 0xffe;
		map[3] = 0xffc;
		for (unsigned i = 0; i < 4; i++) {
			mem[0x7fe] = 0x1234 + i + pass;
			mem[0x7ff] = 0xfffe + i;
			mem[0] = 0x7ffe + i;
			mem[1] = 0x4321 - i;
			sh2->pc = pc;
			sh2->sr = i;
			reads = 0;
			int left = sh2_execute_drc(sh2, 1);
			assert(left == -4 && sh2->pc == pc + 10 && sh2->sr == i);
			assert(reads == 2 * handler);
			assert(sh2->r[0] == pc + 0x1fc);
			assert(sh2->r[1] == (handler ? 0 : (u32)(s16)mem[0x7ff]));
			assert(sh2->r[2] == ((u32)mem[0x7fe] << 16 | mem[0x7ff]));
			assert(sh2->r[3] == (handler ? 0 : (u32)(s16)mem[0]));
			assert(sh2->r[4] == ((u32)mem[0] << 16 | mem[1]));
		}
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

int main(int argc, char **argv)
{
	if (argc > 1) {
		assert(argc == 2 && !strcmp(argv[1], "--direct"));
		Pico32xMem = mmap((void *)0x06000000, sizeof(*Pico32xMem), PROT_READ | PROT_WRITE,
				 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
		assert((uptr)Pico32xMem == 0x06000000);
	}
	sh2_core_init();
	msh2.p_sdram = Pico32xMem->sdram;
	msh2.fast_map[3][0] = (uptr)msh2.p_sdram;
	msh2.fast_map[3][2] = 0x3fffe;
	msh2.fast_map[3][3] = 0x3fffc;
	counted_poll();
	arithmetic();
	data_groups();
	row_groups();
	long_access();
	overlapping_blocks();
	live_literals();
	evict_all();
}
