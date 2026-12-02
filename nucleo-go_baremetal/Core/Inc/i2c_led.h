/**
 * @file i2c_led.h
 * @author Mayur SJ
 * @brief File contains all typedefs and function prototypes related to Led's.
 * @date 2024-04-05
 * 
 * @copyright Hyfire Wireless UK (Halma Company) - All Rights reserved.
 * 
 */

/****************************************** Define to prevent recursive inclusion *****************************************/
#ifndef I2C_LED_H
#define I2C_LED_H

/**************************************************** Header includes *****************************************************/
#include "main.h"

/******************************************************* Macros ***********************************************************/
#define LED_I2C_ADDR1							 ( 0x40U )     /**< General LED's are connected at this address.   */
#define LED_I2C_ADDR2							 ( 0x42U )		 /**< Zone 1-8 LED's are connected at this address.  */
#define LED_I2C_ADDR3     		     ( 0x44U )		 /**< Zone 9-16 LED's are connected at this address. */
#define LED_I2C_ADDR4							 ( 0x4AU )     /**< Zone 17-24 LED's are connected at this address.*/
#define LED_I2C_ADDR5							 ( 0x4CU )     /**< Zone 25-32 LED's are connected at this address.*/
#define LED_PAYLOAD_SIZE			     ( 0x03U )     /**< Payload size for each I2C transmit. */

/* ref@PCA9555 commands */
#define LED_SET_OUTPUTMODE				 ( 0x0000U )	 /**< Sets I2C chip mode to Output ( GPIO_OUT ). */
#define LED_OUTPUTPORT0_WRITE      ( 0x02U )     /**< Used to set I2C chip state of first 8 gpio pins( 0 - 7 ). */
#define LED_OUTPUTPORT1_WRITE      ( 0x03U )     /**< Used to set I2C chip state of last 8 gpio pins( 8 - 16 ). */
#define LED_POLARITYINV_PORT0      ( 0x04U )     /**< This commands inverts the state of gpio pins( 0 - 7 ). */
#define LED_POLARITYINVEPORT1      ( 0x05U )     /**< This commands inverts the state of gpio pins( 8 - 16 ). */
#define LED_PORT_CONFIG			    	 ( 0x06U )     /**< Command which is sent to configure gpio mode of I2C chip */
#define LED_TURN_OFF_ALL           ( 0xFFFFU )	 /**< Data value which is to be sent to turn off all gpio pin in a particular I2C chip. */
#define	LED_TURN_ON_ALL            ( 0x0000U )   /**< Data value which is to be sent to turn on all gpio pin in a particular I2C chip. */

/* PCA9555 data */
#define LED_SET_BIT_0             ( 0b0000000000000001 )
#define LED_SET_BIT_1             ( 0b0000000000000010 )
#define LED_SET_BIT_2             ( 0b0000000000000100 )
#define LED_SET_BIT_3             ( 0b0000000000001000 )
#define LED_SET_BIT_4             ( 0b0000000000010000 )
#define LED_SET_BIT_5             ( 0b0000000000100000 )
#define LED_SET_BIT_6             ( 0b0000000001000000 )
#define LED_SET_BIT_7             ( 0b0000000010000000 )
#define LED_SET_BIT_8             ( 0b0000000100000000 )
#define LED_SET_BIT_9             ( 0b0000001000000000 )
#define LED_SET_BIT_10            ( 0b0000010000000000 )
#define LED_SET_BIT_11            ( 0b0000100000000000 )
#define LED_SET_BIT_12            ( 0b0001000000000000 )
#define LED_SET_BIT_13            ( 0b0010000000000000 )
#define LED_SET_BIT_14            ( 0b0100000000000000 )
#define LED_SET_BIT_15            ( 0b1000000000000000 )

/* ref@ Led position */
#define LED_FUNCTION1         		( LED_SET_BIT_0 )
#define LED_FUNCTION2   	    		( LED_SET_BIT_1 )
#define LED_DISABLEMENTS  	  		( LED_SET_BIT_2 )
#define LED_TEST    	 	      		( LED_SET_BIT_3 )
#define LED_SOUNDER_FAULT     		( LED_SET_BIT_5 )
#define LED_ROUT_FAULT   	  		  ( LED_SET_BIT_4 )

/*Zone position */												    
#define LED_ZONE1             		( LED_SET_BIT_0 )
#define LED_ZONE2             		( LED_SET_BIT_1 )
#define LED_ZONE3             		( LED_SET_BIT_2 )
#define LED_ZONE4             		( LED_SET_BIT_3 )
#define LED_ZONE5             		( LED_SET_BIT_4 )
#define LED_ZONE6             		( LED_SET_BIT_5 )
#define LED_ZONE7             		( LED_SET_BIT_6 )
#define LED_ZONE8             		( LED_SET_BIT_7 )
#define LED_ZONE9             		( LED_SET_BIT_8 )
#define LED_ZONE10            		( LED_SET_BIT_9 )
#define LED_ZONE11            		( LED_SET_BIT_10 )
#define LED_ZONE12            		( LED_SET_BIT_11 )
#define LED_ZONE13            		( LED_SET_BIT_12 )
#define LED_ZONE14            		( LED_SET_BIT_13 )
#define LED_ZONE15            		( LED_SET_BIT_14 )
#define LED_ZONE16            		( LED_SET_BIT_15 )

/*Extended zone position */
#define LED_ZONE17            		( LED_SET_BIT_0 )
#define LED_ZONE18            		( LED_SET_BIT_1 )
#define LED_ZONE19            		( LED_SET_BIT_2 )
#define LED_ZONE20            		( LED_SET_BIT_3 )
#define LED_ZONE21            		( LED_SET_BIT_4 )
#define LED_ZONE22            		( LED_SET_BIT_5 )
#define LED_ZONE23            		( LED_SET_BIT_6 )
#define LED_ZONE24            		( LED_SET_BIT_7 )
#define LED_ZONE25            		( LED_SET_BIT_8 )
#define LED_ZONE26            		( LED_SET_BIT_9 )
#define LED_ZONE27            		( LED_SET_BIT_10 )
#define LED_ZONE28            		( LED_SET_BIT_11 )
#define LED_ZONE29            		( LED_SET_BIT_12 )
#define LED_ZONE30            		( LED_SET_BIT_13 )
#define LED_ZONE31            		( LED_SET_BIT_14 )
#define LED_ZONE32            		( LED_SET_BIT_15 )

#define FAILURE             	1U
#define COMPLETED 						0U


/***************************************************** function prototypes ****************************************************/
uint8_t  ledi2c_sendcmd ( uint8_t u8_address, uint8_t u8_cmd, uint16_t u16_data );
void 		 led_i2c_config( void );
void 		 led_turnon ( uint8_t u8_address,uint16_t* pu16_curr_value, uint16_t u16_position );
void 		 led_turnoff ( uint8_t u8_address,uint16_t* pu16_curr_value, uint16_t u16_position );

#endif
/*********************************************************END OF FILE*********************************************************/
