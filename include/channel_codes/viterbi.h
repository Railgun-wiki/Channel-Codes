#ifndef CHANNEL_CODES_VITERBI_H
#define CHANNEL_CODES_VITERBI_H

#include "channel_codes/convolutional.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Both terminated decoders start and end at state zero. The input count must
 * equal cc_conv_encoded_size(information_count), with information_count > 0.
 * Write exactly information_count decoded bits, omitting the two tail bits.
 * On equal path metrics, prefer the lower predecessor state, then lower
 * input bit. Any traceback workspace is owned by the implementation.
 */

/* Read hard BPSK decisions and use Hamming distance as the branch metric. */
cc_status cc_viterbi_decode_hard(const cc_conv_trellis *trellis,
                                const cc_bit *decisions, size_t decision_count,
                                size_t information_count,
                                cc_bit *decoded, size_t decoded_capacity);

/*
 * Read finite real AWGN samples in codeword order, before hard decisions.
 * Minimize squared distance to the branch's BPSK symbols (0 = +1, 1 = -1).
 * Return CC_OUT_OF_RANGE if the metric cannot be represented.
 */
cc_status cc_viterbi_decode_soft(const cc_conv_trellis *trellis,
                                const double *samples, size_t sample_count,
                                size_t information_count,
                                cc_bit *decoded, size_t decoded_capacity);

#ifdef __cplusplus
}
#endif

#endif
