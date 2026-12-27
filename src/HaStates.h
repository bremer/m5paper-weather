/*
   Copyright (C) 2026 Matthias Bremer

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
/**
  * @file HaStates.h
  *
  * Shared helper for a single GET /api/states request against Home Assistant.
  * Used by HaSolar and HaCar, which stay independent and removable on their own.
  */
#pragma once
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>
#include "Config.h"
#include "Logging.h"
#include "HaStatesPure.h"

/* Capacity of the filtered states array. Scales with the number of entities
   in Home Assistant; the filter keeps only the keys that are needed. */
static const size_t HA_STATES_DOC_SIZE = 128 * 1024;

/* One GET /api/states returning all states as a JSON array.
   Only the keys enabled in filter are deserialized, to bound memory usage. */
inline bool HaGetStatesJsonDoc(DynamicJsonDocument &doc, JsonDocument &filter)
{
   WiFiClient client;
   HTTPClient http;
   String     uri = "/api/states";

   String url = String(HOMEASSISTANT_SRV) + ":" + String(HOMEASSISTANT_PORT) + uri;
   LOG_HTTP_REQUEST(url);

   client.stop();

   http.begin(client, HOMEASSISTANT_SRV, HOMEASSISTANT_PORT, uri);
   http.addHeader("Authorization", "Bearer " + String(HOMEASSISTANT_API));
   http.addHeader("Content-Type", "application/json");
   int httpCode = http.GET();
   LOG_HTTP_RESPONSE_CODE(httpCode);

   LOG_HTTP_BYTES(http.getSize());

   if (httpCode != HTTP_CODE_OK) {
      LOG_HTTP_ERROR(uri, httpCode, http);
      client.stop();
      http.end();
      return false;
   } else {
      DeserializationError error = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));

      if (error) {
         LOG_JSON_ERROR(error, http.getString());
         return false;
      } else {
         return true;
      }
   }
}
