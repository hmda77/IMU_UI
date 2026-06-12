/*
 * ui_vars.c
 *
 *  Created on: 5 Jun 2026
 *      Author: Hamid
 */


#include <string.h>
#include "vars.h"

char ui_version[10] = { 0 };
char ui_x_gyro[10] = { 0 };
char ui_y_gyro[10] = { 0 };
char ui_z_gyro[10] = { 0 };
char ui_x_acc[10] = { 0 };
char ui_y_acc[10] = { 0 };
char ui_z_acc[10] = { 0 };
char led_state[10] = { 0 };

const char *get_var_ui_version() {
    return ui_version;
}

void set_var_ui_version(const char *value) {
    strncpy(ui_version, value, sizeof(ui_version) / sizeof(char));
    ui_version[sizeof(ui_version) / sizeof(char) - 1] = 0;
}



const char *get_var_ui_x_gyro() {
    return ui_x_gyro;
}

void set_var_ui_x_gyro(const char *value) {
    strncpy(ui_x_gyro, value, sizeof(ui_x_gyro) / sizeof(char));
    ui_x_gyro[sizeof(ui_x_gyro) / sizeof(char) - 1] = 0;
}



const char *get_var_ui_y_gyro() {
    return ui_y_gyro;
}

void set_var_ui_y_gyro(const char *value) {
    strncpy(ui_y_gyro, value, sizeof(ui_y_gyro) / sizeof(char));
    ui_y_gyro[sizeof(ui_y_gyro) / sizeof(char) - 1] = 0;
}


const char *get_var_ui_z_gyro() {
    return ui_z_gyro;
}

void set_var_ui_z_gyro(const char *value) {
    strncpy(ui_z_gyro, value, sizeof(ui_z_gyro) / sizeof(char));
    ui_z_gyro[sizeof(ui_z_gyro) / sizeof(char) - 1] = 0;
}



const char *get_var_ui_x_acc() {
    return ui_x_acc;
}

void set_var_ui_x_acc(const char *value) {
    strncpy(ui_x_acc, value, sizeof(ui_x_acc) / sizeof(char));
    ui_x_acc[sizeof(ui_x_acc) / sizeof(char) - 1] = 0;
}


const char *get_var_ui_y_acc() {
    return ui_y_acc;
}

void set_var_ui_y_acc(const char *value) {
    strncpy(ui_y_acc, value, sizeof(ui_y_acc) / sizeof(char));
    ui_y_acc[sizeof(ui_y_acc) / sizeof(char) - 1] = 0;
}


const char *get_var_ui_z_acc() {
    return ui_z_acc;
}

void set_var_ui_z_acc(const char *value) {
    strncpy(ui_z_acc, value, sizeof(ui_z_acc) / sizeof(char));
    ui_z_acc[sizeof(ui_z_acc) / sizeof(char) - 1] = 0;
}


const char *get_var_led_state() {
    return led_state;
}

void set_var_led_state(const char *value) {
    strncpy(led_state, value, sizeof(led_state) / sizeof(char));
    led_state[sizeof(led_state) / sizeof(char) - 1] = 0;
}
