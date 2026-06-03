/**
 * @file indev.h
 * 
 */

#ifndef TOUCHSCREEN_IO_H
#define TOUCHSCREEN_IO_H

/*********************
 *      INCLUDES
 *********************/
#include <stdbool.h>
#include <stdint.h>

/*********************
 *      DEFINES
 *********************/
//#define IO_I2C_ADDRESS                      0x82
#define TS_I2C_ADDRESS                      0x82
/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/
void touchscreen_init(I2C_HandleTypeDef *hi2c);

/**********************
 *      MACROS
 **********************/

#endif
