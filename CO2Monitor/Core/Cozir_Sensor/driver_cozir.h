/**
 * Copyright (c) 2015 - present LibDriver All rights reserved
 * 
 * The MIT License (MIT)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE. 
 *
 * @file      driver_scd4x.h
 * @brief     driver scd4x header file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2023-09-25
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2023/09/25  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 *
 * @file      driver_cozir.h
 * @brief     driver cozir header file
 * @version   1.0.0
 * @author    NK
 * @date      2026-06-10
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2026/06/10  <td>1.0      <td>NK		    <td>modified for cozir blink 5000
 * </table>
 */

#ifndef DRIVER_COZIR_H
#define DRIVER_COZIR_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup cozir_driver cozir driver function
 * @brief    cozir driver modules
 * @{
 */

/**
 * @addtogroup cozir_basic_driver
 * @{
 */


/**
 * @brief cozir handle structure definition
 */
typedef struct cozir_handle_s
{
    uint8_t (*iic_init)(void);                                                 /**< point to an iic_init function address */
    uint8_t (*iic_deinit)(void);                                               /**< point to an iic_deinit function address */
    uint8_t (*iic_write_cmd)(uint8_t addr, uint8_t *buf, uint16_t len);        /**< point to an iic_write_cmd function address */
    uint8_t (*iic_read_cmd)(uint8_t addr, uint8_t *buf, uint16_t len);         /**< point to an iic_read_cmd function address */
    void (*delay_ms)(uint32_t ms);                                             /**< point to a delay_ms function address */
    void (*debug_print)(const char *const fmt, ...);                           /**< point to a debug_print function address */
    uint8_t inited;                                                            /**< inited flag */
} cozir_handle_t;

/**
 * @}
 */

/**
 * @defgroup cozir_link_driver cozir link driver function
 * @brief    cozir link driver modules
 * @ingroup  cozir_driver
 * @{
 */

/**
 * @brief     initialize cozir_handle_t structure
 * @param[in] HANDLE pointer to a cozir handle structure
 * @param[in] STRUCTURE cozir_handle_t
 * @note      none
 */
#define DRIVER_COZIR_LINK_INIT(HANDLE, STRUCTURE)            memset(HANDLE, 0, sizeof(STRUCTURE))

/**
 * @brief     link iic_init function
 * @param[in] HANDLE pointer to a cozir handle structure
 * @param[in] FUC pointer to an iic_init function address
 * @note      none
 */
#define DRIVER_COZIR_LINK_IIC_INIT(HANDLE, FUC)              (HANDLE)->iic_init = FUC

/**
 * @brief     link iic_deinit function
 * @param[in] HANDLE pointer to a cozir handle structure
 * @param[in] FUC pointer to an iic_deinit function address
 * @note      none
 */
#define DRIVER_COZIR_LINK_IIC_DEINIT(HANDLE, FUC)            (HANDLE)->iic_deinit = FUC

/**
 * @brief     link iic_read_cmd function
 * @param[in] HANDLE pointer to a cozir handle structure
 * @param[in] FUC pointer to an iic_read_cmd function address
 * @note      none
 */
#define DRIVER_COZIR_LINK_IIC_READ_COMMAND(HANDLE, FUC)      (HANDLE)->iic_read_cmd = FUC

/**
 * @brief     link iic_write_cmd function
 * @param[in] HANDLE pointer to a cozir handle structure
 * @param[in] FUC pointer to an iic_write_cmd function address
 * @note      none
 */
#define DRIVER_COZIR_LINK_IIC_WRITE_COMMAND(HANDLE, FUC)     (HANDLE)->iic_write_cmd = FUC

/**
 * @brief     link delay_ms function
 * @param[in] HANDLE pointer to a cozir handle structure
 * @param[in] FUC pointer to a delay_ms function address
 * @note      none
 */
#define DRIVER_COZIR_LINK_DELAY_MS(HANDLE, FUC)              (HANDLE)->delay_ms = FUC

/**
 * @brief     link debug_print function
 * @param[in] HANDLE pointer to a cozir handle structure
 * @param[in] FUC pointer to a debug_print function address
 * @note      none
 */
#define DRIVER_COZIR_LINK_DEBUG_PRINT(HANDLE, FUC)           (HANDLE)->debug_print = FUC

/**
 * @}
 */

/**
 * @defgroup cozir_basic_driver cozir basic driver function
 * @brief    cozir basic driver modules
 * @ingroup  cozir_driver
 * @{
 */


/**
 * @brief     initialize the chip
 * @param[in] *handle pointer to a cozir handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic initialization failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 * @note      none
 */
uint8_t cozir_init(cozir_handle_t *handle);


/**
 * @brief     close the chip
 * @param[in] *handle pointer to a cozir handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t cozir_deinit(cozir_handle_t *handle);


/**
 * @brief      get co2 data
 * @param[in]  *handle pointer to a cozir handle structure
 * @param[out] *co2_value to be read
 * @return     status code
 *             - 0 success
 *             - 1 get co2_value failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t cozir_get_co2(cozir_handle_t *handle, uint16_t *co2_value);


/**
 * @brief     set automatic self calibration status
 * @param[in] *handle pointer to a cozir handle structure
 * @param[in] status to be written
 * - 0x00 = disabled
 * - 0x02 = enabled
 * @return    status code
 *            - 0 success
 *            - 1 set automatic self calibration failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t cozir_set_automatic_self_calibration(cozir_handle_t *handle, uint8_t status);


/**
 * @brief      get automatic self calibration status
 * @param[in]  *handle pointer to a cozir handle structure
 * @param[out] *status to be read
 * - 0x00 = disabled
 * - 0x02 = enabled
 * @return     status code
 *             - 0 success
 *             - 1 get automatic self calibration failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t cozir_get_automatic_self_calibration(cozir_handle_t *handle, uint8_t *status);


/**
 * @brief     set automatic nPulses value
 * @param[in] *handle pointer to a cozir handle structure
 * @param[in] nPulses_value number of nPulses to be written
 * @return    status code
 *            - 0 success
 *            - 1 set nPulses failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t cozir_set_nPulses(cozir_handle_t *handle, uint16_t nPulses_value);


/**
 * @brief      get nPulses value
 * @param[in]  *handle pointer to a cozir handle structure
 * @param[out] *nPulses_value to be read
 * @return     status code
 *             - 0 success
 *             - 1 get nPulses failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t cozir_get_nPulses(cozir_handle_t *handle, uint16_t *nPulses_value);


/**
 * @brief     set co2 value for zero in fresh air
 * @param[in] *handle pointer to a cozir handle structure
 * @param[in] co2_value to be written
 * @return    status code
 *            - 0 success
 *            - 1 set co2_value failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t cozir_set_co2_in_fresh_air(cozir_handle_t *handle, uint16_t co2_value);


/**
 * @brief     get co2 value for zero in fresh air
 * @param[in] *handle pointer to a cozir handle structure
 * @param[in] *co2_value to be read
 * @return    status code
 *            - 0 success
 *            - 1 get co2_value failed failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t cozir_get_co2_in_fresh_air(cozir_handle_t *handle, uint16_t *co2_value);


/**
 * @brief     sets the zero point for fresh air
 * @param[in] *handle pointer to a cozir handle structure
 * @return    status code
 *            - 0 success
 *            - 1 set zero point in fresh air failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t cozir_set_zero_point_in_fresh_air(cozir_handle_t *handle);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
