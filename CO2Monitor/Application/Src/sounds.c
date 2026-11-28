#include "sounds.h"


void sound_alert(uint32_t sound_len, uint32_t pause_len)
{
	HAL_GPIO_WritePin(SOUND_GPIO_Port, SOUND_Pin, GPIO_PIN_SET);
	HAL_Delay(sound_len);
	HAL_GPIO_WritePin(SOUND_GPIO_Port, SOUND_Pin, GPIO_PIN_RESET);

	HAL_Delay(pause_len);

	HAL_GPIO_WritePin(SOUND_GPIO_Port, SOUND_Pin, GPIO_PIN_SET);
	HAL_Delay(sound_len);
	HAL_GPIO_WritePin(SOUND_GPIO_Port, SOUND_Pin, GPIO_PIN_RESET);
}
