/* pzazpaqc.c - the loops of pzazpaq's MIX (libzpaq's, ported), in C so that
   the compiler vectorizes them. The same results as the Pascal they
   replace, bit for bit: 32-bit two's-complement arithmetic (-fwrapv), right
   shifts of negative numbers arithmetic (every compiler PZA builds with).

   pza_mix_dot:   sum of (w[i] >> 8) * p[i]                (MIX's predict)
   pza_mix_train: w[i] = clamp(w[i] + ((err * p[i] + 4096) >> 13),
                               -2^19, 2^19 - 1)             (MIX's update)

   MIT, as the rest of PZA. */
#include <stdint.h>

int32_t pza_mix_dot(const int32_t *w, const int32_t *p, int32_t n)
{
	int32_t s = 0, i;
	for (i = 0; i < n; i++)
		s += (w[i] >> 8) * p[i];
	return s;
}

void pza_mix_train(int32_t *w, const int32_t *p, int32_t n, int32_t err)
{
	int32_t i;
	for (i = 0; i < n; i++) {
		int32_t v = w[i] + ((err * p[i] + 4096) >> 13);
		v = v < -(1 << 19) ? -(1 << 19) : v;
		v = v > (1 << 19) - 1 ? (1 << 19) - 1 : v;
		w[i] = v;
	}
}
