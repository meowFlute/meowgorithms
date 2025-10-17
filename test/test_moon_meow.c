#ifdef TEST

#include "unity.h"

#include "meowgorithms.h"

TEST_SOURCE_FILE("moon_meow.c")

#include <time.h>

#define ACCEPTABLE_DELTA 0.01F

void setUp(void)
{
}

void tearDown(void)
{
}

/* All times are 5.0 hours west of Greenwich
 * this is the US eastern time zone */
void test_get_moon_illumination_many_times(void)
{
    /* Arrange */
    /* this struct type is part of the standard c library and comes from time.h
     */
    struct tm test_time_midnight_01Jan2025;
    struct tm test_time_midnight_11Jul2025;
    struct tm test_time_midnight_20Dec2025;
    struct tm test_time_midnight_16Aug2025;
    struct tm test_time_midnight_31Dec2025;
    struct tm test_time_midnight_29Feb2024;
    struct tm test_time_midnight_01Jan1900;
    struct tm test_time_midnight_08Sep1990;
    struct tm test_time_midnight_22Jun1989;
    struct tm test_time_midnight_21Jul2017;
    struct tm test_time_midnight_21Apr2020;
    struct tm test_time_midnight_01Jun2022;
    struct tm test_time_noon_11Jul2025;

    float actual_result_midnight_01Jan2025;
    float actual_result_midnight_11Jul2025;
    float actual_result_midnight_20Dec2025;
    float actual_result_midnight_16Aug2025;
    float actual_result_midnight_31Dec2025;
    float actual_result_midnight_29Feb2024;
    float actual_result_midnight_01Jan1900;
    float actual_result_midnight_08Sep1990;
    float actual_result_midnight_22Jun1989;
    float actual_result_midnight_21Jul2017;
    float actual_result_midnight_21Apr2020;
    float actual_result_midnight_01Jun2022;
    float actual_result_noon_11Jul2025;

    float expected_result_midnight_01Jan2025 = 0.02F;
    float expected_result_midnight_11Jul2025 = 1.0F;
    float expected_result_midnight_20Dec2025 = 0.00F;
    float expected_result_midnight_16Aug2025 = 0.50F;
    float expected_result_midnight_31Dec2025 = 0.85F;
    float expected_result_midnight_29Feb2024 = 0.82F;
    float expected_result_midnight_01Jan1900 = 0.00F;
    float expected_result_midnight_08Sep1990 = 0.88F;
    float expected_result_midnight_22Jun1989 = 0.90F;
    float expected_result_midnight_21Jul2017 = 0.07F;
    float expected_result_midnight_21Apr2020 = 0.03F;
    float expected_result_midnight_01Jun2022 = 0.03F;
    float expected_result_noon_11Jul2025 = 0.99F;

    strptime("2025-01-01 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_01Jan2025);
    strptime("2025-07-11 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_11Jul2025);
    strptime("2025-12-20 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_20Dec2025);
    strptime("2025-08-16 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_16Aug2025);
    strptime("2025-12-31 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_31Dec2025);
    strptime("2024-02-29 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_29Feb2024);
    strptime("1900-01-01 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_01Jan1900);
    strptime("1990-09-08 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_08Sep1990);
    strptime("1989-06-22 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_22Jun1989);
    strptime("2017-07-21 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_21Jul2017);
    strptime("2020-04-21 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_21Apr2020);
    strptime("2022-06-01 00:00:00", "%Y-%m-%d %H:%M:%S", &test_time_midnight_01Jun2022);
    strptime("2025-07-11 12:00:00", "%Y-%m-%d %H:%M:%S", &test_time_noon_11Jul2025);

    /* Act */
    actual_result_midnight_01Jan2025 = meow_get_moon_illumination(test_time_midnight_01Jan2025);
    actual_result_midnight_11Jul2025 = meow_get_moon_illumination(test_time_midnight_11Jul2025);
    actual_result_midnight_20Dec2025 = meow_get_moon_illumination(test_time_midnight_20Dec2025);
    actual_result_midnight_16Aug2025 = meow_get_moon_illumination(test_time_midnight_16Aug2025);
    actual_result_midnight_31Dec2025 = meow_get_moon_illumination(test_time_midnight_31Dec2025);
    actual_result_midnight_29Feb2024 = meow_get_moon_illumination(test_time_midnight_29Feb2024);
    actual_result_midnight_01Jan1900 = meow_get_moon_illumination(test_time_midnight_01Jan1900);
    actual_result_midnight_08Sep1990 = meow_get_moon_illumination(test_time_midnight_08Sep1990);
    actual_result_midnight_22Jun1989 = meow_get_moon_illumination(test_time_midnight_22Jun1989);
    actual_result_midnight_21Jul2017 = meow_get_moon_illumination(test_time_midnight_21Jul2017);
    actual_result_midnight_21Apr2020 = meow_get_moon_illumination(test_time_midnight_21Apr2020);
    actual_result_midnight_01Jun2022 = meow_get_moon_illumination(test_time_midnight_01Jun2022);
    actual_result_noon_11Jul2025 = meow_get_moon_illumination(test_time_noon_11Jul2025);

    /* Assert */
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_01Jan2025, actual_result_midnight_01Jan2025);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_11Jul2025, actual_result_midnight_11Jul2025);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_20Dec2025, actual_result_midnight_20Dec2025);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_16Aug2025, actual_result_midnight_16Aug2025);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_31Dec2025, actual_result_midnight_31Dec2025);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_29Feb2024, actual_result_midnight_29Feb2024);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_01Jan1900, actual_result_midnight_01Jan1900);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_08Sep1990, actual_result_midnight_08Sep1990);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_22Jun1989, actual_result_midnight_22Jun1989);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_21Jul2017, actual_result_midnight_21Jul2017);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_21Apr2020, actual_result_midnight_21Apr2020);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_midnight_01Jun2022, actual_result_midnight_01Jun2022);
    TEST_ASSERT_FLOAT_WITHIN(ACCEPTABLE_DELTA, expected_result_noon_11Jul2025, actual_result_noon_11Jul2025);
}

#endif // TEST
