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
  * @file HaCar.h
  *
  * Class for reading VW ID.3 data from Homeassistant.
  * One GET /api/states, the car entities are picked out of the states array.
  */
#pragma once
#include <ArduinoJson.h>
#include "Config.h"
#include "Logging.h"
#include "HaStates.h"
#include "CarData.h"
#include "Data.h"

class HaCar
{
public:
   bool   success;                        // success of request

protected:
   void FillBatteryLow(CarData &car, const JsonObject &root)
   {
      car.batteryLow = haStateIsOn(root["state"].as<String>());
   }

   void FillChargingState(CarData &car, const JsonObject &root)
   {
      car.chargingState = root["state"].as<String>();
   }

   void FillRange(CarData &car, const JsonObject &root)
   {
      car.range     = haStateToFloat(root["state"].as<String>());
      car.rangeUnit = root["attributes"]["unit_of_measurement"].as<String>();
   }

   void FillSoc(CarData &car, const JsonObject &root)
   {
      car.soc     = haStateToFloat(root["state"].as<String>());
      car.socUnit = root["attributes"]["unit_of_measurement"].as<String>();
   }

   void FillLocation(CarData &car, const JsonObject &root)
   {
      car.locationState = root["state"].as<String>();
      car.latitude      = root["attributes"]["latitude"].as<float>();
      car.longitude     = root["attributes"]["longitude"].as<float>();
      car.gpsAccuracy   = root["attributes"]["gps_accuracy"].as<float>();
   }

   /* Keep only the keys we need from every state object to bound memory. */
   static void BuildFilter(JsonDocument &filter)
   {
      JsonObject f = HaStatesArrayFilter(filter);
      f["entity_id"] = true;
      f["state"] = true;
      f["attributes"]["unit_of_measurement"] = true;
      f["attributes"]["latitude"] = true;
      f["attributes"]["longitude"] = true;
      f["attributes"]["gps_accuracy"] = true;
   }

public:
   HaCar()
   {
      Clear();
   }

   /* Clear the internal data. */
   void Clear()
   {
      success = false;
   }

   /* One request, then fill the car data from the matching entities.
      Partial success counts: success is true when at least one of the
      car entities was delivered. */
   bool GetCar(MyData &myData)
   {
      CarData &car = myData.car;
      car.Clear();

      DynamicJsonDocument doc(HA_STATES_DOC_SIZE);
      StaticJsonDocument<256> filter;
      BuildFilter(filter);

      if (!HaGetStatesJsonDoc(doc, filter)) {
         car.success = false;
         success = false;
         return false;
      }

      int found = 0;
      JsonObject root;

      root = HaFindEntity(doc, HA_CAR_ENTITY_BATTERY_LOW);
      if (!root.isNull()) { FillBatteryLow(car, root); found++; }
      root = HaFindEntity(doc, HA_CAR_ENTITY_CHARGING_STATE);
      if (!root.isNull()) { FillChargingState(car, root); found++; }
      root = HaFindEntity(doc, HA_CAR_ENTITY_RANGE);
      if (!root.isNull()) { FillRange(car, root); found++; }
      root = HaFindEntity(doc, HA_CAR_ENTITY_SOC);
      if (!root.isNull()) { FillSoc(car, root); found++; }
      root = HaFindEntity(doc, HA_CAR_ENTITY_LOCATION);
      if (!root.isNull()) { FillLocation(car, root); found++; }

      LOG_HA_FOUND("car", found);

      car.success = (found > 0);
      success = car.success;
      return success;
   }
};
