/**
 * @file sounds.h
 * @brief header file for sound alert functionality
 *
 * @author N.K.
 */


#ifndef SOUNDS_H
#define SOUNDS_H


#include "main.h"


/**
 * @brief 		generates a sound alert.
 * @param[in]	sound_len sound duration in ms
 * @param[in] 	pause_len pause duration  in ms
 * @note 		none
 */
void sound_alert(uint32_t sound_len, uint32_t pause_len);


#endif
