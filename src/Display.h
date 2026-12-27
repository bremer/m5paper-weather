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

   void DrawHead();
   void DrawRSSI(int x, int y);
   void DrawBattery(int x, int y);

   void DrawSunInfo(int x, int y, int dx, int dy);
   void DrawOutdoorInfo(int x, int y, int dx, int dy);
   void DrawIndoorInfo(int x, int y, int dx, int dy);
   void DrawStatusInfo(int x, int y, int dx, int dy);

   void DrawSolar(int x, int y, int dx, int dy);
   void DrawCar(int x, int y, int dx, int dy);
   void DrawCarBattery(int x, int y, float soc);
   void DrawCarGauge(int cx, int cy);
   void DrawCarPin(int cx, int cy);

   void DrawTraffic(int x, int y, int dx, int dy);
   void DrawLeague(LeagueData data, String title, int x, int y, int dx, int dy);

   String shortenTeamname(const String &team2);

   void DrawGraph(int x, int y, int dx, int dy, String title, boolean titleRight, int xMin, int xMax, int yMin, int yMax, float values[]);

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

/* Draw the sun information with sunrise and sunset */
void WeatherDisplay::DrawSunInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   canvas.drawCentreString("Astro", x + dx / 2, y + 7, 1); 
   canvas.drawLine(x, y + 35, x + dx, y + 35, M5EPD_Canvas::G15);

   DrawIcon(x + 25, y + 40, (uint16_t *)ASTRONAUT64x64);
   DrawIcon(x + 25, y + 110, (uint16_t *)SUNRISE64x64);
   DrawIcon(x + 25, y + 180, (uint16_t *)SUNSET64x64);

   canvas.drawRightString(String(myData.astronauts), x + dx - 50, y + 70, 1);

   if(myData.weather.success) {
      canvas.drawRightString(getHourMinString(myData.weather.sunrise), x + dx - 10, y + 140, 1);
      canvas.drawRightString(getHourMinString(myData.weather.sunset), x + dx - 10, y + 210, 1);
   }
}

/* Outdoor weather */
void WeatherDisplay::DrawOutdoorInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   canvas.drawCentreString("Aussen", x + dx / 2, y + 7, 1);
   canvas.drawLine(x, y + 35, x + dx, y + 35, M5EPD_Canvas::G15);

   DrawIcon(x + 25, y + 40, (uint16_t *)WIND64x64);
   DrawIcon(x + 25, y + 110, (uint16_t *)TEMPERATURE64x64);
   DrawIcon(x + 25, y + 180, (uint16_t *)HUMIDITY64x64);
       
   if(myData.weather.success) {
      canvas.drawRightString(String(toKmh(myData.weather.windspeed), 0) + " km/h", x + dx - 10, y + 70, 1);
      canvas.setTextSize(4);
      canvas.drawString(String(myData.weather.temp, 0) + " C", x + 100, y + 125, 1);
      canvas.drawString(String(myData.weather.humidity, 0) + " %", x + 100, y + 195, 1);
   
      canvas.setTextSize(2);
      canvas.drawString("gefuhlt " + String(myData.weather.tempFeelsLike, 0) + " C", x + 60, y + 165, 1);
   }
}

/* Indoor temp and hum */
void WeatherDisplay::DrawIndoorInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   canvas.drawCentreString("Innen", x + dx / 2, y + 7, 1);
   canvas.drawLine(x, y + 35, x + dx, y + 35, M5EPD_Canvas::G15);

   canvas.setTextSize(4);
   DrawIcon(x + 25, y + 110, (uint16_t *)TEMPERATURE64x64);
   canvas.drawString(String(myData.sht30Temperatur) + " C", x + 100, y + 125, 1);

   DrawIcon(x + 25, y + 180, (uint16_t *)HUMIDITY64x64);
   canvas.drawString(String(myData.sht30Humidity) + " %", x + 100, y + 195, 1);
}

void WeatherDisplay::DrawStatusInfo(int x, int y, int dx, int dy)
{
   canvas.setTextSize(3);
   canvas.drawCentreString("Status", x + dx / 2, y + 7, 1);
   canvas.drawLine(x, y + 35, x + dx, y + 35, M5EPD_Canvas::G15);

   canvas.setTextSize(3);
   canvas.drawCentreString(getRTCDateString(), x + dx / 2, y + 95, 1);
   canvas.drawCentreString(getRTCTimeString(), x + dx / 2, y + 143, 1);
   canvas.setTextSize(2);
   canvas.drawCentreString("updated", x + dx / 2, y + 120, 1);
   canvas.drawCentreString("next update ", x + dx / 2, y + 200, 1);
   canvas.drawCentreString("in " + String(myData.sleepForMinutes) + " Min.", x + dx / 2, y + 220, 1);
}

/* Draw one hourly weather information */
// void WeatherDisplay::DrawDaily(int x, int y, int dx, int dy, Weather &weather, int index)
// {
//    time_t time = weather.dailyTime[index];
//    int temp = weather.dailyMaxTemp[index];
//    String main = weather.dailyMain[index];
//    String icon = weather.dailyIcon[index];


//    char const *weekdays[] = {"", "So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
//    const char *wd = weekdays[weekday(time)];
   
//    if(myData.weather.success) {
//       canvas.setTextSize(2);
//       canvas.drawCentreString(wd, x + dx / 2, y + 10, 1);
//       canvas.drawCentreString(String(temp) + " C", x + dx / 2, y + 30, 1);
//    }
   
//    int iconX = x + dx / 2 - 32;
//    int iconY = y + 50;

//    if (icon == "01d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_01d, 64, 64, true);
//    else if (icon == "01n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_03n, 64, 64, true);
//    else if (icon == "02d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_02d, 64, 64, true);
//    else if (icon == "02n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_02n, 64, 64, true);
//    else if (icon == "03d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_03d, 64, 64, true);
//    else if (icon == "03n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_03n, 64, 64, true);
//    else if (icon == "04d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_04d, 64, 64, true);
//    else if (icon == "04n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_03n, 64, 64, true);
//    else if (icon == "09d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_09d, 64, 64, true);
//    else if (icon == "09n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_09n, 64, 64, true);
//    else if (icon == "10d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_10d, 64, 64, true);
//    else if (icon == "10n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_03n, 64, 64, true);
//    else if (icon == "11d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_11d, 64, 64, true);
//    else if (icon == "11n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_11n, 64, 64, true);
//    else if (icon == "13d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_13d, 64, 64, true);
//    else if (icon == "13n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_13n, 64, 64, true);
//    else if (icon == "50d")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_50d, 64, 64, true);
//    else if (icon == "50n")
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_50n, 64, 64, true);
//    else
//       DrawIcon(iconX, iconY, (uint16_t *)image_data_unknown, 64, 64, true);
// }

void WeatherDisplay::DrawTraffic(int x, int y, int dx, int dy){
   canvas.setTextSize(2);
   canvas.setTextSize(2);
   canvas.drawCentreString("Fahrzeit", x + dx / 2, y + 10, 1);
   canvas.drawString(String(CITY_NAME) + " -> " + String(WORK_NAME) + " in       Minuten", x + 10, y + 46);
   canvas.drawString(String(WORK_NAME) + " -> " + String(CITY_NAME) + " in       Minuten", x + 10, y + 86);
   canvas.setTextSize(3);
   canvas.drawRightString(String(myData.mapsWorkDurationInTraffic), x + dx - 165, y + 40, 1);
   canvas.drawRightString(String(myData.mapsHomeDurationInTraffic), x + dx - 165, y + 80, 1);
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
   canvas.drawString(title, x + 10, y + 5, 1);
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
   
   canvas.setTextSize(4);
   
   if (!myData.solar_success) {
      canvas.drawString("HA nicht erreichbar", x + 30, y + 60);
   } else {
      String current_unit = myData.solar_current_unit;
      if (current_unit == "null") current_unit = "W";
      String today_unit = myData.solar_today_unit;
      if (today_unit == "null") today_unit = "kWh";
      
      String solar_power = String(myData.solar_current_power) + " " + current_unit;
      String solar_production = String(myData.solar_today_production, 2) + " " + today_unit;
      canvas.drawString(solar_power, x + 30, y + 60);
      canvas.drawString(solar_production, x + dx/2, y + 60);
   }

   // DrawGraph(x + 15, y + 2, 415, 115, "mm", RIGHT, xMin, xSteps, 0, myData.weather.maxRain, myData.weather.forecastHourlyRain);
   // DrawGraph(x + 15, y + 2, 415, 115, "mm", RIGHT, xMin, xSteps, 0, myData.weather.maxRain, myData.weather.forecastHourlySnow);
   // DrawGraph(x + 15, y + 2, 415, 115, "'C", LEFT, xMin, xSteps, myData.weather.minTemp, myData.weather.maxTemp, myData.weather.forecastHourlyTemp);
}

/* Battery icon with fill level proportional to soc, bold outline (38x22 at x,y) */
void WeatherDisplay::DrawCarBattery(int x, int y, float soc) {
   canvas.fillRect(x, y, 34, 22, M5EPD_Canvas::G15);
   canvas.fillRect(x + 2, y + 2, 30, 18, M5EPD_Canvas::G0);
   canvas.fillRect(x + 34, y + 7, 4, 8, M5EPD_Canvas::G15);
   int fillW = (int)(30 * soc / 100.0f);
   if (fillW > 0) {
      canvas.fillRect(x + 2, y + 2, fillW, 18, M5EPD_Canvas::G15);
   }
}

/* Speedometer icon (half circle with needle), bold, centered at cx,cy */
void WeatherDisplay::DrawCarGauge(int cx, int cy) {
   DrawCircle(cx, cy, 18, M5EPD_Canvas::G15, 180, 360);
   DrawCircle(cx, cy, 17, M5EPD_Canvas::G15, 180, 360);
   canvas.drawLine(cx - 18, cy, cx + 18, cy, M5EPD_Canvas::G15);
   canvas.drawLine(cx - 18, cy + 1, cx + 18, cy + 1, M5EPD_Canvas::G15);
   canvas.drawLine(cx, cy, cx + 12, cy - 12, M5EPD_Canvas::G15);
   canvas.drawLine(cx + 1, cy, cx + 13, cy - 12, M5EPD_Canvas::G15);
   canvas.fillCircle(cx, cy, 3, M5EPD_Canvas::G15);
}

/* Location pin icon, bold, centered at cx,cy */
void WeatherDisplay::DrawCarPin(int cx, int cy) {
   DrawCircle(cx, cy - 8, 10, M5EPD_Canvas::G15, 0, 360);
   DrawCircle(cx, cy - 8, 9, M5EPD_Canvas::G15, 0, 360);
   canvas.drawLine(cx - 8, cy + 1, cx, cy + 16, M5EPD_Canvas::G15);
   canvas.drawLine(cx - 7, cy + 2, cx + 1, cy + 16, M5EPD_Canvas::G15);
   canvas.drawLine(cx + 8, cy + 1, cx, cy + 16, M5EPD_Canvas::G15);
   canvas.drawLine(cx + 7, cy + 2, cx - 1, cy + 16, M5EPD_Canvas::G15);
   canvas.fillCircle(cx, cy - 8, 4, M5EPD_Canvas::G15);
}

/* Draw the car data: battery SoC, range and a location placeholder */
void WeatherDisplay::DrawCar(int x, int y, int dx, int dy) {
   canvas.setTextSize(3);
   canvas.drawCentreString(CAR_NAME, x + dx / 2, y + 5, 1);

   if (!myData.car.success) {
      canvas.drawCentreString("HA nicht erreichbar", x + dx / 2, y + 70, 1);
      return;
   }

   const CarData &car = myData.car;
   int colW  = dx / 3;
   int iconY = y + 40;
   int textY = y + 88;

   canvas.setTextSize(3);

   // battery charge (SoC), drawn bold when batteryLow
   int cx = x + colW / 2;
   DrawCarBattery(cx - 19, iconY + 9, car.soc);
   String socText = String(car.soc, 0) + " " + car.socUnit;
   if (car.batteryLow) {
      canvas.drawCentreString(socText, cx + 1, textY, 1); // 1px offset = bold on e-paper
   }
   canvas.drawCentreString(socText, cx, textY, 1);

   // range
   cx = x + colW * 3 / 2;
   DrawCarGauge(cx, iconY + 20);
   canvas.drawCentreString(String(car.range, 0) + " " + car.rangeUnit, cx, textY, 1);

   // location (placeholder for now)
   cx = x + colW * 5 / 2;
   DrawCarPin(cx, iconY + 18);
   canvas.drawCentreString("?", cx, textY, 1);
}

/* Draw a graph with x- and y-axis and values */
void WeatherDisplay::DrawGraph(int x, int y, int dx, int dy, String title, boolean titleRight, int xMin, int xSteps, int yMin, int yMax, float values[]) {
   int textWidth = 12;
   int graphX = x + textWidth + 20;
   int graphY = y + 10;
   int graphDX = dx - textWidth - 20;
   int graphDY = dy - 30;
   float xStep = graphDX / xSteps;
   int iOldX = 0;
   int iOldY = 0;


   // first characters of the title
   canvas.setTextSize(2);
   if (titleRight) {
      canvas.drawString(title, x + dx + 15, y + 48, 1);       
   } else {
      canvas.drawRightString(title, x + 15, y + 48, 1);       
   }
   
   // y scale min and max
   canvas.setTextSize(2);
   String yMinString = String(yMin);
   String yMaxString = String(yMax);
   if (titleRight) {
      canvas.drawString(yMaxString, x + graphDX + 38, graphY - 5);
      canvas.drawString(yMinString, x + graphDX + 38, graphY + graphDY - 3);
   } else {
      canvas.drawString(yMaxString, x + 2, graphY - 5);
      canvas.drawString(yMinString, x + 2, graphY + graphDY - 3);
   }
   
   if (!titleRight) {
      for (int i = 0; i <= xSteps; i++)
      {
         // x scale mod 24
         canvas.drawString(String((xMin + i)%24), graphX + i * xStep - 10, graphY + graphDY + 5);
      }
   }

   canvas.drawRect(graphX, graphY, graphDX, graphDY, M5EPD_Canvas::G15);
   if (yMin < 0 && yMax > 0)
   { // null line?
      float yValueDX = (float)graphDY / (yMax - yMin);
      int yPos = graphY + graphDY - (0.0 - yMin) * yValueDX;

      if (yPos > graphY + graphDY)
         yPos = graphY + graphDY;
      if (yPos < graphY)
         yPos = graphY;

      if (titleRight) {
         canvas.drawString("0", graphX + graphDX + 26, yPos);
      } else {
         canvas.drawString("0", graphX - 20, yPos);
      }
      for (int xDash = graphX; xDash < graphX + graphDX - 10; xDash += 10)
      {
         canvas.drawLine(xDash, yPos, xDash + 5, yPos, M5EPD_Canvas::G15);
      }
   }
   for (int i = 0; i <= xSteps; i++)
   {
      float yValue = values[i];
      float yValueDY = (float)graphDY / (yMax - yMin);
      int h = (yValue - yMin) * yValueDY;
      int xPos = graphX + graphDX / xSteps * i;
      int yPos = graphY + graphDY - h;

      if (yPos > graphY + graphDY)
         yPos = graphY + graphDY;
      if (yPos < graphY)
         yPos = graphY;

      if (titleRight) {
         // bar chart for right side data 
         uint barWidth =  xStep;
         uint xbar = xPos - barWidth/2;
         if (i == 0) {
            barWidth = barWidth / 2;
            xbar = xPos;
         } else if (i == xSteps) {
            barWidth = barWidth / 2;
            xbar = xPos - barWidth;
         }

         canvas.fillRect(xbar, yPos, barWidth, h, M5EPD_Canvas::G2);
      } else {
         canvas.fillCircle(xPos, yPos, 2, M5EPD_Canvas::G15);
      }

      if (!titleRight && i > 0)
      {
         canvas.drawLine(iOldX, iOldY, xPos, yPos, M5EPD_Canvas::G15);
      }
      iOldX = xPos;
      iOldY = yPos;
   }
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
   // 540 - oben 35 - unten 10 = 495

   // top
   canvas.drawRect(14, 34, maxX - 28, maxY - 43, M5EPD_Canvas::G15);

   canvas.drawRect(15, 35, maxX - 30, 251, M5EPD_Canvas::G15);
   canvas.drawLine(232, 35, 232, 286, M5EPD_Canvas::G15);
   canvas.drawLine(465, 35, 465, 286, M5EPD_Canvas::G15);
   canvas.drawLine(697, 35, 697, 286, M5EPD_Canvas::G15);
   DrawSunInfo(15, 35, 217, 251);
   DrawOutdoorInfo(232, 35, 232, 251);
   DrawIndoorInfo(465, 35, 232, 251);
   DrawStatusInfo(697, 35, 245, 251);

   // middle bottom left
   canvas.drawRect(15, 286, maxX - 30, 122, M5EPD_Canvas::G15);
   canvas.drawLine(465, 286, 465, 408, M5EPD_Canvas::G15);
   
   // middle
   DrawCar(15, 286, 465, 122);
   DrawSolar(465, 286, 465, 122);
   
   DrawTraffic(15, 408, 465, 122);
   DrawLeague(myData.leagueM, "Werder M", 465, 415, 465, 122);
   // bottom
   
   canvas.drawRect(15, 408, maxX - 30, 122, M5EPD_Canvas::G15);
   canvas.drawLine(465, 408, 465, 530, M5EPD_Canvas::G15);
   
   canvas.pushCanvas(0, 0, UPDATE_MODE_GC16);
   delay(1000);
}

void WeatherDisplay::ShowStatusInfo()
{
   Serial.println("WeatherDisplay::ShowStatusInfo");

   canvas.createCanvas(245, 251);

   canvas.setTextSize(2);
   canvas.setTextColor(WHITE, BLACK);
   canvas.setTextDatum(TL_DATUM);

   canvas.drawRect(0, 0, 245, 251, M5EPD_Canvas::G15);
   DrawStatusInfo(0, 0, 245, 251);

   canvas.pushCanvas(697, 35, UPDATE_MODE_GC16);
   delay(1000);
}
