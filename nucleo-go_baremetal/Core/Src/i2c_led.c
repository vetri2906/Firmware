/**
 * @file i2c_led.h
 * @author Mayur SJ
 * @brief File contains all functions which controls I2C chip which controls LED.
 * @version 0.1
 * @date 2024-04-05
 *
 * @copyright Hyfire Wireless UK (Halma Company) - All Rights reserved.
 *
 * | PORT AND PINS  |   CONNECTION    |
 * | ------         | ------ 					|
 * | PG13           | I2C1_SDA 				|
 * | PG14           | I2C1_SCL 				|
 */

/**************************************************** Header includes *****************************************************/
#include "i2c_led.h"

/*************************************************** static variables ****************************************************/
static I2C_HandleTypeDef hi2c1 = {
    .Instance = I2C2,
    .Init = {
        .Timing           = 0x30909DEC,
        .OwnAddress1      = 0,
        .AddressingMode   = I2C_ADDRESSINGMODE_7BIT,
        .DualAddressMode  = I2C_DUALADDRESS_DISABLE,
        .OwnAddress2      = 0,
        .OwnAddress2Masks = I2C_OA2_NOMASK,
        .GeneralCallMode  = I2C_GENERALCALL_DISABLE,
        .NoStretchMode    = I2C_NOSTRETCH_DISABLE
    },
	.ErrorCode = HAL_I2C_ERROR_NONE,
  .State = HAL_I2C_STATE_READY,
  .PreviousState = HAL_I2C_MODE_NONE,
  .Mode = HAL_I2C_MODE_NONE,
};
/**************************************************** global variables ***************************************************/

/**************************************************** function prototypes ************************************************/

/********************************************************* functions *****************************************************/

/**
 * @brief  This function is used to send command to i2c chip to control LEDs.
 * @author Mayur SJ
 * @param  u8_address :	address of the I2C chip.
 * @param 	u8_cmd		 :	operation command ( ref@PCA9555 commands ).
 * @param 	u16_data	 :  data to turn on/off LED connected to I2C chip.
 * @retval None.
 */
uint8_t ledi2c_sendcmd(uint8_t u8_address, uint8_t u8_cmd, uint16_t u16_data)
{
	uint8_t au8_payload[3];

	uint8_t u8_ret_val = COMPLETED;
	au8_payload[0] = u8_cmd;
	au8_payload[1] = (uint8_t)(u16_data & 0xFFu);
	au8_payload[2] = (uint8_t)((u16_data >> 8u) & 0xFFu);

	if (HAL_OK != HAL_I2C_Master_Transmit(&hi2c1, u8_address, (uint8_t *)au8_payload, LED_PAYLOAD_SIZE, 1000))
	{
		u8_ret_val = FAILURE;
	}
	return (u8_ret_val);
}

/**
 * @brief  This function is used to turn on LEDs.
 * @author Mayur SJ
 * @param  u8_address :	address of the I2C chip
 * @param  pu16_curr_value : current state of zone LED's.
 * @param 	u16_position		: which led to turn ON ( ref@ Led position ).
 * @retval None.
 */
void led_turnon(uint8_t u8_address, uint16_t *pu16_curr_value, uint16_t u16_position)
{
	*pu16_curr_value &= ~(u16_position);
	ledi2c_sendcmd(u8_address, LED_OUTPUTPORT0_WRITE, *pu16_curr_value);
}

/**
 * @brief  This function is used to turn off LEDs.
 * @author Mayur SJ
 * @param  pu16_curr_value : current state of zone LED's.
 * @param 	u16_position		: which led to turn OFF ( ref@ Led position ).
 * @retval None.
 */
void led_turnoff(uint8_t u8_address, uint16_t *pu16_curr_value, uint16_t u16_position)
{
	*pu16_curr_value |= u16_position;
	ledi2c_sendcmd(u8_address, LED_OUTPUTPORT0_WRITE, *pu16_curr_value);
}

/**
 * @brief  Initialization of I2C chips.
 * @author Mayur SJ
 * @param  None
 * @retval None.
 */
void led_i2c_init(void)
{
	// Putting PCA9555 in output mode (Its default mode is input) and turn off all LEDs.
	if (COMPLETED != ledi2c_sendcmd(LED_I2C_ADDR1, LED_PORT_CONFIG, LED_SET_OUTPUTMODE))
	{
		Error_Handler();
	}

	if (COMPLETED != ledi2c_sendcmd(LED_I2C_ADDR1, LED_OUTPUTPORT0_WRITE, LED_TURN_OFF_ALL)) // testing
	{
		Error_Handler();
	}
}

/**
 * @brief  This function is used to init I2C peripheral.
 * @author Mayur SJ
 * @param  none
 * @retval None.
 */
void led_i2c_config(void)
{
	/*lint -e{9078} Intentional conversation*/
	hi2c1.Instance = I2C2;
	hi2c1.Init.Timing = 0x30909DEC;
	hi2c1.Init.OwnAddress1 = 0;
	hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
	hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
	hi2c1.Init.OwnAddress2 = 0;
	hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
	hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
	hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
	if (HAL_I2C_Init(&hi2c1) != HAL_OK)
	{
		Error_Handler();
	}

	/* Configure Analogue filter */
	if (HAL_OK != HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE))
	{
		Error_Handler();
	}

	/* Configure Digital filter */
	if (HAL_OK != HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0))
	{
		Error_Handler();
	}

	led_i2c_init();
}
