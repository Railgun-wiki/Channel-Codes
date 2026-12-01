#ifndef CHANNEL_CODES_COMMON_H
#define CHANNEL_CODES_COMMON_H

#include <stddef.h>
#include <stdint.h>

/* One byte per bit. The only valid values are 0 and 1. */
typedef uint8_t cc_bit;
typedef int32_t cc_status;

enum {
    CC_OK = 0,
    CC_INVALID_ARGUMENT = 1,
    CC_BUFFER_TOO_SMALL = 2,
    CC_OUT_OF_RANGE = 3,
    CC_ALLOCATION_FAILED = 4,
    CC_NOT_IMPLEMENTED = 5
};

/*
 * Public calls use the platform C ABI. Lengths and capacities count elements.
 * Unless otherwise documented, pointers must be non-null and valid for the
 * documented access.
 * Inputs and outputs must not overlap. The caller retains ownership of all
 * buffers. On error, callers must discard output contents unless a function
 * explicitly gives a stronger guarantee.
 *
 * CC_INVALID_ARGUMENT covers invalid values and inconsistent input lengths.
 * CC_BUFFER_TOO_SMALL covers insufficient output capacity.
 * CC_OUT_OF_RANGE covers arithmetic overflow or unrepresentable results.
 * CC_NOT_IMPLEMENTED identifies a scaffold entry point with no algorithm.
 */

#endif
