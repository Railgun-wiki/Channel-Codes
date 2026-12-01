#ifndef CHANNEL_CODES_CONVOLUTIONAL_H
#define CHANNEL_CODES_CONVOLUTIONAL_H

#include "channel_codes/common.h"

enum {
    CC_CONV_STATE_COUNT = 4,
    CC_CONV_INPUT_COUNT = 2,
    CC_CONV_TAIL_BITS = 2,
    CC_CONV_BITS_PER_STEP = 2,
    CC_CONV_ZERO_STATE = 0
};

typedef struct cc_conv_transition {
    uint8_t next_state;
    cc_bit output[CC_CONV_BITS_PER_STEP];
} cc_conv_transition;

/* Indexed by [current_state][input_bit]. Pass an initialized table by pointer. */
typedef struct cc_conv_trellis {
    cc_conv_transition branches[CC_CONV_STATE_COUNT][CC_CONV_INPUT_COUNT];
} cc_conv_trellis;

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Initialize the rate-1/2, K=3, (7,5) octal trellis. A state encodes the two
 * most recent inputs as 2*m1 + m2. From that state, input u moves to 2*u + m1
 * and emits {u ^ m1 ^ m2, u ^ m2}.
 */
cc_status cc_conv_init_trellis(cc_conv_trellis *trellis);

/* For information_count > 0, return 2 * (information_count + 2) via coded_count. */
cc_status cc_conv_encoded_size(size_t information_count, size_t *coded_count);

/*
 * Encode information_count > 0 information bits. Start at state zero,
 * append two zero inputs internally, and write exactly the encoded size.
 * Each consecutive pair is emitted in the trellis output order.
 */
cc_status cc_conv_encode(const cc_conv_trellis *trellis,
                        const cc_bit *information, size_t information_count,
                        cc_bit *coded, size_t coded_capacity);

#ifdef __cplusplus
}
#endif

#endif
