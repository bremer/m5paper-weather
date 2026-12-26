#include <unity.h>
#include "LeagueData.h"

void test_league_data_default_constructor(void) {
    LeagueData data;
    TEST_ASSERT_EQUAL_STRING("", data.leagueNextTeam1.c_str());
    TEST_ASSERT_EQUAL_STRING("", data.leagueNextTeam2.c_str());
    TEST_ASSERT_EQUAL_STRING("", data.leagueNextTime.c_str());
    TEST_ASSERT_EQUAL_STRING("", data.leagueSpieltag.c_str());
}

void test_league_data_set_values(void) {
    LeagueData data;
    data.leagueNextTeam1 = "SV Werder Bremen";
    data.leagueNextTeam2 = "FC Bayern München";
    data.leagueNextTime = "2025-08-15T20:30:00";
    data.leagueSpieltag = "1. Spieltag";

    TEST_ASSERT_EQUAL_STRING("SV Werder Bremen", data.leagueNextTeam1.c_str());
    TEST_ASSERT_EQUAL_STRING("FC Bayern München", data.leagueNextTeam2.c_str());
    TEST_ASSERT_EQUAL_STRING("2025-08-15T20:30:00", data.leagueNextTime.c_str());
    TEST_ASSERT_EQUAL_STRING("1. Spieltag", data.leagueSpieltag.c_str());
}

void test_league_data_reset_values(void) {
    LeagueData data;
    data.leagueNextTeam1 = "Team A";
    data.leagueNextTeam1 = "";
    TEST_ASSERT_EQUAL_STRING("", data.leagueNextTeam1.c_str());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();

    RUN_TEST(test_league_data_default_constructor);
    RUN_TEST(test_league_data_set_values);
    RUN_TEST(test_league_data_reset_values);

    return UNITY_END();
}
