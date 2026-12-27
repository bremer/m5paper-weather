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
  * @file Config.h
  * 
  * configuration information
  */
#pragma once

#define CITY_NAME        "City"

// change to your location
#define LATITUDE         47.69732 
#define LONGITUDE         8.63493

#define OPENWEATHER_SRV  "api.openweathermap.org"
#define OPENWEATHER_PORT 80
#define OPENWEATHER_API  "your openweathermap api key"

#define HOMEASSISTANT_SRV  "homeassistant.example.com"
#define HOMEASSISTANT_PORT 8123
#define HOMEASSISTANT_API  "your homeassistant api key"

// Display name of the car (Home Assistant entities below must match your HA)
#define CAR_NAME           "ID.3"

// https://www.openligadb.de/
#define LEAGUE_M           "bl1"  // male
#define LEAGUE_M_ID        4937   // Bundesliga Maenner 26/27
#define TEAM_M_ID          134    // SVW male

#define LEAGUE_F           "ffb1"  // female
#define LEAGUE_F_ID        5972   // Bundesliga Frauen 26/27
#define TEAM_F_ID          6067   // SVW female

#define WORLDCUP_LEAGUE_ID 4923 // WM 2026
#define WORLDCUP_TEAM_ID   725  // Deutschland

#define GOOGLE_API_KEY   "YOUR_KEY"
#define WORK_NAME        "Work" 
#define WORK_COORD       "50.123456,9.123456" 
#define HOME_COORD       "51.123456,8.123456"

#define WIFI_SSID        "your wifi ssid"
#define WIFI_PW          "your wifi password" 