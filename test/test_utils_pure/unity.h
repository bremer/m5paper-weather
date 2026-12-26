/*
 * Minimal Unity-compatible test framework for native (non-Arduino) tests.
 * Provides the subset of Unity macros used by this project's tests.
 */
#pragma once

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <string>

static int g_tests_run = 0;
static int g_tests_passed = 0;
static int g_tests_failed = 0;
static const char* g_current_test = "";

#define UNITY_BEGIN() (g_tests_run = 0, g_tests_passed = 0, g_tests_failed = 0, 0)
#define UNITY_END() (printf("\n%d Tests %d Failures %d Ignored\n", g_tests_run, g_tests_failed, 0), g_tests_failed == 0 ? 0 : 1)

#define RUN_TEST(fn) do { \
    g_current_test = #fn; \
    g_tests_run++; \
    printf("Running %s ... ", #fn); \
    fn(); \
} while(0)

#define UNITY_FAIL_MSG(msg) do { \
    printf("FAIL\n  %s:%d: %s (in %s)\n", __FILE__, __LINE__, msg, g_current_test); \
    g_tests_failed++; \
    return; \
} while(0)

#define TEST_ASSERT_EQUAL(expected, actual) do { \
    if ((expected) != (actual)) { \
        char buf[256]; \
        snprintf(buf, sizeof(buf), "Expected %ld but was %ld", (long)(expected), (long)(actual)); \
        UNITY_FAIL_MSG(buf); \
    } else { g_tests_passed++; printf("PASS\n"); } \
} while(0)

#define TEST_ASSERT_EQUAL_STRING(expected, actual) do { \
    if (std::string(expected) != std::string(actual)) { \
        char buf[512]; \
        snprintf(buf, sizeof(buf), "Expected \"%s\" but was \"%s\"", expected, std::string(actual).c_str()); \
        UNITY_FAIL_MSG(buf); \
    } else { g_tests_passed++; printf("PASS\n"); } \
} while(0)

#define TEST_ASSERT_FLOAT_WITHIN(delta, expected, actual) do { \
    if (fabsf((float)(expected) - (float)(actual)) > (float)(delta)) { \
        char buf[256]; \
        snprintf(buf, sizeof(buf), "Expected %f +/- %f but was %f", (double)(expected), (double)(delta), (double)(actual)); \
        UNITY_FAIL_MSG(buf); \
    } else { g_tests_passed++; printf("PASS\n"); } \
} while(0)

#define TEST_ASSERT_TRUE(cond) TEST_ASSERT_EQUAL(1, (cond) ? 1 : 0)
#define TEST_ASSERT_FALSE(cond) TEST_ASSERT_EQUAL(0, (cond) ? 1 : 0)
