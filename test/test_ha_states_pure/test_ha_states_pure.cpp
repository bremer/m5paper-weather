#include <unity.h>
#include <ArduinoJson.h>
#include "HaStatesPure.h"

// Sample /api/states response (array of state objects), as delivered by HA.
static const char *STATES_JSON = R"([
  {"entity_id":"device_tracker.outdoor_id_3_standort","state":"not_home","attributes":{"tracking_type":"position","in_zones":[],"source_type":"gps","latitude":53.178549,"longitude":8.690073,"gps_accuracy":0,"friendly_name":"ID.3 Standort"}},
  {"entity_id":"sensor.outdoor_id_3_soc","state":"36.0","attributes":{"state_class":"measurement","unit_of_measurement":"%","device_class":"battery","friendly_name":"ID.3 SoC"}},
  {"entity_id":"sensor.outdoor_id_3_leistung","state":"-10500.0","attributes":{"state_class":"measurement","unit_of_measurement":"W","device_class":"power","friendly_name":"ID.3 Leistung"}},
  {"entity_id":"sensor.outdoor_id_3_reichweite","state":"92.0","attributes":{"state_class":"measurement","unit_of_measurement":"km","device_class":"distance","friendly_name":"ID.3 Reichweite"}},
  {"entity_id":"sensor.outdoor_id_3_zustand_des_ladevorgangs","state":"not_charging","attributes":{"options":["charging_ac","charging_dc","charging_unknown","not_charging","plugged_in"],"device_class":"enum","friendly_name":"ID.3 Zustand des Ladevorgangs"}},
  {"entity_id":"automation.id_3_battery_low","state":"on","attributes":{"id":"1798027846365","last_triggered":null,"mode":"single","current":0,"friendly_name":"ID.3 Battery low"}},
  {"entity_id":"sensor.solar_leistung_statistik","state":"1234","attributes":{"unit_of_measurement":"W","friendly_name":"Solar Leistung Statistik"}}
])";

static void buildCarFilter(JsonDocument &filter) {
    JsonObject f = HaStatesArrayFilter(filter);
    f["entity_id"] = true;
    f["state"] = true;
    f["attributes"]["unit_of_measurement"] = true;
    f["attributes"]["latitude"] = true;
    f["attributes"]["longitude"] = true;
    f["attributes"]["gps_accuracy"] = true;
}

void test_array_filter_keeps_all_elements(void) {
    DynamicJsonDocument doc(8 * 1024);
    StaticJsonDocument<256> filter;
    buildCarFilter(filter);

    DeserializationError err = deserializeJson(doc, STATES_JSON, DeserializationOption::Filter(filter));

    TEST_ASSERT_EQUAL(0, (int)err.code());
    TEST_ASSERT_TRUE(doc.is<JsonArray>());
    TEST_ASSERT_EQUAL(7, doc.as<JsonArray>().size());
}

void test_array_filter_drops_unlisted_keys(void) {
    DynamicJsonDocument doc(8 * 1024);
    StaticJsonDocument<256> filter;
    buildCarFilter(filter);

    deserializeJson(doc, STATES_JSON, DeserializationOption::Filter(filter));

    JsonObject soc = HaFindEntity(doc, "sensor.outdoor_id_3_soc");
    TEST_ASSERT_FALSE(soc.isNull());
    // listed keys kept
    TEST_ASSERT_EQUAL_STRING("%", soc["attributes"]["unit_of_measurement"].as<const char *>());
    // unlisted keys dropped
    TEST_ASSERT_TRUE(soc["attributes"]["device_class"].isNull());
    TEST_ASSERT_TRUE(soc["attributes"]["friendly_name"].isNull());
    TEST_ASSERT_TRUE(soc["last_changed"].isNull());
}

void test_find_entity_soc(void) {
    DynamicJsonDocument doc(8 * 1024);
    StaticJsonDocument<256> filter;
    buildCarFilter(filter);
    deserializeJson(doc, STATES_JSON, DeserializationOption::Filter(filter));

    JsonObject root = HaFindEntity(doc, "sensor.outdoor_id_3_soc");
    TEST_ASSERT_FALSE(root.isNull());
    TEST_ASSERT_EQUAL_STRING("36.0", root["state"].as<const char *>());
    TEST_ASSERT_EQUAL_STRING("%", root["attributes"]["unit_of_measurement"].as<const char *>());
}

void test_find_entity_location_attributes(void) {
    DynamicJsonDocument doc(8 * 1024);
    StaticJsonDocument<256> filter;
    buildCarFilter(filter);
    deserializeJson(doc, STATES_JSON, DeserializationOption::Filter(filter));

    JsonObject root = HaFindEntity(doc, "device_tracker.outdoor_id_3_standort");
    TEST_ASSERT_FALSE(root.isNull());
    TEST_ASSERT_EQUAL_STRING("not_home", root["state"].as<const char *>());
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 53.178549f, root["attributes"]["latitude"].as<float>());
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 8.690073f, root["attributes"]["longitude"].as<float>());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, root["attributes"]["gps_accuracy"].as<float>());
}

void test_find_entity_missing_returns_null(void) {
    DynamicJsonDocument doc(8 * 1024);
    StaticJsonDocument<256> filter;
    buildCarFilter(filter);
    deserializeJson(doc, STATES_JSON, DeserializationOption::Filter(filter));

    JsonObject root = HaFindEntity(doc, "sensor.does_not_exist");
    TEST_ASSERT_TRUE(root.isNull());
}

void test_find_entity_in_unfiltered_doc(void) {
    DynamicJsonDocument doc(8 * 1024);
    DeserializationError err = deserializeJson(doc, STATES_JSON);
    TEST_ASSERT_EQUAL(0, (int)err.code());

    JsonObject root = HaFindEntity(doc, "automation.id_3_battery_low");
    TEST_ASSERT_FALSE(root.isNull());
    TEST_ASSERT_EQUAL_STRING("on", root["state"].as<const char *>());
}

// The combined filter used by the single shared /api/states request in
// main.cpp: keeps entity_id/state/unit_of_measurement and the car location
// GPS attributes, drops everything else.
void test_combined_states_filter(void) {
    DynamicJsonDocument doc(8 * 1024);
    StaticJsonDocument<256> filter;
    HaBuildStatesFilter(filter);

    DeserializationError err = deserializeJson(doc, STATES_JSON, DeserializationOption::Filter(filter));

    TEST_ASSERT_EQUAL(0, (int)err.code());
    TEST_ASSERT_EQUAL(7, doc.as<JsonArray>().size());

    JsonObject soc = HaFindEntity(doc, "sensor.outdoor_id_3_soc");
    TEST_ASSERT_FALSE(soc.isNull());
    TEST_ASSERT_EQUAL_STRING("%", soc["attributes"]["unit_of_measurement"].as<const char *>());
    TEST_ASSERT_TRUE(soc["attributes"]["device_class"].isNull());

    JsonObject loc = HaFindEntity(doc, "device_tracker.outdoor_id_3_standort");
    TEST_ASSERT_FALSE(loc.isNull());
    TEST_ASSERT_EQUAL_STRING("not_home", loc["state"].as<const char *>());
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 53.178549f, loc["attributes"]["latitude"].as<float>());
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 8.690073f, loc["attributes"]["longitude"].as<float>());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, loc["attributes"]["gps_accuracy"].as<float>());
}

// Regression guard: an OBJECT filter on a root array silently drops all
// elements in ArduinoJson 6.17 (err stays Ok) - this was the original bug.
void test_object_filter_on_root_array_drops_everything(void) {
    DynamicJsonDocument doc(8 * 1024);
    StaticJsonDocument<256> filter;
    filter["entity_id"] = true;
    filter["state"] = true;

    DeserializationError err = deserializeJson(doc, STATES_JSON, DeserializationOption::Filter(filter));

    TEST_ASSERT_EQUAL(0, (int)err.code());
    TEST_ASSERT_EQUAL(0, doc.as<JsonArray>().size());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();

    RUN_TEST(test_array_filter_keeps_all_elements);
    RUN_TEST(test_array_filter_drops_unlisted_keys);
    RUN_TEST(test_find_entity_soc);
    RUN_TEST(test_find_entity_location_attributes);
    RUN_TEST(test_find_entity_missing_returns_null);
    RUN_TEST(test_find_entity_in_unfiltered_doc);
    RUN_TEST(test_combined_states_filter);
    RUN_TEST(test_object_filter_on_root_array_drops_everything);

    return UNITY_END();
}
