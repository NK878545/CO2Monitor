/**
 * @file user_interface.h
 * @brief header file for displaying the CO2 concentration along with other information
 *
 * @author N.K.
 */


#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H


#include "main.h"
#include "GUI_Paint.h"
#include "EPD_2in13_V4.h"


/**
 * @brief	CO2 concentration threshold in ppm for triggering the ventilation warning
 * @note 	based on ASR A3.6
 */
#define CO2_LIMIT	1000


/**
 * @brief	CO2 rating levels
 * @note 	based on ASR A3.6
 */
typedef enum
{
	CO2_GUT,		/**< CO2 concentration below CO2_LIMIT */
	CO2_SCHLECHT,	/**< CO2 concentration from CO2_LIMIT to 2000 ppm */
	CO2_KRITISCH	/**< CO2 concentration above 2000 ppm */

} tCo2_Level;


/**
 * @brief	arrow directions based on the change in CO2 concentration
 * @note	none
 */
typedef enum
{
	UPWARDS,	 /**< CO2 concentration has increased */
	DOWNWARDS,	 /**< CO2 concentration has decreased */
	ARROWLESS	 /**< CO2 concentration is unchanged */
} tArrow_Direction;


/**
 * @brief 	  	writes the information to be displayed into the image buffer
 * @param[in]	*time pointer to an RTC time structure
 * @param[in]	*date pointer to an RTC date structure
 * @param[in]	co2_ppm current CO2 concentration in ppm
 * @param[in]	prev_co2 previous CO2 concentration in ppm
 * @param[in]	read_status status of the I2C read operation
 * @note 	 	none
 */
void paint_screen(RTC_TimeTypeDef *time, RTC_DateTypeDef *date, uint16_t co2_ppm, uint16_t prev_co2, uint8_t read_status);


/**
 * @brief	writes an I2C error message into the image buffer
 * @note	none
 */
void paint_i2c_error(void);


/**
 * @brief	writes a CO2 error message into the image buffer
 * @note	none
 */
void paint_co2_error(void);


/**
 * @brief		rates the CO2 level based on its concentration
 * @param[in]	ppm CO2 concentration in ppm
 * @return		CO2 rating
 * @note		none
 */
tCo2_Level rate_co2(uint16_t ppm);


/**
 * @brief		draws an arrow into the image buffer
 * @param[in]	direction arrow direction
 * @note		none
 */
void draw_arrow(tArrow_Direction direction);


/**
 * @brief		calculates the absolute difference between two CO2 measurements
 * @param[in]	prev_co2 previous CO2 concentration in ppm
 * @param[in]	curr_co2 current CO2 concentration in ppm
 * @return		absolute difference between the two measurements in ppm
 * @note		none
 */
uint16_t calculate_co2_difference(uint16_t prev_co2, uint16_t curr_co2);


/**
 * @brief		determines the arrow direction based on the change in CO2 concentration
 * @param[in]	prev_co2 previous CO2 concentration in ppm
 * @param[in]	curr_co2 current CO2 concentration in ppm
 * @return		UPWARDS if the concentration has increased
 * 				DOWNWARDS if it has decreased
 *         		ARROWLESS if its unchanged
 *@note			none
 */
tArrow_Direction determine_arrow_direction(uint16_t prev_co2, uint16_t curr_co2);


#endif
