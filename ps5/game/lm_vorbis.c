/*
 * Lantern Miner: unpacks the Ogg Vorbis title theme with Sean Barrett's stb_vorbis, using our own maths as the
 * title has no libm.
 *
 * Copyright (C) 2026 RedHotBallBag
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#define NDEBUG
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "lm.h"
#include "lm_math.h"

/* the decoder only raises to whole powers, and relies on those coming out exact */
static double
vorbis_pow(double a, int n)
{
    double r = 1;
    while (n-- > 0)
        r *= a;
    return r;
}

static double
vorbis_ldexp(double x, int e)
{
    for (; e > 0; e--)
        x *= 2;
    for (; e < 0; e++)
        x *= 0.5;
    return x;
}

#undef floor
#undef exp
#undef log
#undef pow
#undef ldexp
#undef sin
#undef cos
#define floor(x) lm_floor(x)
#define exp(x) lm_exp(x)
#define log(x) lm_log(x)
#define pow(x, y) vorbis_pow((x), (y))
#define ldexp(x, e) vorbis_ldexp((x), (e))
#define sin(x) lm_sin(x)
#define cos(x) lm_cos(x)

#define STB_VORBIS_NO_STDIO
#define STB_VORBIS_NO_PUSHDATA_API
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include "../gfx/third_party/stb_vorbis.c"

/* The whole of a 48 kHz stereo file as interleaved 16-bit samples, to be freed by the caller; NULL if it cannot. */
int16_t *
lm_vorbis_decode(unsigned char const *data, int len, size_t *frames)
{
    int error = 0;
    stb_vorbis *v = stb_vorbis_open_memory(data, len, &error, NULL);
    if (!v)
        return NULL;
    stb_vorbis_info info = stb_vorbis_get_info(v);
    size_t total = stb_vorbis_stream_length_in_samples(v), done = 0;
    int16_t *pcm = NULL;
    if (info.channels == 2 && info.sample_rate == 48000 && total > 0 && total < 48000u * 600)
        pcm = malloc(total * 4);
    while (pcm && done < total) {
        int got = stb_vorbis_get_samples_short_interleaved(v, 2, pcm + done * 2, (int)lm_min(4096, total - done) * 2);
        if (got <= 0)
            break;
        done += (size_t)got;
    }
    stb_vorbis_close(v);
    if (!done) {
        free(pcm);
        return NULL;
    }
    *frames = done;
    return pcm;
}
