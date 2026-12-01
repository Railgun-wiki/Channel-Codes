#include "channel_codes/channel.h"

extern "C" cc_status cc_bpsk_modulate(const cc_bit *, size_t, double *, size_t)
{
    return CC_NOT_IMPLEMENTED;
}

extern "C" cc_status cc_bpsk_hard_decide(const double *, size_t, cc_bit *, size_t)
{
    return CC_NOT_IMPLEMENTED;
}

extern "C" cc_status cc_awgn_rng_create(uint64_t, cc_awgn_rng **rng)
{
    if (rng != nullptr) {
        *rng = nullptr;
    }
    return CC_NOT_IMPLEMENTED;
}

extern "C" void cc_awgn_rng_destroy(cc_awgn_rng *)
{
}

extern "C" cc_status cc_awgn_add(
    cc_awgn_rng *, const double *, size_t, double, double *, size_t)
{
    return CC_NOT_IMPLEMENTED;
}
