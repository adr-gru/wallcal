#pragma once
#include <Adafruit_GFX.h>
#include "Event.h"
#include <vector>

class DayView{
 
  public:
    uint16_t color;
    uint16_t width;
    uint16_t height;
    uint16_t currentDay;
    uint16_t currentMonth;
    uint16_t currentYear;
    uint16_t heightOfHeader; 

    void draw(Adafruit_GFX& view, std::vector<Event> events);

  private: 
    void drawDate(Adafruit_GFX& view);
    void drawEvents(Adafruit_GFX& view, const std::vector<Event>& events);
    void drawWeather(Adafruit_GFX& view);
    void printCentered(Adafruit_GFX& view, const char* text, uint16_t columnWidth, int16_t y, uint8_t size);

};