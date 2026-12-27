/*
   Copyright (C) 2021 SFini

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
  * @file Data.h
  * 
  * Class with all the global runtime data.
  */
#pragma once

#include "WeatherCurrent.h"
#include "LeagueData.h"
#include "CarData.h"


/**
  * Class for collecting all the global data.
  */
class MyData
{
public:
   int     wifiRSSI;         //!< The wifi signal strength
   float   batteryVolt;      //!< The current battery voltage
   int     batteryCapacity;  //!< The current battery capacity
   int     sht30Temperatur;  //!< SHT30 temperature
   int     sht30Humidity;    //!< SHT30 humidity

   LeagueData leagueM;        // OpenLiga
   LeagueData leagueF;        // OpenLiga

   CarData car;                 // car from Home Assistant

   bool solar_success;          // Solar API success flag
   String solar_current_unit;          // Solar
   int solar_current_power;
   String solar_today_unit;
   float solar_today_production;

   int  mapsWorkDurationInTraffic;
   int  mapsHomeDurationInTraffic;

   unsigned int sleepForMinutes;

   WeatherCurrent weather;          //!< current the openweathermap data

public:
   MyData()
      : wifiRSSI(0)
      , batteryVolt(0.0)
      , batteryCapacity(0)
      , sht30Temperatur(0)
      , sht30Humidity(0)
      , solar_success(false)
      , solar_current_unit("")
      , solar_current_power(0)
      , solar_today_unit("")
      , solar_today_production(0.0f)
      , mapsWorkDurationInTraffic(0)
      , mapsHomeDurationInTraffic(0)
      , sleepForMinutes(30)
   {
   }

   /* helper function to dump all the collected data */
   void Dump()
   {
      Serial.println("DateTime: "        + getRTCDateTimeString());
      
      Serial.println("Latitude: "        + String(LATITUDE));
      Serial.println("Longitude: "       + String(LONGITUDE));
      Serial.println("WifiRSSI: "        + String(wifiRSSI));
      Serial.println("BatteryVolt: "     + String(batteryVolt));
      Serial.println("BatteryCapacity: " + String(batteryCapacity));
      Serial.println("Sht30Temperatur: " + String(sht30Temperatur));
      Serial.println("Sht30Humidity: "   + String(sht30Humidity));
      
      Serial.println("HA solar: " + String(solar_current_power) + " " + solar_current_unit);
      Serial.println("          " + String(solar_today_production) + " " + solar_today_unit);

      Serial.println("HA car: SoC " + String(car.soc) + car.socUnit + ", " + car.chargingState
         + ", range " + String(car.range) + car.rangeUnit + ", loc " + car.locationState
         + ", batteryLow " + String(car.batteryLow));

      Serial.println("Duration: "        + mapsWorkDurationInTraffic + String("/") + mapsHomeDurationInTraffic);
      
      Serial.println("Sunrise: "         + getDateTimeString(weather.sunrise));
      Serial.println("Sunset: "          + getDateTimeString(weather.sunset));
      Serial.println("Windspeed: "       + String(weather.windspeed));
   }
};
