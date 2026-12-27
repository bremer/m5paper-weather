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
  * @file Display.h
  * 
  * Main class for drawing the content to the e-paper display.
  */
#pragma once
#include <M5EPD.h>
#include "Data.h"
#include "Icons.h"

M5EPD_Canvas canvas(&M5.EPD); // Main canvas of the e-paper

/* Main class for drawing the content to the e-paper display. */
class WeatherDisplay
{
protected:
   const boolean RIGHT = true;
   const boolean LEFT = false;

   MyData &myData; //!< Reference to the global data
   int maxX;       //!< Max width of the e-paper
   int maxY;       //!< Max height of the e-paper

protected:
   void DrawCircle(int32_t x, int32_t y, int32_t r, uint32_t color, int32_t degFrom = 0, int32_t degTo = 360);
   // void DisplayDisplayWindSection(int x, int y, float angle, float windspeed, int radius);

   void DrawIcon(int x, int y, const uint16_t *icon, int dx = 64, int dy = 64, bool highContrast = false);
   void DrawGlyph(const uint8_t *glyph, int x, int y, int size);
   void DrawTempC(int x, int y, const String &text, int size);

   void DrawHead();
   void DrawRSSI(int x, int y);
   void DrawBattery(int x, int y);

   void DrawSunInfo(int x, int y, int dx, int dy);
   void DrawOutdoorInfo(int x, int y, int dx, int dy);
   void DrawIndoorInfo(int x, int y, int dx, int dy);
   void DrawStatusInfo(int x, int y, int dx, int dy);

   void DrawSolar(int x, int y, int dx, int dy);
   void DrawCar(int x, int y, int dx, int dy);

   void DrawTraffic(int x, int y, int dx, int dy);
   void DrawLeague(LeagueData data, String title, int x, int y, int dx, int dy);

   String shortenTeamname(const String &team2);

public:
   WeatherDisplay(MyData &md, int x = 960, int y = 540)
       : myData(md), maxX(x), maxY(y)
   {
   }

   void Show();

   void ShowStatusInfo();
};

/* Draw a circle with optional start and end point */
void WeatherDisplay::DrawCircle(int32_t x, int32_t y, int32_t r, uint32_t color, int32_t degFrom /* = 0 */, int32_t degTo /* = 360 */)
{
   for (int i = degFrom; i < degTo; i++)
   {
      double radians = i * PI / 180;
      double px = x + r * cos(radians);
      double py = y + r * sin(radians);

      canvas.drawPixel(px, py, color);
   }
}

/* Draw a the rssi value as circle parts */
void WeatherDisplay::DrawRSSI(int x, int y)
{
   int iQuality = WifiGetRssiAsQualityInt(myData.wifiRSSI);

   if (iQuality >= 80)
      DrawCircle(x + 12, y, 16, M5EPD_Canvas::G15, 225, 315);
   if (iQuality >= 40)
      DrawCircle(x + 12, y, 12, M5EPD_Canvas::G15, 225, 315);
   if (iQuality >= 20)
      DrawCircle(x + 12, y, 8, M5EPD_Canvas::G15, 225, 315);
   if (iQuality >= 10)
      DrawCircle(x + 12, y, 4, M5EPD_Canvas::G15, 225, 315);
   DrawCircle(x + 12, y, 2, M5EPD_Canvas::G15, 225, 315);
}

/* Draw a the battery icon */
void WeatherDisplay::DrawBattery(int x, int y)
{
   canvas.drawRect(x, y, 40, 16, M5EPD_Canvas::G15);
   canvas.drawRect(x + 40, y + 3, 4, 10, M5EPD_Canvas::G15);
   for (int i = x; i < x + 40; i++)
   {
      canvas.drawLine(i, y, i, y + 15, M5EPD_Canvas::G15);
      if ((i - x) * 100.0 / 40.0 > myData.batteryCapacity)
      {
         break;
      }
   }
}

/* Draw a the head */
void WeatherDisplay::DrawHead()
{
   canvas.drawString("", 20, 10); // top left corner
   canvas.drawCentreString(CITY_NAME, maxX / 2, 10, 1);
   canvas.drawString(WifiGetRssiAsQuality(myData.wifiRSSI) + "%", maxX - 200, 10);
   DrawRSSI(maxX - 155, 25);
   canvas.drawString(String(myData.batteryCapacity) + "%", maxX - 110, 10);
   DrawBattery(maxX - 65, 10);
}

/* Draw one icon from the binary data */
void WeatherDisplay::DrawIcon(int x, int y, const uint16_t *icon, int dx /*= 64*/, int dy /*= 64*/, bool highContrast /*= false*/)
{
   for (int yi = 0; yi < dy; yi++)
   {
      for (int xi = 0; xi < dx; xi++)
      {
         uint16_t pixel = icon[yi * dx + xi];

         if (highContrast)
         {
            if (15 - (pixel / 4096) > 0)
               canvas.drawPixel(x + xi, y + yi, M5EPD_Canvas::G15);
         }
         else
         {
            canvas.drawPixel(x + xi, y + yi, 15 - (pixel / 4096));
         }
      }
   }
}

/* 'ß' as a custom 5x8 glyph (column bytes, bit0 = top row); the glcdfont U+00DF glyph looks like a small alpha */
static const uint8_t SZ_GLYPH[5] = {0x7A, 0x85, 0x85, 0x46, 0xB8};

/* Degree sign '°' as a custom 5x8 glyph with the ring at the top of the line; glcdfont 0xF8 sits mid-height */
static const uint8_t DEG_GLYPH[5] = {0x02, 0x05, 0x05, 0x02, 0x00};

/* Draw a custom 5x8 glyph (column bytes, bit0 = top row) scaled by size */
void WeatherDisplay::DrawGlyph(const uint8_t *glyph, int x, int y, int size)
{
   for (int c = 0; c < 5; c++)
      for (int r = 0; r < 8; r++)
         if (glyph[c] & (1 << r))
            canvas.fillRect(x + c * size, y + r * size, size, size, M5EPD_Canvas::G15);
}

/* Draw text + " °C" with the degree glyph raised to the top of the line */
void WeatherDisplay::DrawTempC(int x, int y, const String &text, int size)
{
   canvas.setTextSize(size);
   canvas.drawString(text + " ", x, y, 1);
   int degX = x + (text.length() + 1) * 6 * size; // font 1 advances 6 px per char * size
   DrawGlyph(DEG_GLYPH, degX, y, size);
   canvas.drawString("C", degX + 6 * size, y, 1);
}

/* Draw the sun information with sunrise and sunset (no heading, used inside the outdoor section) */
void WeatherDisplay::DrawSunInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   DrawIcon(x + 25, y + 30, (uint16_t *)SUNRISE64x64);
   DrawIcon(x + 25, y + 100, (uint16_t *)SUNSET64x64);

   if(myData.weather.success) {
      canvas.drawRightString(getHourMinString(myData.weather.sunrise), x + dx - 10, y + 60, 1);
      canvas.drawRightString(getHourMinString(myData.weather.sunset), x + dx - 10, y + 130, 1);
   }
}

/* Outdoor weather merged with the astro info: one section, astro left, weather right */
void WeatherDisplay::DrawOutdoorInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   // "Außen" composed manually so the ß gets a proper glyph (glcdfont U+00DF looks like alpha);
   // font 1 advance is 6 px per char at size 3, 5 chars total
   int startX = x + dx / 2 - (5 * 6 * 3) / 2;
   canvas.drawString("Au", startX, y + 7, 1);
   DrawGlyph(SZ_GLYPH, startX + 2 * 6 * 3, y + 7, 3);
   canvas.drawString("en", startX + 3 * 6 * 3, y + 7, 1);

   int half = dx / 2;
   DrawSunInfo(x, y, half, dy); // astro in the left half

   int wx = x + half; // weather in the right half: temp and humidity on top, wind at the bottom
   DrawIcon(wx + 25, y + 30, (uint16_t *)TEMPERATURE64x64);
   DrawIcon(wx + 25, y + 100, (uint16_t *)HUMIDITY64x64);
   DrawIcon(wx + 25, y + 170, (uint16_t *)WIND64x64);

   if(myData.weather.success) {
      DrawTempC(wx + 100, y + 45, String(myData.weather.temp, 0), 4);
      canvas.setTextSize(4);
      canvas.drawString(String(myData.weather.humidity, 0) + " %", wx + 100, y + 115, 1);

      DrawTempC(wx + 70, y + 85, "gefuhlt " + String(myData.weather.tempFeelsLike, 0), 2);

      canvas.setTextSize(3);
      canvas.drawRightString(String(toKmh(myData.weather.windspeed), 0) + " km/h", wx + half - 10, y + 200, 1);
   }
}

/* Indoor temp and hum */
void WeatherDisplay::DrawIndoorInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   canvas.drawCentreString("Innen", x + dx / 2, y + 7, 1);

   canvas.setTextSize(4);
   DrawIcon(x + 25, y + 30, (uint16_t *)TEMPERATURE64x64);
   DrawTempC(x + 100, y + 45, String(myData.sht30Temperatur), 4);

   DrawIcon(x + 25, y + 100, (uint16_t *)HUMIDITY64x64);
   canvas.drawString(String(myData.sht30Humidity) + " %", x + 100, y + 115, 1);
}

void WeatherDisplay::DrawStatusInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   canvas.drawCentreString("Status", x + dx / 2, y + 7, 1);

   canvas.setTextSize(3);
   canvas.drawCentreString(getRTCDateString(), x + dx / 2, y + 85, 1);
   canvas.drawCentreString(getRTCTimeString(), x + dx / 2, y + 133, 1);
   canvas.setTextSize(2);
   canvas.drawCentreString("updated", x + dx / 2, y + 110, 1);
   canvas.drawCentreString("next update ", x + dx / 2, y + 190, 1);
   canvas.drawCentreString("in " + String(myData.sleepForMinutes) + " Min.", x + dx / 2, y + 210, 1);
}

void WeatherDisplay::DrawTraffic(int x, int y, int dx, int dy){
   canvas.setTextSize(3);
   canvas.drawCentreString("Fahrzeit", x + dx / 2, y + 10, 1);
   canvas.setTextSize(2);
   canvas.drawString(String(CITY_NAME) + " -> " + String(WORK_NAME) + " in       Minuten", x + 10, y + 54);
   canvas.drawString(String(WORK_NAME) + " -> " + String(CITY_NAME) + " in       Minuten", x + 10, y + 94);
   canvas.setTextSize(3);
   canvas.drawRightString(String(myData.mapsWorkDurationInTraffic), x + dx - 165, y + 48, 1);
   canvas.drawRightString(String(myData.mapsHomeDurationInTraffic), x + dx - 165, y + 88, 1);
}

String replace(const String &original, const String &from, const String &to) {
    if (from.length() == 0) return original;
    String result;
    int start = 0;
    int idx = original.indexOf(from, start);
    while (idx != -1) {
        result += original.substring(start, idx);
        result += to;
        start = idx + from.length();
        idx = original.indexOf(from, start);
    }
    result += original.substring(start);
    return result;
}

void WeatherDisplay::DrawLeague(LeagueData data, String title, int x, int y, int dx, int dy) {
   String team1 = shortenTeamname(replace(data.leagueNextTeam1, " Frauen", ""));
   String team2 = shortenTeamname(replace(data.leagueNextTeam2, " Frauen", ""));
   
   canvas.setTextSize(3);
   canvas.drawCentreString(title, x + dx / 2, y + 5, 1);
   canvas.setTextSize(2);
   canvas.drawString(data.leagueSpieltag, x + 10, y + 50, 1);
   canvas.drawRightString(GermanDateFromTimestamp(data.leagueNextTime) + " Uhr", x + dx - 10, y + 50, 1);

   canvas.drawString(team1 + " - " + team2, x + 10, y + 80);
}

String WeatherDisplay::shortenTeamname(const String &team){
   if (team.equalsIgnoreCase("SV Werder Bremen")){
      return "SVW";
   }
   return team;
}

void WeatherDisplay::DrawSolar(int x, int y, int dx, int dy) {
   canvas.setTextSize(3);
   canvas.drawCentreString("Solar", x + dx/2, y + 5, 1);

   if (!myData.solar_success) {
      canvas.drawCentreString("HA nicht erreichbar", x + dx / 2, y + 76, 1);
      return;
   }

   String current_unit = myData.solar_current_unit;
   if (current_unit == "null") current_unit = "W";
   String today_unit = myData.solar_today_unit;
   if (today_unit == "null") today_unit = "kWh";

   int colW  = dx / 2;
   int iconY = y + 42;
   int textY = y + 90;

   int cx = x + colW / 2;
   DrawIcon(cx - 24, iconY, (uint16_t *)SOLARPOWER48x48, 48, 48);
   canvas.drawCentreString(String(myData.solar_current_power) + " " + current_unit, cx, textY, 1);

   cx = x + colW * 3 / 2;
   DrawIcon(cx - 24, iconY, (uint16_t *)SOLARDAY48x48, 48, 48);
   canvas.drawCentreString(String(myData.solar_today_production, 2) + " " + today_unit, cx, textY, 1);
}

/* Draw the car data: battery SoC, range and a location placeholder */
void WeatherDisplay::DrawCar(int x, int y, int dx, int dy) {
   canvas.setTextSize(3);
   canvas.drawCentreString(CAR_NAME, x + dx / 2, y + 5, 1);

   if (!myData.car.success) {
      canvas.drawCentreString("HA nicht erreichbar", x + dx / 2, y + 76, 1);
      return;
   }

   const CarData &car = myData.car;
   int colW  = dx / 3;
   int iconY = y + 42;
   int textY = y + 90;

   // battery charge (SoC), charging shows a blitz icon, else the level; bold when batteryLow
   int cx = x + colW / 2;
   const uint16_t *battIcon;
   switch (carBatteryIcon(car.soc, car.isCharging())) {
      case 0:  battIcon = (uint16_t *)CARBATTERY_LOW42x42;       break;
      case 1:  battIcon = (uint16_t *)CARBATTERY_MID42x42;       break;
      case 3:  battIcon = (uint16_t *)CARBATTERY_CHARGING42x42;    break;
      default: battIcon = (uint16_t *)CARBATTERY_FULL42x42;      break;
   }
   DrawIcon(cx - 21, iconY, battIcon, 42, 42);
   String socText = String(car.soc, 0) + " " + car.socUnit;
   if (car.batteryLow) {
      canvas.drawCentreString(socText, cx + 1, textY, 1); // 1px offset = bold on e-paper
   }
   canvas.drawCentreString(socText, cx, textY, 1);

   // range
   cx = x + colW * 3 / 2;
   DrawIcon(cx - 21, iconY, (uint16_t *)CARGAUGE42x42, 42, 42);
   canvas.drawCentreString(String(car.range, 0) + " " + car.rangeUnit, cx, textY, 1);

   // location (placeholder for now)
   cx = x + colW * 5 / 2;
   DrawIcon(cx - 21, iconY, (uint16_t *)CARPIN42x42, 42, 42);
   canvas.drawCentreString("?", cx, textY, 1);
}

/* Main function to show all the data to the e-paper */
void WeatherDisplay::Show()
{
   Serial.println("WeatherDisplay::Show");

   canvas.createCanvas(960, 540);

   canvas.setTextSize(2);
   canvas.setTextColor(WHITE, BLACK);
   canvas.setTextDatum(TL_DATUM);

   DrawHead();

   // x = 960 y = 540
   // rows: top 235 (35..270), middle 130 (270..400), bottom 130 (400..530)

   // outer frame
   canvas.drawRect(14, 34, maxX - 28, maxY - 44, M5EPD_Canvas::G15);

   // top row: 3 columns (astro+outdoor merged, indoor, status)
   canvas.drawRect(15, 35, maxX - 30, 235, M5EPD_Canvas::G15);
   canvas.drawLine(479, 35, 479, 270, M5EPD_Canvas::G15);
   canvas.drawLine(711, 35, 711, 270, M5EPD_Canvas::G15);
   DrawOutdoorInfo(15, 35, 464, 235);
   DrawIndoorInfo(479, 35, 232, 235);
   DrawStatusInfo(711, 35, 234, 235);

   // middle row: car left, solar right
   canvas.drawRect(15, 270, maxX - 30, 130, M5EPD_Canvas::G15);
   canvas.drawLine(480, 270, 480, 400, M5EPD_Canvas::G15);
   DrawCar(15, 270, 465, 130);
   DrawSolar(480, 270, 465, 130);

   // bottom row: traffic left, league right
   canvas.drawRect(15, 400, maxX - 30, 130, M5EPD_Canvas::G15);
   canvas.drawLine(480, 400, 480, 530, M5EPD_Canvas::G15);
   DrawTraffic(15, 400, 465, 130);
   DrawLeague(myData.leagueM, "Werder M", 480, 400, 465, 130);
   
   canvas.pushCanvas(0, 0, UPDATE_MODE_GC16);
   delay(1000);
}

void WeatherDisplay::ShowStatusInfo()
{
   Serial.println("WeatherDisplay::ShowStatusInfo");

   canvas.createCanvas(234, 235);

   canvas.setTextSize(2);
   canvas.setTextColor(WHITE, BLACK);
   canvas.setTextDatum(TL_DATUM);

   canvas.drawRect(0, 0, 234, 235, M5EPD_Canvas::G15);
   DrawStatusInfo(0, 0, 234, 235);

   canvas.pushCanvas(711, 35, UPDATE_MODE_GC16);
   delay(1000);
}
