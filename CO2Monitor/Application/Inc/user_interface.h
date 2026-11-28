#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H


#include "main.h"
#include "GUI_Paint.h"
#include "EPD_2in13_V4.h"


#define CO2_LIMIT	1000


typedef enum
{
	CO2_GUT,
	CO2_SCHLECHT,
	CO2_KRITISCH

} tCo2_Level;


typedef enum
{
	UPWARDS,
	DOWNWARDS,
	ARROWLESS
} tArrow_Direction;


void paint_screen(RTC_TimeTypeDef *time, RTC_DateTypeDef *date, uint16_t co2_ppm, uint16_t prev_co2, uint8_t read_status);
void paint_i2c_error(void);
void paint_co2_error(void);
tCo2_Level rate_co2(uint16_t ppm);
void draw_arrow(tArrow_Direction direction);
uint16_t calculate_co2_difference(uint16_t prev_co2, uint16_t curr_co2);
tArrow_Direction determine_arrow_direction(uint16_t prev_co2, uint16_t curr_co2);


#endif
