/* hmi_screens.h */
#ifndef HMI_SCREENS_H
#define HMI_SCREENS_H

#include "lvgl.h"
#include "main.h"

/* توابع عمومی */
void hmi_create_main_screen(void);
void hmi_create_settings_screen(void);
void hmi_create_about_screen(void);

/* به‌روزرسانی داده‌های زنده */
void hmi_update_sensor_data(SensorData* data);
void hmi_update_brightness(uint8_t percent);
void hmi_update_time(uint8_t hour, uint8_t minute, uint8_t second);
void hmi_update_led_status(bool status);

#endif
