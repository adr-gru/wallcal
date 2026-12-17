#include <Arduino.h>
#include <driver/gpio.h>
#include <GxEPD2_BW.h>
#include <../include/MonthView.h>
#include <../include/DayView.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <RotaryEncoder.h>

enum Mode
{
  DAY,   // 0
  MONTH, // 1
  // YEAR, // add back when YearView exists
  MODE_COUNT // always last: number of modes
};


GxEPD2_BW<GxEPD2_750_GDEY075T7, GxEPD2_750_GDEY075T7::HEIGHT> display(GxEPD2_750_GDEY075T7(/*CS=5*/ SS, /*DC=*/17, /*RST=*/16, /*BUSY=*/4)); // GDEW075T7 800x480, EK79655 (GD7965)
RotaryEncoder rotaryKnob(25, 26, RotaryEncoder::LatchMode::FOUR3);
Mode view = MONTH;
long lastPos = (long)view;
MonthView monthView;
DayView dayView;

// test events until real calendar data exists (times as HHMM)
std::vector<Event> events = {
  Event("Systems Homework", 900, 1030, false),
  Event("Lunch with Ava", 1200, 1300, false),
  Event("Mom's Birthday", 0, 2359, true),
};


void setup()
{

  // SPI wiring rings at full speed and garbles the image: slow the clock and soften SCK/MOSI edges
  display.epd2.selectSPI(SPI, SPISettings(1000000, MSBFIRST, SPI_MODE0));
  display.init(115200, true, 2, false);                     // USE THIS for Waveshare boards with "clever" reset circuit, 2ms reset pulse
  gpio_set_drive_capability(GPIO_NUM_18, GPIO_DRIVE_CAP_0); // SCK
  gpio_set_drive_capability(GPIO_NUM_23, GPIO_DRIVE_CAP_0); // MOSI
  display.setRotation(0);
  display.setFont(&FreeMonoBold9pt7b);
  display.setTextColor(GxEPD_BLACK);
  display.setFullWindow();
  display.firstPage();

  struct tm date = {}; // zeroed, so no garbage fields
  date.tm_year = 2026 - 1900;
  date.tm_mon = 11;
  date.tm_mday = 16;

  time_t timeInSecs = mktime(&date);
  struct timeval currentTime;
  currentTime.tv_sec = timeInSecs;
  currentTime.tv_usec = 0;

  settimeofday(&currentTime, NULL);
}

void loop()
{
  rotaryKnob.tick();
  long pos = rotaryKnob.getPosition();
  if(pos == lastPos) return;
  lastPos = pos;
  view = (Mode)(((pos % MODE_COUNT) + MODE_COUNT) % MODE_COUNT);
  display.setFullWindow();
  display.firstPage();

  do
  {
    display.fillScreen(GxEPD_WHITE);
    switch (view)
    {
    case 0:
      dayView.draw(display, events);
      break;
    case 1:
      monthView.draw(display);
    default:
      break;
    }
  } while (display.nextPage());
  display.powerOff();
}