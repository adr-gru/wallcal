#pragma once
#include <string> 

class Event {

  public:
    Event(std::string, uint16_t startDate, uint16_t endDate, bool allDay);
    std::string title;
    uint16_t startDate;
    uint16_t endDate;
    bool allDay;

};
