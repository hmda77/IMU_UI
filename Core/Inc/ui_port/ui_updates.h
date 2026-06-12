/*
 * ui_updates.h
 *
 *  Created on: 12 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_UI_PORT_UI_UPDATES_H_
#define INC_UI_PORT_UI_UPDATES_H_

#include "main.h"
#include "mpu6050.h"

void init_charts();
void update_charts(int new_value_1, int new_value_2, int new_value_3);
void set_imu_vars(MPU6050_Data_t *imu_data);

#endif /* INC_UI_PORT_UI_UPDATES_H_ */
