// SPDX-License-Identifier: Apache-2.0

#include <fenv.h>
#include <signal.h>

#include <gtest/gtest.h>

extern "C" void __sfp_handle_exceptions(int flags);
extern "C" int __aeabi_idiv0(int value);

TEST(LegacyCameraCompat, RaisesSoftFloatExceptions) {
    const int flags[] = {1, 2, 4, 8, 16};
    const int exceptions[] = {FE_INVALID, FE_DIVBYZERO, FE_OVERFLOW, FE_UNDERFLOW, FE_INEXACT};
    fenv_t saved;
    ASSERT_EQ(0, fegetenv(&saved));
    for (unsigned int i = 0; i < sizeof(flags) / sizeof(flags[0]); ++i) {
        ASSERT_EQ(0, feclearexcept(FE_ALL_EXCEPT));
        __sfp_handle_exceptions(flags[i]);
        EXPECT_NE(0, fetestexcept(exceptions[i]));
    }
    ASSERT_EQ(0, fesetenv(&saved));
}

TEST(LegacyCameraCompat, DivisionByZeroRaisesSignal) {
    EXPECT_EXIT(__aeabi_idiv0(0), ::testing::KilledBySignal(SIGFPE), "");
}
