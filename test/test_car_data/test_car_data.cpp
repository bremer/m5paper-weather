#include <unity.h>
#include "CarData.h"

void test_ha_state_is_on(void) {
    TEST_ASSERT_TRUE(haStateIsOn("on"));
    TEST_ASSERT_FALSE(haStateIsOn("off"));
    TEST_ASSERT_FALSE(haStateIsOn(""));
    TEST_ASSERT_FALSE(haStateIsOn("ON"));
}

void test_ha_state_is_valid(void) {
    TEST_ASSERT_TRUE(haStateIsValid("36.0"));
    TEST_ASSERT_TRUE(haStateIsValid("not_charging"));
    TEST_ASSERT_TRUE(haStateIsValid("home"));
    TEST_ASSERT_FALSE(haStateIsValid("unknown"));
    TEST_ASSERT_FALSE(haStateIsValid("unavailable"));
    TEST_ASSERT_FALSE(haStateIsValid(""));
}

void test_ha_state_starts_with(void) {
    TEST_ASSERT_TRUE(haStateStartsWith("charging_ac", "charging"));
    TEST_ASSERT_TRUE(haStateStartsWith("charging_dc", "charging"));
    TEST_ASSERT_TRUE(haStateStartsWith("charging_unknown", "charging"));
    TEST_ASSERT_FALSE(haStateStartsWith("not_charging", "charging"));
    TEST_ASSERT_FALSE(haStateStartsWith("plugged_in", "charging"));
    TEST_ASSERT_FALSE(haStateStartsWith("", "charging"));
}

void test_ha_state_to_float(void) {
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 36.0f, haStateToFloat("36.0"));
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 92.0f, haStateToFloat("92.0"));
    TEST_ASSERT_FLOAT_WITHIN(0.001f, -10500.0f, haStateToFloat("-10500.0"));
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, haStateToFloat("unavailable"));
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, haStateToFloat(""));
}

void test_car_data_default_constructor(void) {
    CarData car;
    TEST_ASSERT_FALSE(car.success);
    TEST_ASSERT_FALSE(car.batteryLow);
    TEST_ASSERT_EQUAL_STRING("", car.chargingState.c_str());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, car.soc);
    TEST_ASSERT_EQUAL_STRING("", car.socUnit.c_str());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, car.range);
    TEST_ASSERT_EQUAL_STRING("", car.rangeUnit.c_str());
    TEST_ASSERT_EQUAL_STRING("", car.locationState.c_str());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, car.latitude);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, car.longitude);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, car.gpsAccuracy);
}

void test_car_data_clear_resets_values(void) {
    CarData car;
    car.success = true;
    car.batteryLow = true;
    car.chargingState = "charging_ac";
    car.soc = 36.0f;
    car.locationState = "not_home";
    car.Clear();
    TEST_ASSERT_FALSE(car.success);
    TEST_ASSERT_FALSE(car.batteryLow);
    TEST_ASSERT_EQUAL_STRING("", car.chargingState.c_str());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, car.soc);
    TEST_ASSERT_EQUAL_STRING("", car.locationState.c_str());
}

void test_car_data_is_charging(void) {
    CarData car;
    car.chargingState = "charging_ac";
    TEST_ASSERT_TRUE(car.isCharging());
    TEST_ASSERT_FALSE(car.isPluggedIn());
    car.chargingState = "charging_dc";
    TEST_ASSERT_TRUE(car.isCharging());
    car.chargingState = "charging_unknown";
    TEST_ASSERT_TRUE(car.isCharging());
    car.chargingState = "not_charging";
    TEST_ASSERT_FALSE(car.isCharging());
    car.chargingState = "plugged_in";
    TEST_ASSERT_FALSE(car.isCharging());
    TEST_ASSERT_TRUE(car.isPluggedIn());
}

void test_car_data_is_home(void) {
    CarData car;
    car.locationState = "home";
    TEST_ASSERT_TRUE(car.isHome());
    car.locationState = "not_home";
    TEST_ASSERT_FALSE(car.isHome());
    car.locationState = "Arbeit";
    TEST_ASSERT_FALSE(car.isHome());
}

void test_ha_charging_state_short(void) {
    TEST_ASSERT_EQUAL_STRING("AC", haChargingStateShort("charging_ac").c_str());
    TEST_ASSERT_EQUAL_STRING("DC", haChargingStateShort("charging_dc").c_str());
    TEST_ASSERT_EQUAL_STRING("?", haChargingStateShort("charging_unknown").c_str());
    TEST_ASSERT_EQUAL_STRING("Stecker", haChargingStateShort("plugged_in").c_str());
    TEST_ASSERT_EQUAL_STRING("Aus", haChargingStateShort("not_charging").c_str());
    TEST_ASSERT_EQUAL_STRING("Aus", haChargingStateShort("").c_str());
    TEST_ASSERT_EQUAL_STRING("Aus", haChargingStateShort("unavailable").c_str());
}

void test_car_battery_level(void) {
    TEST_ASSERT_EQUAL(0, carBatteryLevel(0.0f));
    TEST_ASSERT_EQUAL(0, carBatteryLevel(24.9f));
    TEST_ASSERT_EQUAL(1, carBatteryLevel(25.0f));
    TEST_ASSERT_EQUAL(1, carBatteryLevel(50.0f));
    TEST_ASSERT_EQUAL(1, carBatteryLevel(75.0f));
    TEST_ASSERT_EQUAL(2, carBatteryLevel(75.1f));
    TEST_ASSERT_EQUAL(2, carBatteryLevel(100.0f));
}

void test_car_battery_icon(void) {
    // charging wins over the SoC level
    TEST_ASSERT_EQUAL(3, carBatteryIcon(10.0f, true));
    TEST_ASSERT_EQUAL(3, carBatteryIcon(50.0f, true));
    TEST_ASSERT_EQUAL(3, carBatteryIcon(100.0f, true));
    // not charging: level by SoC
    TEST_ASSERT_EQUAL(0, carBatteryIcon(10.0f, false));
    TEST_ASSERT_EQUAL(1, carBatteryIcon(50.0f, false));
    TEST_ASSERT_EQUAL(2, carBatteryIcon(90.0f, false));
}

int main(int argc, char **argv) {
    UNITY_BEGIN();

    RUN_TEST(test_ha_state_is_on);
    RUN_TEST(test_ha_state_is_valid);
    RUN_TEST(test_ha_state_starts_with);
    RUN_TEST(test_ha_state_to_float);
    RUN_TEST(test_ha_charging_state_short);
    RUN_TEST(test_car_battery_level);
    RUN_TEST(test_car_battery_icon);
    RUN_TEST(test_car_data_default_constructor);
    RUN_TEST(test_car_data_clear_resets_values);
    RUN_TEST(test_car_data_is_charging);
    RUN_TEST(test_car_data_is_home);

    return UNITY_END();
}
