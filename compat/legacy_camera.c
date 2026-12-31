// SPDX-License-Identifier: Apache-2.0

#include <fenv.h>
#include <signal.h>

#ifdef __arm__
// The ASUS kernel and these ARM32 camera blobs use 4 KiB pages.
unsigned int __page_size = 4096;
#endif

// GCC's AArch64 soft-float exception bits follow the ARM FPSR layout.
void __sfp_handle_exceptions(int flags) {
    int exceptions = 0;
    if (flags & 1) exceptions |= FE_INVALID;
    if (flags & 2) exceptions |= FE_DIVBYZERO;
    if (flags & 4) exceptions |= FE_OVERFLOW;
    if (flags & 8) exceptions |= FE_UNDERFLOW;
    if (flags & 16) exceptions |= FE_INEXACT;
    feraiseexcept(exceptions);
}

int __aeabi_idiv0(int value) {
    raise(SIGFPE);
    return value;
}
