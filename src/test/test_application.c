#include "application.h"
#include "test_files/mocks/mock_embedded.h"
#include "test_files/mocks/unity.h"

/// @brief Initial velocity and RPM must be 0.
void test_start_engine(void) {
    start_engine();
    TEST_ASSERT_EQUAL_FLOAT(0, get_vel());
    TEST_ASSERT_EQUAL_UINT16(0, get_rpm());
}

/// @brief Velocity at gear N with a gas of 0.5 must be 0, while RPM must be 3000.
void test_compute_gas(void) {
    start_engine();
    float_t gas = 0.5f;
    compute_car(gas, 0.0, 0.01f);
    TEST_ASSERT_EQUAL_FLOAT(0, get_vel());
    TEST_ASSERT_EQUAL_UINT16(MIN_RPM + (MAX_RPM - MIN_RPM) * gas, get_rpm());
}

/// @brief Upshifting after start must return gear 1.
void test_upshift(void) {
    start_engine();
    TEST_ASSERT_EQUAL_INT8(1, upshift());
}

/// @brief Downshifting after start must return gear R.
void test_downshift(void) {
    start_engine();
    TEST_ASSERT_EQUAL_INT8(-1, downshift());
}

/// @brief Constantly upshifting must return gear 6 (the maximum).
void test_upshift_limit(void) {
    start_engine();
    int i;
    for (i = 0; i < 10; i++) {
        upshift();
    }
    TEST_ASSERT_EQUAL_INT8(get_max_gear_idx(), upshift());
}

/// @brief Constantly downshifting must return gear R (the minimum).
void test_downshift_limit(void) {
    start_engine();
    int i;
    for (i = 0; i < 10; i++) {
        downshift();
    }
    TEST_ASSERT_EQUAL_INT8(-1, downshift());
}
