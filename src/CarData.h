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
  * @file CarData.h
  *
  * Data class for the car values read from Home Assistant,
  * plus pure helper functions for HA state strings (natively testable).
  */
#pragma once

#include <cstring>
#include <cstdlib>

#ifdef UNIT_TEST
#include <string>
typedef std::string String;
#else
#include <WString.h>
#endif

/* HA reports "on" for an active automation/binary state. */
inline bool haStateIsOn(const String &state)
{
   return strcmp(state.c_str(), "on") == 0;
}

/* HA uses "unknown"/"unavailable" when an entity has no valid state. */
inline bool haStateIsValid(const String &state)
{
   return state.length() > 0
       && strcmp(state.c_str(), "unknown") != 0
       && strcmp(state.c_str(), "unavailable") != 0;
}

/* Prefix check that works for Arduino String and std::string. */
inline bool haStateStartsWith(const String &state, const char *prefix)
{
   return strncmp(state.c_str(), prefix, strlen(prefix)) == 0;
}

/* HA delivers numeric values as strings in the "state" field. */
inline float haStateToFloat(const String &state)
{
   return strtof(state.c_str(), nullptr);
}

/* Short display text for a HA charging state (charging_ac, charging_dc, ...). */
inline String haChargingStateShort(const String &state)
{
   if (state == "charging_ac")      return "AC";
   if (state == "charging_dc")      return "DC";
   if (state == "charging_unknown") return "?";
   if (state == "plugged_in")       return "Stecker";
   return "Aus"; // not_charging or anything else
}

/* Battery icon level for the SoC: 0 = low (< 25%), 1 = mid (25-75%), 2 = full (> 75%). */
inline int carBatteryLevel(float soc)
{
   if (soc < 25.0f)  return 0;
   if (soc <= 75.0f) return 1;
   return 2;
}

/* Battery icon selection: 3 = charging (blitz, level irrelevant), else 0/1/2 by SoC. */
inline int carBatteryIcon(float soc, bool charging)
{
   if (charging) return 3;
   return carBatteryLevel(soc);
}

class CarData {
public:
   bool   success;        //!< success flag of all HA requests
   bool   batteryLow;     //!< automation.id_3_battery_low == "on"
   String chargingState;  //!< sensor ..._zustand_des_ladevorgangs (charging_ac, charging_dc, charging_unknown, not_charging, plugged_in)
   float  soc;            //!< sensor ..._soc
   String socUnit;        //!< unit of soc (%)
   float  range;          //!< sensor ..._reichweite
   String rangeUnit;      //!< unit of range (km)
   String locationState;  //!< device_tracker ..._standort ("home", "not_home" or a zone name)
   float  latitude;       //!< device_tracker attribute latitude
   float  longitude;      //!< device_tracker attribute longitude
   float  gpsAccuracy;    //!< device_tracker attribute gps_accuracy

public:
   CarData()
   {
      Clear();
   }

   /* Clear the internal data. */
   void Clear()
   {
      success       = false;
      batteryLow    = false;
      chargingState = "";
      soc           = 0.0f;
      socUnit       = "";
      range         = 0.0f;
      rangeUnit     = "";
      locationState = "";
      latitude      = 0.0f;
      longitude     = 0.0f;
      gpsAccuracy   = 0.0f;
   }

   /* True for charging_ac, charging_dc and charging_unknown. */
   bool isCharging() const
   {
      return haStateStartsWith(chargingState, "charging");
   }

   /* True when the plug is connected but no charging is active. */
   bool isPluggedIn() const
   {
      return chargingState == "plugged_in";
   }

   /* True when the device tracker reports the car at home. */
   bool isHome() const
   {
      return locationState == "home";
   }
};
