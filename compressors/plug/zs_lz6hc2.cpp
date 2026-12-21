/* -ma:lz6hc2 (since zpaq-std 2.23.0): lz6's hc v2 block format (lz6 2.2.0 on, lz6_HC2_format.md),
   levels 1..15. A byte-aligned LZ format made for decoding speed.

   An hc v2 block holds at most 16 MiB, so the stream is a container of blocks ("chunks") of at
   most 16 MiB of original data each, as -ma:lz6's:
       [n_chunks:4 LE]   then n_chunks times:   [csize:4 LE][hc v2 block, csize bytes]
   Each block carries its own decoded size. An empty input is one chunk, the empty RAW block [0x00].
   The ZPAQL decoder is ZPAQLZ6HC2 (compressors/zpaqlz6hc2/). See zs_codec.h. */
#include "zs_plugin.h"
#include <string.h>
extern "C" {
#include "../lz6/lz6hc2.h"
}

static const size_t ZS_L6H2_CHUNK = (size_t)LZ6HC2_MAXBLOCK;            /* original bytes a chunk: 16 MiB */
static const size_t ZS_L6H2_CSIZE_MAX = (size_t)LZ6HC2_MAXBLOCK + 16;   /* ZPAQLZ6HC2's limit on csize */

static size_t zs_l6h2_chunks(size_t n) {
	return n == 0 ? 1 : (n + ZS_L6H2_CHUNK - 1) / ZS_L6H2_CHUNK;
}
static void zs_l6h2_put32(unsigned char* p, size_t v) {
	p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); p[2] = (unsigned char)(v >> 16); p[3] = (unsigned char)(v >> 24);
}
static size_t zs_l6h2_get32(const unsigned char* p) {
	return (size_t)p[0] | ((size_t)p[1] << 8) | ((size_t)p[2] << 16) | ((size_t)p[3] << 24);
}

static size_t zs_bound(size_t n, int) {
	if (n > 0x7E000000)
		return 0;
	/* a chunk: its size and LZ6HC2_COMPRESSBOUND (n + 16) */
	return 4 + n + zs_l6h2_chunks(n) * (4 + 16);
}
static long long zs_compress(const void* src, size_t n, void* dst, size_t cap, int level) {
	if (n > 0x7E000000 || level < 1 || level > 15)
		return -1;
	const char* s = (const char*)src;
	unsigned char* d = (unsigned char*)dst;
	const size_t nch = zs_l6h2_chunks(n);
	size_t o = 4;
	if (cap < 4)
		return -1;
	zs_l6h2_put32(d, nch);
	LZ6_hc2ctx_t* ctx = n > 0 ? LZ6_createHC2() : nullptr;   /* NULL (no memory): every chunk is RAW */
	for (size_t i = 0; i < nch; ++i) {
		const size_t off = i * ZS_L6H2_CHUNK;
		const size_t m = n - off < ZS_L6H2_CHUNK ? n - off : ZS_L6H2_CHUNK;
		if (cap - o < 4 + 1 + m) {
			LZ6_freeHC2(ctx);
			return -1;
		}
		const size_t room = cap - o - 4 < ZS_L6H2_CSIZE_MAX ? cap - o - 4 : ZS_L6H2_CSIZE_MAX;
		int c = 0;
		if (m > 0 && ctx)
			c = LZ6_compress_hc2(ctx, s + off, (char*)d + o + 4, (int)m, (int)room, level);
		if (c <= 0) {
			/* no memory (or the empty chunk): the RAW block, [0x00][bytes] */
			d[o + 4] = 0x00;
			if (m > 0)
				memcpy(d + o + 5, s + off, m);
			c = (int)m + 1;
		}
		zs_l6h2_put32(d + o, (size_t)c);
		o += 4 + (size_t)c;
	}
	LZ6_freeHC2(ctx);
	return (long long)o;
}
static long long zs_decompress(const void* src, size_t n, void* dst, size_t cap, int) {
	const unsigned char* s = (const unsigned char*)src;
	char* d = (char*)dst;
	if (n < 4)
		return -1;
	const size_t nch = zs_l6h2_get32(s);
	size_t i = 4, o = 0;
	for (size_t k = 0; k < nch; ++k) {
		if (n - i < 4)
			return -1;
		const size_t c = zs_l6h2_get32(s + i);
		i += 4;
		if (c < 1 || c > ZS_L6H2_CSIZE_MAX || c > n - i)
			return -1;
		const size_t room = cap - o < ZS_L6H2_CHUNK ? cap - o : ZS_L6H2_CHUNK;
		const int r = LZ6_decompress_hc2((const char*)s + i, d + o, (int)c, (int)room);
		if (r < 0)
			return -1;
		i += c;
		o += (size_t)r;
	}
	if (i != n)
		return -1;
	return (long long)o;
}

ZS_DEFINE_CODEC(lz6hc2, "lz6 v2.5.0 (hc v2)", 1, 15, zs_bound, zs_compress, zs_decompress, nullptr, nullptr)
