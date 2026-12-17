#include <Adafruit_GFX.h>
#include <../include/DayView.h>
#include <string>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <ctime>

void DayView::draw(Adafruit_GFX& view, std::vector<Event> events){

  time_t now = time(0); 
  struct tm* localTime = localtime(&now);

  this->color = 0x0000;
  this->width = view.width();
  this->height = view.height();
  this->currentDay = localTime->tm_mday;
  this->currentMonth = localTime->tm_mon + 1;
  this->currentYear = localTime->tm_year + 1900; 
  this->heightOfHeader = (height / 5) + 40;
  view.setCursor(0,0);
  drawDate(view);
  drawEvents(view, events);

}

void DayView::drawDate(Adafruit_GFX& view){
  view.fillRect(width/3, 0, 10, height, color);

  static const char* months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                 "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  uint16_t columnWidth = width / 3;

  view.setFont(&FreeSansBold24pt7b);
  view.setTextColor(color);

   printCentered(view, months[currentMonth - 1], columnWidth, 70, 1);
  char buf[8];
  snprintf(buf, sizeof(buf), "%u", currentDay);
  printCentered(view, buf, columnWidth, 310, 4);
  snprintf(buf, sizeof(buf), "%u", currentYear);
  printCentered(view, buf, columnWidth, 430, 1);

  view.setTextSize(1);
}

 void DayView::printCentered(Adafruit_GFX& view, const char* text, uint16_t columnWidth, int16_t y, uint8_t size){
  int16_t x1, y1;
  uint16_t w, h;
  view.setTextSize(size);
  view.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  view.setCursor((columnWidth - w) / 2 - x1, y);
  view.print(text);
}

// format an HHMM time (e.g. 1430) as "2:30 pm"
static void formatTime(char* out, size_t len, uint16_t hhmm){
  uint16_t hour = hhmm / 100;
  uint16_t minute = hhmm % 100;
  const char* suffix = hour < 12 ? "am" : "pm";
  hour = hour % 12;
  if(hour == 0) hour = 12;
  snprintf(out, len, "%u:%02u %s", hour, minute, suffix);
}

void DayView::drawEvents(Adafruit_GFX& view, const std::vector<Event>& events){
  time_t now = time(0);
  struct tm* localTime = localtime(&now);
  uint16_t nowHHMM = localTime->tm_hour * 100 + localTime->tm_min;

  int16_t left = width / 3 + 30;    
  int16_t y = 70;                

  view.setTextSize(1);
  view.setFont(&FreeSansBold24pt7b);
  view.setCursor(left, y);
  view.print("To Do:");

  const int16_t rowHeight = 70;
  const int16_t bulletRadius = 8;
  y += 60;

  for(const Event& event : events){
    if(y > height - 20) break;   // out of room

    // filled bullet = already over, hollow = still to come
    int16_t bulletY = y - bulletRadius;
    bool over = !event.allDay && event.endDate <= nowHHMM;
    if(over) view.fillCircle(left + bulletRadius, bulletY, bulletRadius, color);
    else     view.drawCircle(left + bulletRadius, bulletY, bulletRadius, color);

    int16_t textX = left + bulletRadius * 2 + 15;
    view.setFont(&FreeSansBold12pt7b);
    view.setCursor(textX, y);
    view.print(event.title.c_str());

    char timeText[24];
    if(event.allDay){
      snprintf(timeText, sizeof(timeText), "All day");
    } else {
      formatTime(timeText, sizeof(timeText), event.startDate);
    }
    view.setFont(&FreeSans9pt7b);
    view.setCursor(textX, y + 24);
    view.print(timeText);

    y += rowHeight;
  }
}
void DayView::drawWeather(Adafruit_GFX& view){

}


