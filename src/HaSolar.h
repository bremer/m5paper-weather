/*
   Copyright (C) 2021 SFini, mbremer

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
  * @file HaSolar.h
  *
  * Class for reading solor power from Homeassistant.
  * One GET /api/states, the solar entities are picked out of the states array.
  */
#pragma once
#include <ArduinoJson.h>
#include "Config.h"
#include "Logging.h"
#include "HaStates.h"
#include "Data.h"

class HaSolar
{
public:
   bool   success;                        // success of request

public:
   HaSolar()
   {
      Clear();
   }

   /* Clear the internal data. */
   void Clear()
   {
      success = false;
   }

   /* Fill the solar data from the shared /api/states document
      (fetched once per wakeup in main.cpp). */
   bool GetSolar(MyData &myData, JsonDocument &doc)
   {
      bool currentOk = false;
      bool todayOk = false;

      JsonObject root = HaFindEntity(doc, HA_SOLAR_ENTITY_CURRENT);
      if (!root.isNull())
      {
         myData.solar_current_power = root["state"].as<int>();
         myData.solar_current_unit = root["attributes"]["unit_of_measurement"].as<String>();
         currentOk = true;
      }

      root = HaFindEntity(doc, HA_SOLAR_ENTITY_TODAY);
      if (!root.isNull())
      {
         myData.solar_today_production = root["state"].as<float>();
         myData.solar_today_unit = root["attributes"]["unit_of_measurement"].as<String>();
         todayOk = true;
      }

      LOG_HA_FOUND("solar", (currentOk ? 1 : 0) + (todayOk ? 1 : 0));

      myData.solar_success = (currentOk && todayOk);
      success = myData.solar_success;
      return myData.solar_success;
   }
};
