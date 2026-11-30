#include "user_interface.h"


#define ARROW_START_X	19
#define ARROW_TOP_Y		45
#define ARROW_BOTTOM_Y	60
#define ARROW_HEAD_DX	4
#define ARROW_HEAD_DY	5

char *co2_rating_text[] = {"Gut", "Schlecht", "Kritisch"};


void paint_screen(RTC_TimeTypeDef *time, RTC_DateTypeDef *date, uint16_t co2_ppm, uint16_t prev_co2, uint8_t read_status)
{
	Paint_ClearWindows(0, 0, 121, 249, WHITE);
	if (read_status != 0)
	{
		paint_i2c_error();
		return;
	}

	if (co2_ppm == 0 || co2_ppm > 5000)
	{
		paint_co2_error();
		return;
	}

	char time_buf[8];
	char date_buf[8];
	tCo2_Level co2_rate = rate_co2(co2_ppm);
	const char *status_text = co2_rating_text[co2_rate];
	snprintf(time_buf, sizeof(time_buf), "%02d:%02d", time->Hours, time->Minutes);
	snprintf(date_buf, sizeof(date_buf), "%02d.%02d", date->Date, date->Month);

	Paint_DrawLine(0, 40, 121, 40, BLACK, 1, LINE_STYLE_SOLID);
	Paint_DrawLine(0, 65, 121, 65, BLACK, 1, LINE_STYLE_SOLID);

	/* write current CO2 concentration into the image buffer */
	Paint_DrawNum(1, 70, co2_ppm, &Font24, WHITE, BLACK);
	Paint_DrawString_EN(71, 70, "ppm", &Font24, BLACK, WHITE);

	/* write date and time into the image buffer */
	Paint_DrawString_EN(26, 20, date_buf, &Font20, BLACK, WHITE);
	Paint_DrawString_EN(26, 0, time_buf, &Font20, BLACK, WHITE);

	/* write CO2 rating into the image buffer */
	Paint_DrawString_EN(8, 115, status_text, &Font20, BLACK, WHITE);

	/* write the visual warning into the image buffer if the CO2 threshold has been reached */
	if (co2_ppm >= CO2_LIMIT)
	{
		Paint_DrawString_EN(1, 150, " BITTE ", &Font24, WHITE, BLACK);
		Paint_DrawString_EN(1, 170, "LUEFTEN", &Font24, WHITE, BLACK);
	}

    /* write the CO2 difference and trend arrow into the image buffer if a previous measurement is available */
	if (prev_co2 != 65535)
	{
	uint16_t co2_diff = calculate_co2_difference(prev_co2, co2_ppm);
	tArrow_Direction arrow_direction = determine_arrow_direction(prev_co2, co2_ppm);
	draw_arrow(arrow_direction);
	Paint_DrawNum(28, 45, co2_diff, &Font16, WHITE, BLACK);
	Paint_DrawString_EN(74, 45, "ppm", &Font16, BLACK, WHITE);
	}
}


tCo2_Level rate_co2(uint16_t ppm)
{
	if (ppm < CO2_LIMIT)
	{
		return CO2_GUT;
	}

	else if (ppm >= CO2_LIMIT && ppm <= 2000)
	{
		return CO2_SCHLECHT;
	}

	else
	{
		return CO2_KRITISCH;
	}
}


uint16_t calculate_co2_difference(uint16_t prev_co2, uint16_t curr_co2)
{
	if (curr_co2 >= prev_co2)
	{
		return curr_co2 - prev_co2;
	}

	else
	{
		return prev_co2 - curr_co2;
	}
}


tArrow_Direction determine_arrow_direction(uint16_t prev_co2, uint16_t curr_co2)
{
	if (curr_co2 > prev_co2)
	{
		return UPWARDS;
	}

	else if(curr_co2 < prev_co2)
	{
		return DOWNWARDS;
	}

	else
	{
		return ARROWLESS;
	}
}


void draw_arrow(tArrow_Direction direction)
{
    if (direction == ARROWLESS)
    {
        return;
    }

    UWORD tip_y;
    int16_t step_y;

    if (direction == UPWARDS)
    {
        tip_y = ARROW_TOP_Y;
        step_y = ARROW_HEAD_DY;
    }

    else
    {
        tip_y = ARROW_BOTTOM_Y;
        step_y = -ARROW_HEAD_DY;
    }

    Paint_DrawLine(ARROW_START_X, ARROW_TOP_Y, ARROW_START_X, ARROW_BOTTOM_Y, BLACK, DOT_PIXEL_2X2, LINE_STYLE_SOLID);
    Paint_DrawLine(ARROW_START_X, tip_y, ARROW_START_X - ARROW_HEAD_DX, tip_y + step_y, BLACK, DOT_PIXEL_2X2, LINE_STYLE_SOLID);
    Paint_DrawLine(ARROW_START_X, tip_y, ARROW_START_X + ARROW_HEAD_DX, tip_y + step_y, BLACK, DOT_PIXEL_2X2, LINE_STYLE_SOLID);
}


void paint_i2c_error(void)
{
	Paint_ClearWindows(0, 0, 121, 249, WHITE);
	Paint_DrawString_EN(1, 70, "I2C ERR", &Font24, BLACK, WHITE);
}

void paint_co2_error(void)
{
	Paint_ClearWindows(0, 0, 121, 249, WHITE);
	Paint_DrawString_EN(1, 70, "CO2 ERR", &Font24, BLACK, WHITE);
}
