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
  * @file UtilsPure.h
  *
  * Pure helper functions without Arduino dependencies, suitable for native unit testing.
  */
#pragma once

#include <string>
#include <cstring>
#include <cstdio>

// Use std::string in native tests, String on Arduino
#ifdef UNIT_TEST
typedef std::string String;
#else
#include <WString.h>
#endif

/* Convert from m/s to km/h */
inline float toKmh(float ms)
{
   return ms * 3.6f;
}

/* Convert the rssi value to a string value between 0 and 100 % */
inline String WifiGetRssiAsQuality(int rssi)
{
   int quality = 0;

   if (rssi <= -100) {
      quality = 0;
   } else if (rssi >= -50) {
      quality = 100;
   } else {
      quality = 2 * (rssi + 100);
   }
#ifdef UNIT_TEST
   return std::to_string(quality);
#else
   return String(quality);
#endif
}

/* Convert the rssi value to a int value between 0 and 100 % */
inline int WifiGetRssiAsQualityInt(int rssi)
{
   int quality = 0;

   if (rssi <= -100) {
      quality = 0;
   } else if (rssi >= -50) {
      quality = 100;
   } else {
      quality = 2 * (rssi + 100);
   }
   return quality;
}

inline int JulianDate(int d, int m, int y)
{
   int mm, yy, k1, k2, k3, j;

   yy = y - (int)((12 - m) / 10);
   mm = m + 9;
   if (mm >= 12) mm = mm - 12;
   k1 = (int)(365.25 * (yy + 4712));
   k2 = (int)(30.6001 * mm + 0.5);
   k3 = (int)((int)((yy / 100) + 49) * 0.75) - 38;
   // 'j' for dates in Julian calendar:
   j = k1 + k2 + d + 59 + 1;
   if (j > 2299160) j = j - k3; // 'j' is the Julian date at 12h UT (Universal Time) For Gregorian calendar:
   return j;
}

/* Converts yyyy-mm-dd to dd.mm.yyyy
*/
inline String GermanDate(String intDateString)
{
   if(intDateString.length() >= 10)
   {
      const String separator = ".";
#ifdef UNIT_TEST
      return intDateString.substr(8,2) + separator + intDateString.substr(5,2) + separator + intDateString.substr(0,4);
#else
      return intDateString.substring(8,10) + separator + intDateString.substring(5,7) + separator + intDateString.substring(0,4);
#endif
   }
   return intDateString;
}

/* Converts yyyy-mm-ddTHH:MM:SS to dd.mm.yyyy HH:MM
*/
inline String GermanDateFromTimestamp(String intDateString)
{
   if(intDateString.length() >= 16)
   {
      const String separator = ".";
#ifdef UNIT_TEST
      return intDateString.substr(8,2) + separator + intDateString.substr(5,2) + separator + intDateString.substr(0,4)
         + " " + intDateString.substr(11,5);
#else
      return intDateString.substring(8,10) + separator + intDateString.substring(5,7) + separator + intDateString.substring(0,4)
         + " " + intDateString.substring(11,16);
#endif
   }
   return intDateString;
}
