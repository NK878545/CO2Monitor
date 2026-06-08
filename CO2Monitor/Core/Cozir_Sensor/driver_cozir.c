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
 * @file      driver_scd4x.c
 * @brief     driver scd4x source file
 * @version   1.0.0
 * @author    Shifeng Li
 * @date      2023-09-25
 *
 * <h3>history</h3>
 * <table>
 * <tr><th>Date        <th>Version  <th>Author      <th>Description
 * <tr><td>2023/09/25  <td>1.0      <td>Shifeng Li  <td>first upload
 * </table>
 */

#include <driver_cozir.h>


/**
 * @brief chip address definition
 */
#define COZIR_ADDRESS             (0x62 << 1)              /**< chip iic address */

/**
 * @brief chip command definition
 */
#define SCD4X_COMMAND_READ                                          0xEC05U        /**< read measurement command */
#define SCD4X_COMMAND_STOP_PERIODIC                                 0x3F86U        /**< stop periodic measurement command */
#define SCD4X_COMMAND_SET_TEMPERATURE_OFFSET                        0x241DU        /**< set temperature offset command */
#define SCD4X_COMMAND_GET_TEMPERATURE_OFFSET                        0x2318U        /**< get temperature offset command */





/**
 * @brief      read bytes
 * @param[in]  *handle pointer to a cozir handle structure
 * @param[in]  reg iic register address
 * @param[out] *data pointer to a data buffer
 * @param[in]  len data length
 * @param[in]  delay_ms delay time in ms
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_cozir_iic_read(cozir_handle_t *handle, uint16_t reg, uint8_t *data, uint16_t len, uint16_t delay_ms)
{
    uint8_t buf[2];
    
    memset(buf, 0, sizeof(uint8_t) * 2);                                     /* clear the buffer */
    buf[0] = (uint8_t)((reg >> 8) & 0xFF);                                   /* set reg MSB */
    buf[1] = (uint8_t)(reg & 0xFF);                                          /* set reg LSB */
    if (handle->iic_write_cmd(COZIR_ADDRESS, (uint8_t *)buf, 2) != 0)        /* write command */
    {   
        return 1;                                                            /* return error */
    }
    handle->delay_ms(delay_ms);                                              /* delay ms */
    if (handle->iic_read_cmd(COZIR_ADDRESS, data, len) != 0)                 /* read data */
    {
        return 1;                                                            /* write command */
    }
    else
    {
        return 0;                                                            /* success return 0 */
    }
}

/**
 * @brief     write bytes
 * @param[in] *handle pointer to a cozir handle structure
 * @param[in] reg iic register address
 * @param[in] *data pointer to a data buffer
 * @param[in] len data length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
static uint8_t a_cozir_iic_write(cozir_handle_t *handle, uint16_t reg, uint8_t *data, uint16_t len)
{
    uint8_t buf[16];
    uint16_t i;
        
    if ((len + 2) > 16)                                                            /* check length */
    {
        return 1;                                                                  /* return error */
    }
    memset(buf, 0, sizeof(uint8_t) * 16);                                          /* clear the buffer */
    buf[0] = (uint8_t)((reg >> 8) & 0xFF);                                         /* set MSB of reg */
    buf[1] = (uint8_t)(reg & 0xFF);                                                /* set LSB of reg */
    for (i = 0; i < len; i++)
    {
        buf[2 + i] = data[i];                                                      /* copy write data */
    }
    
    if (handle->iic_write_cmd(COZIR_ADDRESS, (uint8_t *)buf, len + 2) != 0)        /* write iic command */
    {
        return 1;                                                                  /* write command */
    }
    else
    {
        return 0;                                                                  /* success return 0 */
    }
}



/**
 * @brief      read data
 * @param[in]  *handle pointer to a cozir handle structure
 * @param[out] *co2_raw pointer to a co2 raw buffer
 * @param[out] *co2_ppm pointer to a co2 ppm buffer
 * @param[out] *temperature_raw pointer to a temperature raw buffer
 * @param[out] *temperature_s pointer to a temperature buffer
 * @param[out] *humidity_raw pointer to a humidity raw buffer
 * @param[out] *humidity_s pointer to a humidity buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc is error
 *             - 5 data is not ready
 * @note       none
 */
uint8_t cozir_read(cozir_handle_t *handle, uint16_t *co2_raw, uint16_t *co2_ppm,
                   uint16_t *temperature_raw, float *temperature_s,
                   uint16_t *humidity_raw, float *humidity_s)
{
    uint8_t res;
    uint8_t buf[9];
    uint16_t prev;
    
    if (handle == NULL)                                                                   /* check handle */
    {
        return 2;                                                                         /* return error */
    }
    if (handle->inited != 1)                                                              /* check handle initialization */
    {
        return 3;                                                                         /* return error */
    }
    
    res = a_cozir_iic_read(handle, SCD4X_COMMAND_GET_DATA_READY_STATUS, buf, 3, 1);       /* read config */
    if (res != 0)                                                                         /* check result */
    {
        handle->debug_print("scd4x: get data ready status failed.\n");                    /* get data ready status failed */
       
        return 1;                                                                         /* return error */
    }
    if (buf[2] != a_scd4x_generate_crc(&buf[0], 2))                                       /* check crc */
    {
        handle->debug_print("scd4x: crc is error.\n");                                    /* crc is error */
       
        return 4;                                                                         /* return error */
    }
    prev = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                                  /* set prev */
    if ((prev & 0x0FFF) == 0)                                                             /* check data */
    {
        handle->debug_print("scd4x: data is not ready.\n");                               /* data is not ready */
       
        return 5;                                                                         /* return error */
    }
    
    res = a_cozir_iic_read(handle, SCD4X_COMMAND_READ, buf, 9, 1);                        /* read data */
    if (res != 0)                                                                         /* check result */
    {
        handle->debug_print("scd4x: read failed.\n");                                     /* read failed */
       
        return 1;                                                                         /* return error */
    }
    
    if (buf[2] != a_scd4x_generate_crc(&buf[0], 2))                                       /* check crc */
    {
        handle->debug_print("scd4x: crc is error.\n");                                    /* crc is error */
       
        return 4;                                                                         /* return error */
    }
    if (buf[5] != a_scd4x_generate_crc(&buf[3], 2))                                       /* check crc */
    {
        handle->debug_print("scd4x: crc is error.\n");                                    /* crc is error */
       
        return 4;                                                                         /* return error */
    }
    if (buf[8] != a_scd4x_generate_crc(&buf[6], 2))                                       /* check crc */
    {
        handle->debug_print("scd4x: crc is error.\n");                                    /* crc is error */
       
        return 4;                                                                         /* return error */
    }
    
    *co2_raw = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                              /* set co2 raw */
    *temperature_raw = (uint16_t)(((uint16_t)buf[3]) << 8) | buf[4];                      /* set temperature raw */
    *humidity_raw = (uint16_t)(((uint16_t)buf[6]) << 8) | buf[7];                         /* set humidity raw */
    *co2_ppm = *co2_raw;                                                                  /* set co2 ppm */
    *temperature_s = -45.0f + 175.0f * (float)(*temperature_raw) / 65535.0f;              /* set temperature */
    *humidity_s = 100.0f * (float)(*humidity_raw) / 65535.0f;                             /* set humidity */
    
    return 0;                                                                             /* success return 0 */
}



/**
 * @brief     set temperature offset
 * @param[in] *handle pointer to a cozir handle structure
 * @param[in] offset temperature offset
 * @return    status code
 *            - 0 success
 *            - 1 set temperature offset failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t cozir_set_temperature_offset(cozir_handle_t *handle, uint16_t offset)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                   /* check handle */
    {
        return 2;                                                                         /* return error */
    }
    if (handle->inited != 1)                                                              /* check handle initialization */
    {
        return 3;                                                                         /* return error */
    }

    buf[0] = (offset >> 8) & 0xFF;                                                        /* msb */
    buf[1] = (offset >> 0) & 0xFF;                                                        /* lsb */
    buf[2] = a_scd4x_generate_crc(&buf[0], 2);                                            /* set crc */
    res = a_cozir_iic_write(handle, SCD4X_COMMAND_SET_TEMPERATURE_OFFSET, buf, 3);        /* write config */
    if (res != 0)                                                                         /* check result */
    {
        handle->debug_print("scd4x: set temperature offset failed.\n");                   /* set temperature offset failed */
       
        return 1;                                                                         /* return error */
    }
    handle->delay_ms(1);                                                                  /* delay 1ms */
    
    return 0;                                                                             /* success return 0 */
}

/**
 * @brief      get temperature offset
 * @param[in]  *handle pointer to a cozir handle structure
 * @param[out] *offset pointer to a temperature offset buffer
 * @return     status code
 *             - 0 success
 *             - 1 get temperature offset failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 crc is error
 * @note       none
 */
uint8_t cozir_get_temperature_offset(cozir_handle_t *handle, uint16_t *offset)
{
    uint8_t res;
    uint8_t buf[3];
    
    if (handle == NULL)                                                                     /* check handle */
    {
        return 2;                                                                           /* return error */
    }
    if (handle->inited != 1)                                                                /* check handle initialization */
    {
        return 3;                                                                           /* return error */
    }

    res = a_cozir_iic_read(handle, SCD4X_COMMAND_GET_TEMPERATURE_OFFSET, buf, 3, 1);        /* read config */
    if (res != 0)                                                                           /* check result */
    {
        handle->debug_print("scd4x: get temperature offset failed.\n");                     /* get temperature offset failed */
       
        return 1;                                                                           /* return error */
    }
    if (buf[2] != a_scd4x_generate_crc(&buf[0], 2))                                         /* check crc */
    {
        handle->debug_print("scd4x: crc is error.\n");                                      /* crc is error */
       
        return 4;                                                                           /* return error */
    }
    *offset = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];                                 /* set offset */
    
    return 0;                                                                               /* success return 0 */
}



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
uint8_t cozir_init(cozir_handle_t *handle)
{ 
    if (handle == NULL)                                                      /* check handle */
    {
        return 2;                                                            /* return error */
    }
    if (handle->debug_print == NULL)                                         /* check debug_print */
    {
        return 3;                                                            /* return error */
    }
    if (handle->iic_init == NULL)                                            /* check iic_init */
    {
        handle->debug_print("scd4x: iic_init is null.\n");                   /* iic_init is null */
    
        return 3;                                                            /* return error */
    }
    if (handle->iic_deinit == NULL)                                          /* check iic_deinit */
    {
        handle->debug_print("scd4x: iic_deinit is null.\n");                 /* iic_deinit is null */
    
        return 3;                                                            /* return error */
    }
    if (handle->iic_write_cmd == NULL)                                       /* check iic_write_cmd */
    {
        handle->debug_print("scd4x: iic_write_cmd is null.\n");              /* iic_write_cmd is null */
    
        return 3;                                                            /* return error */
    }
    if (handle->iic_read_cmd == NULL)                                        /* check iic_read_cmd */
    {
        handle->debug_print("scd4x: iic_read_cmd is null.\n");               /* iic_read_cmd is null */
    
        return 3;                                                            /* return error */
    }
    if (handle->delay_ms == NULL)                                            /* check delay_ms */
    {
        handle->debug_print("scd4x: delay_ms is null.\n");                   /* delay_ms is null */
    
        return 3;                                                            /* return error */
    }
    
    if (handle->iic_init() != 0)                                             /* iic init */
    {
        handle->debug_print("scd4x: iic init failed.\n");                    /* iic init failed */
    
        return 1;                                                            /* return error */
    }
    handle->inited = 1;                                                      /* flag finish initialization */
  
    return 0;                                                                /* success return 0 */
}

/**
 * @brief     close the chip
 * @param[in] *handle pointer to a cozir handle structure
 * @return    status code
 *            - 0 success
 *            - 1 iic deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 stop periodic measurement failed
 * @note      none
 */
uint8_t cozir_deinit(cozir_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                           /* check handle */
    {
        return 2;                                                                 /* return error */
    }
    if (handle->inited != 1)                                                      /* check handle initialization */
    {
        return 3;                                                                 /* return error */
    }    
    
    res = a_cozir_iic_write(handle, SCD4X_COMMAND_STOP_PERIODIC, NULL, 0);        /* write config */
    if (res != 0)                                                                 /* check result */
    {
        handle->debug_print("scd4x: stop periodic measurement failed.\n");        /* stop periodic measurement failed */
       
        return 4;                                                                 /* return error */
    }
    if (handle->iic_deinit() != 0)                                                /* iic deinit */
    {
        handle->debug_print("scd4x: iic close failed.\n");                        /* iic close failed */
    
        return 3;                                                                 /* return error */
    }
    handle->inited = 0;                                                           /* flag close initialization */
  
    return 0;                                                                     /* success return 0 */
}

