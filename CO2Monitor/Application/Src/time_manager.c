#include "time_manager.h"


bool is_operating_time(RTC_TimeTypeDef *time, RTC_DateTypeDef *date)
{
	if (date->WeekDay == RTC_WEEKDAY_SUNDAY)
	{
	  return false;
	}

	if (date->WeekDay == RTC_WEEKDAY_SATURDAY)
	{
	  return time->Hours >= 8 && time->Hours < 13;
	}

	return time->Hours >= 8 && time->Hours < 21;
}



