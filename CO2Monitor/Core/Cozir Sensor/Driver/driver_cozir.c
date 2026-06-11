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
 *
 * @file      driver_cozir.c
 * @brief     driver cozir source file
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

#include "driver_cozir.h"


/**
 * @brief chip address definition
 */
#define COZIR_ADDRESS             (0x41 << 1)              /**< chip iic address */

/**
 * @brief chip command definition
 */
#define COZIR_CO2_REG							0x02U               /**< Cozir co2 register address */
#define COZIR_nPULSES_REG						0x2AU			    /**< Cozir nPulses register address */
#define COZIR_AUTO_ZERO_CONTROL_REG             0x4EU				/**< Cozir auto zero control register address */
#define COZIR_CONTROL_SETTINGS_REG				0x05U				/**< Cozir control settings register address */
#define COZIR_TARGET_VALUE_FRESH_AIR_REG		0x12U				/**< Cozir target value for air zero register address */





/**
 * @brief      read bytes
 * @param[in]  *handle pointer to a cozir handle structure
 * @param[in]  reg iic register address
 * @param[out] *data pointer to a data buffer
 * @param[in]  len data length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_cozir_iic_read(cozir_handle_t *handle, uint8_t reg, uint8_t *data, uint16_t len)
{
    if (handle->iic_write_cmd(COZIR_ADDRESS, &reg, 1) != 0)        			 /* write command */
    {   
    	printf("iic_write_cmd failed\r\n");
        return 1;                                                            /* return error */
    }

    if (handle->iic_read_cmd(COZIR_ADDRESS, data, len) != 0)                 /* read data */
    {
    	printf("iic_read_cmd failed\r\n");
        return 1;                                                            /* return error */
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
static uint8_t a_cozir_iic_write(cozir_handle_t *handle, uint8_t reg, uint8_t *data, uint16_t len)
{
    uint8_t buf[5];
    uint16_t i;
        
    if ((len + 1) > 5)                                                             /* check length */
    {
        return 1;                                                                  /* return error */
    }

    memset(buf, 0, sizeof(uint8_t) * 5);                                           /* clear the buffer */
    buf[0] = reg;

    for (i = 0; i < len; i++)
    {
        buf[1 + i] = data[i];                                                      /* copy write data */
    }
    
    if (handle->iic_write_cmd(COZIR_ADDRESS, (uint8_t *)buf, len + 1) != 0)	       /* write iic command */
    {
        return 1;                                                                  /* return error */
    }

    else
    {
        return 0;                                                                  /* success return 0 */
    }
}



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
uint8_t cozir_get_co2(cozir_handle_t *handle, uint16_t *co2_value)
{
    uint8_t res;
    uint8_t buf[2];
    
    if (handle == NULL)                                                 /* check handle */
    {
        return 2;                                                       /* return error */
    }

    if (handle->inited != 1)                                            /* check handle initialization */
    {
        return 3;                                                       /* return error */
    }
    
    res = a_cozir_iic_read(handle, COZIR_CO2_REG, buf, 2);              /* read data */

    if (res != 0)                                                       /* check result */
    {
    	printf("cozir: get co2 failed.\n");                             /* read failed */
        return 1;                                                       /* return error */
    }
    
    *co2_value = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];			/* set co2 */
    return 0;                                                           /* success return 0 */
}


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
uint8_t cozir_set_automatic_self_calibration(cozir_handle_t *handle, uint8_t status)
{
	uint8_t res;

	if (handle == NULL)																	/* check handle */
	{
		return 2;																		/* return error */
	}

	if (handle->inited != 1)															/* check handle initialization */
	{
		return 3;																		/* return error */
	}

	res = a_cozir_iic_write(handle, COZIR_AUTO_ZERO_CONTROL_REG, &status, 1);			/* write data */

	if (res != 0)																	    /* check result */
	{
		printf("cozir: set automatic self calibration failed\r\n");						/* write failed */
		return 1;																		/* return error */
	}

	return 0;																			/* success return 0 */

}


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
uint8_t cozir_get_automatic_self_calibration(cozir_handle_t *handle, uint8_t *status)
{
	uint8_t res;

	if (handle == NULL)																	/* check handle */
	{
		return 2;																		/* return error */
	}

	if (handle->inited != 1)															/* check handle initialization */
	{
		return 3;																		/* return error */
	}

	res = a_cozir_iic_read(handle, COZIR_AUTO_ZERO_CONTROL_REG, status, 1);			    /* read data */

	if (res != 0)																	    /* check result */
	{
		printf("cozir: get automatic self calibration failed\r\n");						/* read failed */
		return 1;																		/* return error */
	}

	return 0;																			/* success return 0 */
}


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
uint8_t cozir_set_nPulses(cozir_handle_t *handle, uint16_t nPulses_value)
{
	uint8_t res;
	uint8_t buf[2];
	uint16_t raw_value;

	if (handle == NULL)													/* check handle */
	{
		return 2;														/* return error */
	}

	if (handle->inited != 1)											/* check handle initialization */
	{
		return 3;														/* return error */
	}

	raw_value = (nPulses_value * 256) + 200;
	buf[0] = (raw_value >> 8) & 0xFF;
	buf[1] = raw_value & 0xFF;
	res = a_cozir_iic_write(handle, COZIR_nPULSES_REG, buf, 2);			/* write data */

	if (res != 0)													    /* check result */
	{
		printf("cozir: set nPulses failed\r\n");						/* write failed */
		return 1;														/* return error */
	}

	return 0;															/* success return 0 */
}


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
uint8_t cozir_get_nPulses(cozir_handle_t *handle, uint16_t *nPulses_value)
{
	uint8_t res;
	uint8_t buf[2];
	uint16_t raw_value;

	if (handle == NULL)													/* check handle */
	{
		return 2;														/* return error */
	}

	if (handle->inited != 1)											/* check handle initialization */
	{
		return 3;														/* return error */
	}

	res = a_cozir_iic_read(handle, COZIR_nPULSES_REG, buf, 2);			/* read data */

	if (res != 0)													    /* check result */
	{
		printf("cozir: get nPulses failed\r\n");						/* read failed */
		return 1;														/* return error */
	}

	raw_value = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];
	*nPulses_value = (raw_value - 200) / 256;

	return 0;															/* success return 0 */
}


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
uint8_t cozir_set_co2_in_fresh_air(cozir_handle_t *handle, uint16_t co2_value)
{
	uint8_t res;
	uint8_t buf[2];

	if (handle == NULL)																	/* check handle */
	{
		return 2;																		/* return error */
	}

	if (handle->inited != 1)															/* check handle initialization */
	{
		return 3;																		/* return error */
	}

	buf[0] = (co2_value >> 8) & 0xFF;
	buf[1] = co2_value & 0xFF;
	res = a_cozir_iic_write(handle, COZIR_TARGET_VALUE_FRESH_AIR_REG, buf, 2);			/* write data */

	if (res != 0)													    				/* check result */
	{
		printf("cozir: set co2 in fresh air failed\r\n");								/* write failed */
		return 1;																		/* return error */
	}

	return 0;																			/* success return 0 */
}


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
uint8_t cozir_get_co2_in_fresh_air(cozir_handle_t *handle, uint16_t *co2_value)
{
	uint8_t res;
	uint8_t buf[2];

	if (handle == NULL)																	/* check handle */
	{
		return 2;																		/* return error */
	}

	if (handle->inited != 1)															/* check handle initialization */
	{
		return 3;																		/* return error */
	}

	res = a_cozir_iic_read(handle, COZIR_TARGET_VALUE_FRESH_AIR_REG, buf, 2);			/* read data */

	if (res != 0)													    				/* check result */
	{
		printf("cozir: get co2 in fresh air failed\r\n");								/* read failed */
		return 1;																		/* return error */
	}

	*co2_value = (uint16_t)(((uint16_t)buf[0]) << 8) | buf[1];

	return 0;																			/* success return 0 */
}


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
uint8_t cozir_set_zero_point_in_fresh_air(cozir_handle_t *handle)
{
	uint8_t res;
	uint8_t value = 0x01;

	if (handle == NULL)																/* check handle */
	{
		return 2;																	/* return error */
	}

	if (handle->inited != 1)														/* check handle initialization */
	{
		return 3;																	/* return error */
	}

	res = a_cozir_iic_write(handle, COZIR_CONTROL_SETTINGS_REG, &value, 1);			/* write data */

	if (res != 0)													    		    /* check result */
	{
		printf("cozir: zero in fresh air failed\r\n");								/* write failed */
		return 1;																	/* return error */
	}

	return 0;																		/* success return 0 */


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
    if (handle == NULL)                                     /* check handle */
    {
        return 2;                                           /* return error */
    }
    if (handle->debug_print == NULL)                        /* check debug_print */
    {
        return 3;                                           /* return error */
    }
    if (handle->iic_init == NULL)                           /* check iic_init */
    {
    	printf("cozir: iic_init is null.\n");               /* iic_init is null */
    
        return 3;                                           /* return error */
    }
    if (handle->iic_deinit == NULL)                         /* check iic_deinit */
    {
    	printf("cozir: iic_deinit is null.\n");             /* iic_deinit is null */
    
        return 3;                                           /* return error */
    }
    if (handle->iic_write_cmd == NULL)                      /* check iic_write_cmd */
    {
    	printf("cozir: iic_write_cmd is null.\n");			/* iic_write_cmd is null */
    
        return 3;                                           /* return error */
    }
    if (handle->iic_read_cmd == NULL)                       /* check iic_read_cmd */
    {
    	printf("cozir: iic_read_cmd is null.\n");           /* iic_read_cmd is null */
    
        return 3;                                           /* return error */
    }
    if (handle->delay_ms == NULL)                           /* check delay_ms */
    {
    	printf("cozir: delay_ms is null.\n");               /* delay_ms is null */
    
        return 3;                                           /* return error */
    }
    
    if (handle->iic_init() != 0)                            /* iic init */
    {
        printf("cozir: iic init failed.\n");                /* iic init failed */
    
        return 1;                                           /* return error */
    }
    handle->inited = 1;                                     /* flag finish initialization */
  
    return 0;                                               /* success return 0 */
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
    
    if (handle == NULL)                                 /* check handle */
    {
        return 2;                                       /* return error */
    }
    if (handle->inited != 1)                            /* check handle initialization */
    {
        return 3;                                       /* return error */
    }    

    if (handle->iic_deinit() != 0)                      /* iic deinit */
    {
    	printf("cozir: iic close failed.\n");			/* iic close failed */
    
        return 3;                                       /* return error */
    }
    handle->inited = 0;                                 /* flag close initialization */
  
    return 0;                                           /* success return 0 */
}

