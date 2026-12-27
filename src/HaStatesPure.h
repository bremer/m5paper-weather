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
  * @file HaStatesPure.h
  *
  * Pure helpers for the /api/states array response, without Arduino
  * dependencies except ArduinoJson, suitable for native unit testing.
  */
#pragma once
#include <ArduinoJson.h>
#include <cstring>

/* Build a deserialization filter for the /api/states response.
   The response root is a JSON array, so the filter must be an array whose
   single object applies to every state element. An object filter would
   silently drop all array elements (ArduinoJson 6.17). */
inline JsonObject HaStatesArrayFilter(JsonDocument &filter)
{
   return filter.to<JsonArray>().createNestedObject();
}

/* Combined deserialization filter for the one shared /api/states request:
   keeps only the keys needed by HaSolar and HaCar (incl. the car location
   GPS attributes). */
inline void HaBuildStatesFilter(JsonDocument &filter)
{
   JsonObject f = HaStatesArrayFilter(filter);
   f["entity_id"] = true;
   f["state"] = true;
   f["attributes"]["unit_of_measurement"] = true;
   f["attributes"]["latitude"] = true;
   f["attributes"]["longitude"] = true;
   f["attributes"]["gps_accuracy"] = true;
}

/* Find one state object inside the states array by its entity_id. */
inline JsonObject HaFindEntity(JsonDocument &doc, const char *entityId)
{
   for (JsonObject elem : doc.as<JsonArray>()) {
      const char *id = elem["entity_id"].as<const char *>();
      if (id != nullptr && strcmp(id, entityId) == 0) {
         return elem;
      }
   }
   return JsonObject();
}
