#include <string>
#include <../include/Event.h>

Event::Event(std::string title, uint16_t startDate, uint16_t endDate, bool allDay){
  this->title = title;
  this->startDate = startDate;
  this->endDate = endDate;
  this->allDay = allDay;
}

 