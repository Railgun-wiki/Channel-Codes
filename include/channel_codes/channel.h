#ifndef CHANNEL_CODES_CHANNEL_H
#define CHANNEL_CODES_CHANNEL_H

#include "channel_codes/common.h"

typedef struct cc_awgn_rng cc_awgn_rng;

#ifdef __cplusplus
extern "C" {
#endif

/* Write one real symbol per bit, mapping 0 to +1 and 1 to -1. bit_count > 0. */
cc_status cc_bpsk_modulate(const cc_bit *bits, size_t bit_count,
                          double *symbols, size_t symbol_capacity);

/*
 * Write one decision per finite sample. sample_count > 0.
 * Positive maps to 0, zero or less to 1.
 */
cc_status cc_bpsk_hard_decide(const double *samples, size_t sample_count,
                             cc_bit *decisions, size_t decision_capacity);

/*
 * The channel implementation owns the RNG allocation. On failure, *rng
 * is set to NULL if the out pointer is valid. A seed and call sequence
 * reproduce a noise stream within the same implementation and build.
 */
cc_status cc_awgn_rng_create(uint64_t seed, cc_awgn_rng **rng);

/* Release a handle returned by create. Accepts NULL. */
void cc_awgn_rng_destroy(cc_awgn_rng *rng);

/*
 * Write one sample per finite input symbol. symbol_count > 0. A finite
 * noise_stddev >= 0 specifies the standard deviation of real noise.
 * Zero copies the symbols without advancing the RNG. A valid handle is
 * required, with exclusive access during each call. After a failed call,
 * callers may recreate the handle from the original seed and replay if needed.
 */
cc_status cc_awgn_add(cc_awgn_rng *rng,
                     const double *symbols, size_t symbol_count,
                     double noise_stddev, double *samples, size_t sample_capacity);

#ifdef __cplusplus
}
#endif

#endif
