/* -ma:bcm (experimental): bcm-ex's raw block, the library API of bcm-ex 2.3.0
   (compressors/bcmex/bcmex.h; every bit of the block in doc/STREAM.md of bcm-ex).
   bcm-ex 2.3.1 adds BCMEX_NO_MEMORY, passed on as ZS_ERR_MEMORY.
   The level is bcm-ex's model; zpaq-std writes only model 0 (BCM 1.65's), the one
   ZPAQBCM0 decodes. The x86 filter is bcm-ex's choice from the data. See zs_codec.h.
   The library string starts with the raw block's version ("bcm-ex raw 1 "): zpaq-std
   decodes bcm0-tagged blocks natively only with a plugin of that version. */
#include "zs_plugin.h"
#include "../bcmex/bcmex.h"

static size_t zs_bound(size_t n, int) {
	return n > BCMEX_MAX_BLOCK ? 0 : n + 64;
}
/* cap is what is worth storing: bcm-ex stops early when the block outgrows it */
static long long zs_compress(const void* src, size_t n, void* dst, size_t cap, int level) {
	if (level < 0 || level > 2)
		return -1;
	const size_t r = bcmex_compress(src, n, dst, cap, level, -1);
	return r > 0 ? (long long)r : -1;
}
static long long zs_decompress(const void* src, size_t n, void* dst, size_t cap, int) {
	const long long r = bcmex_decompress(src, n, dst, cap);
	if (r == BCMEX_NO_MEMORY)
		return ZS_ERR_MEMORY;
	return r == (long long)cap ? r : -1;
}

ZS_DEFINE_CODEC(bcm, "bcm-ex raw 1 (bcm-ex 2.3.1)", 0, 0, zs_bound, zs_compress, zs_decompress, nullptr, nullptr)
