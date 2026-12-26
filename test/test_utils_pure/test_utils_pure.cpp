#include <unity.h>
#include "UtilsPure.h"

void test_toKmh_zero(void) {
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, toKmh(0.0f));
}

void test_toKmh_positive(void) {
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 36.0f, toKmh(10.0f));
}

void test_toKmh_negative(void) {
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -18.0f, toKmh(-5.0f));
}

void test_toKmh_decimal(void) {
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 5.4f, toKmh(1.5f));
}

void test_wifi_rssi_quality_very_weak(void) {
    TEST_ASSERT_EQUAL(0, WifiGetRssiAsQualityInt(-100));
    TEST_ASSERT_EQUAL(0, WifiGetRssiAsQualityInt(-101));
    TEST_ASSERT_EQUAL(0, WifiGetRssiAsQualityInt(-120));
}

void test_wifi_rssi_quality_weak(void) {
    TEST_ASSERT_EQUAL(2, WifiGetRssiAsQualityInt(-99));
    TEST_ASSERT_EQUAL(50, WifiGetRssiAsQualityInt(-75));
    TEST_ASSERT_EQUAL(98, WifiGetRssiAsQualityInt(-51));
}

void test_wifi_rssi_quality_strong(void) {
    TEST_ASSERT_EQUAL(100, WifiGetRssiAsQualityInt(-50));
    TEST_ASSERT_EQUAL(100, WifiGetRssiAsQualityInt(-30));
    TEST_ASSERT_EQUAL(100, WifiGetRssiAsQualityInt(0));
}

void test_wifi_rssi_quality_string(void) {
    TEST_ASSERT_EQUAL_STRING("0", WifiGetRssiAsQuality(-100).c_str());
    TEST_ASSERT_EQUAL_STRING("50", WifiGetRssiAsQuality(-75).c_str());
    TEST_ASSERT_EQUAL_STRING("100", WifiGetRssiAsQuality(-50).c_str());
}

void test_julian_date_known_date(void) {
    // 1 January 2000 -> function returns 2451546 (Julian date at 12h UT)
    TEST_ASSERT_EQUAL(2451546, JulianDate(1, 1, 2000));
}

void test_julian_date_epoch(void) {
    // 1 January 1970 -> function returns 2440589 (Julian date at 12h UT)
    TEST_ASSERT_EQUAL(2440589, JulianDate(1, 1, 1970));
}

void test_julian_date_leap_year(void) {
    // 29 February 2000 (leap year) -> function returns 2451605
    TEST_ASSERT_EQUAL(2451605, JulianDate(29, 2, 2000));
}

void test_julian_date_late_year(void) {
    // 31 December 1999 -> function returns 2451545
    TEST_ASSERT_EQUAL(2451545, JulianDate(31, 12, 1999));
}

void test_german_date_valid(void) {
    TEST_ASSERT_EQUAL_STRING("25.12.2024", GermanDate("2024-12-25").c_str());
}

void test_german_date_single_digit(void) {
    TEST_ASSERT_EQUAL_STRING("01.01.2025", GermanDate("2025-01-01").c_str());
}

void test_german_date_short_string(void) {
    TEST_ASSERT_EQUAL_STRING("abc", GermanDate("abc").c_str());
}

void test_german_date_empty(void) {
    TEST_ASSERT_EQUAL_STRING("", GermanDate("").c_str());
}

void test_german_date_from_timestamp_valid(void) {
    TEST_ASSERT_EQUAL_STRING("25.12.2024 14:30", GermanDateFromTimestamp("2024-12-25T14:30:00").c_str());
}

void test_german_date_from_timestamp_with_seconds(void) {
    TEST_ASSERT_EQUAL_STRING("01.06.2025 08:15", GermanDateFromTimestamp("2025-06-01T08:15:45+02:00").c_str());
}

void test_german_date_from_timestamp_short(void) {
    TEST_ASSERT_EQUAL_STRING("short", GermanDateFromTimestamp("short").c_str());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();

    RUN_TEST(test_toKmh_zero);
    RUN_TEST(test_toKmh_positive);
    RUN_TEST(test_toKmh_negative);
    RUN_TEST(test_toKmh_decimal);

    RUN_TEST(test_wifi_rssi_quality_very_weak);
    RUN_TEST(test_wifi_rssi_quality_weak);
    RUN_TEST(test_wifi_rssi_quality_strong);
    RUN_TEST(test_wifi_rssi_quality_string);

    RUN_TEST(test_julian_date_known_date);
    RUN_TEST(test_julian_date_epoch);
    RUN_TEST(test_julian_date_leap_year);
    RUN_TEST(test_julian_date_late_year);

    RUN_TEST(test_german_date_valid);
    RUN_TEST(test_german_date_single_digit);
    RUN_TEST(test_german_date_short_string);
    RUN_TEST(test_german_date_empty);

    RUN_TEST(test_german_date_from_timestamp_valid);
    RUN_TEST(test_german_date_from_timestamp_with_seconds);
    RUN_TEST(test_german_date_from_timestamp_short);

    return UNITY_END();
}
