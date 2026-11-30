/**
 * @file time_manager.h
 * @brief header file for operating time management
 *
 * @author N.K.
 */


#ifndef TIME_MANAGER_H
#define TIME_MANAGER_H


#include "main.h"
#include <stdbool.h>


/**
 * @brief 	  checks whether the date and time are within operating hours
 * @param[in] *time Pointer to an RTC time structure
 * @param[in] *date Pointer to an RTC date structure
 * @return 	  true if the current time and date are within operating hours
 * 		      false if current time and date are not within operating hours
 * @note 	  none
 */
bool is_operating_time(RTC_TimeTypeDef *time, RTC_DateTypeDef *date);


#endif
