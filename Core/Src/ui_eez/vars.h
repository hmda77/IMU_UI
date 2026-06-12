#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_NONE
};

// Native global variables

extern const char *get_var_ui_version();
extern void set_var_ui_version(const char *value);
extern const char *get_var_ui_x_gyro();
extern void set_var_ui_x_gyro(const char *value);
extern const char *get_var_ui_y_gyro();
extern void set_var_ui_y_gyro(const char *value);
extern const char *get_var_ui_z_gyro();
extern void set_var_ui_z_gyro(const char *value);
extern const char *get_var_ui_x_acc();
extern void set_var_ui_x_acc(const char *value);
extern const char *get_var_ui_y_acc();
extern void set_var_ui_y_acc(const char *value);
extern const char *get_var_ui_z_acc();
extern void set_var_ui_z_acc(const char *value);
extern const char *get_var_led_state();
extern void set_var_led_state(const char *value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/