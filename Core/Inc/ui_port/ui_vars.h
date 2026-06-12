/*
 * ui_variables.h
 *
 *  Created on: 5 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_UI_VARS_H_
#define INC_UI_VARS_H_


const char *get_var_ui_version();
void set_var_ui_version(const char *value);


const char *get_var_ui_x_gyro();
void set_var_ui_x_gyro(const char *value);


const char *get_var_ui_y_gyro();
void set_var_ui_y_gyro(const char *value);

const char *get_var_ui_z_gyro();
void set_var_ui_z_gyro(const char *value);


const char *get_var_ui_x_acc();
void set_var_ui_x_acc(const char *value);

const char *get_var_ui_y_acc();
void set_var_ui_y_acc(const char *value);


const char *get_var_ui_z_acc();
void set_var_ui_z_acc(const char *value);

const char *get_var_led_state();
void set_var_led_state(const char *value);

#endif /* INC_UI_VARS_H_ */
