/* hmi_screens.c */
#include "hmi_screens.h"
#include "hmi_styles.h"
#include <stdio.h>
#include <string.h>

/* ===== متغیرهای سراسری ===== */
static lv_obj_t * main_screen;
static lv_obj_t * settings_screen;
static lv_obj_t * about_screen;

/* ویجت‌های صفحه اصلی */
static lv_obj_t * gyro_x_label;
static lv_obj_t * acc_x_label;
static lv_obj_t * gyro_y_label;
static lv_obj_t * acc_y_label;
static lv_obj_t * gyro_z_label;
static lv_obj_t * acc_z_label;
static lv_obj_t * time_label;
static lv_obj_t * brightness_slider;
static lv_obj_t * led_btn;
static lv_obj_t * led_label;
static lv_obj_t * settings_btn;

/* ویجت‌های صفحه تنظیمات */
static lv_obj_t * profile_btns[3];
static lv_obj_t * back_btn;

/* متغیرهای وضعیت */
static uint8_t current_brightness = 70;
static bool led_status = false;

/* ===== رویدادهای صفحه اصلی ===== */

/* رویداد اسلایدر روشنایی */
static void brightness_slider_event(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target(e);
    uint8_t value = lv_slider_get_value(slider);
    current_brightness = value;

    /* به‌روزرسانی نمایش درصد */
    lv_obj_t * obj = lv_event_get_user_data(e);
    if(obj) {
        char buf[8];
        sprintf(buf, "%d%%", value);
        lv_label_set_text(obj, buf);
    }

    /* در اینجا کد تنظیم روشنایی واقعی صفحه را اضافه کنید */
}

/* رویداد دکمه فن */
static void led_btn_event(lv_event_t * e)
{
    led_status = !led_status;

  	//set_led_status(led_status);
    if(led_status) {
        lv_obj_set_style_bg_color(led_btn, COLOR_SUCCESS, 0);
        lv_obj_set_style_border_width(led_btn, 0, 0);
        lv_label_set_text(led_label, "LED On");
    } else {
        lv_obj_set_style_bg_color(led_btn, COLOR_SURFACE, 0);
        lv_obj_set_style_border_width(led_btn, 1, 0);
        lv_obj_set_style_border_color(led_btn, COLOR_SECONDARY, 0);
        lv_label_set_text(led_label, "LED Off");
    }
}

/* رویداد دکمه تنظیمات */
static void settings_btn_event(lv_event_t * e)
{
    lv_scr_load(settings_screen);

    /* انیمیشن محو شدن هنگام تغییر صفحه */
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, settings_screen);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_style_opa);
    lv_anim_set_values(&a, LV_OPA_0, LV_OPA_COVER);
    lv_anim_set_time(&a, 300);
    lv_anim_start(&a);
}

/* ===== رویدادهای صفحه تنظیمات ===== */

/* انتخاب پروفایل */
static void profile_btn_event(lv_event_t * e)
{
    lv_obj_t * btn = lv_event_get_target(e);
    uint8_t profile_id = (uint8_t)(uintptr_t)lv_event_get_user_data(e);

    /* تنظیم استایل برای پروفایل انتخاب شده */
    for(int i = 0; i < 3; i++) {
        if(profile_btns[i] == btn) {
            lv_obj_set_style_bg_color(profile_btns[i], COLOR_PRIMARY, 0);
        } else {
            lv_obj_set_style_bg_color(profile_btns[i], COLOR_SURFACE, 0);
        }
    }

    /* اعمال تنظیمات پروفایل */
    switch(profile_id) {
        case 0: /* روز */
            lv_slider_set_value(brightness_slider, 100, LV_ANIM_ON);
            current_brightness = 100;
            break;
        case 1: /* شب */
            lv_slider_set_value(brightness_slider, 20, LV_ANIM_ON);
            current_brightness = 20;
            break;
        case 2: /* خودکار */
            lv_slider_set_value(brightness_slider, 50, LV_ANIM_ON);
            current_brightness = 50;
            break;
    }
}

/* برگشت به صفحه اصلی */
static void back_btn_event(lv_event_t * e)
{
    lv_scr_load(main_screen);
}

/* ===== ساخت صفحه اصلی ===== */
void hmi_create_main_screen(void)
{
    main_screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(main_screen, COLOR_BACKGROUND, 0);
    lv_obj_set_style_bg_grad_dir(main_screen, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_grad_color(main_screen, lv_color_hex(0x0A0A0A), 0);

    /* === هدر با گرادیانت === */
    lv_obj_t * header = lv_obj_create(main_screen);
    lv_obj_set_size(header, 240, 35);
    lv_obj_clear_flag(header, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(header, COLOR_PRIMARY, 0);
    lv_obj_set_style_bg_grad_dir(header, LV_GRAD_DIR_HOR, 0);
    lv_obj_set_style_bg_grad_color(header, COLOR_SECONDARY, 0);
    lv_obj_set_style_border_width(header, 0, 0);
    lv_obj_set_style_radius(header, 0, 0);
    lv_obj_align(header, LV_ALIGN_TOP_LEFT, 0, 0);

    /* عنوان هدر */
    lv_obj_t * header_title = lv_label_create(header);
    lv_label_set_text(header_title, "Gyro & Acc.");
    lv_obj_set_style_text_color(header_title, COLOR_TEXT_PRIMARY, 0);
    lv_obj_set_style_text_font(header_title, &lv_font_montserrat_12, 0);
    lv_obj_align(header_title, LV_ALIGN_LEFT_MID, 10, 0);

    /* ساعت در هدر */
    time_label = lv_label_create(header);
    lv_label_set_text(time_label, "--:--");
    lv_obj_set_style_text_color(time_label, COLOR_TEXT_PRIMARY, 0);
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_12, 0);
    lv_obj_align(time_label, LV_ALIGN_RIGHT_MID, -5, 0);

    /* Gyro X */
    lv_obj_t * gyro_x_card = lv_obj_create(main_screen);
    lv_obj_set_size(gyro_x_card, 110, 70);
    lv_obj_clear_flag(gyro_x_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_style(gyro_x_card, &style_card, 0);
    lv_obj_align(gyro_x_card, LV_ALIGN_TOP_LEFT, 5, 40);

    gyro_x_label = lv_label_create(gyro_x_card);
    lv_label_set_text(gyro_x_label, "--");
    lv_obj_add_style(gyro_x_label, &style_label_value, 0);
    lv_obj_align(gyro_x_label, LV_ALIGN_BOTTOM_MID, 0, -15);

    lv_obj_t * gyro_x_unit = lv_label_create(gyro_x_card);
    lv_label_set_text(gyro_x_unit, "Gyro X (deg/s)");
    lv_obj_add_style(gyro_x_unit, &style_label_small, 0);
    lv_obj_align_to(gyro_x_unit, gyro_x_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    /* Acc X */
    lv_obj_t * acc_x_card = lv_obj_create(main_screen);
    lv_obj_clear_flag(acc_x_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(acc_x_card, 110, 70);
    lv_obj_add_style(acc_x_card, &style_card, 0);
    lv_obj_align(acc_x_card, LV_ALIGN_TOP_RIGHT, -5, 40);

    acc_x_label = lv_label_create(acc_x_card);
    lv_label_set_text(acc_x_label, "--");
    lv_obj_add_style(acc_x_label, &style_label_value, 0);
    lv_obj_align(acc_x_label, LV_ALIGN_BOTTOM_MID, 0, -15);

    lv_obj_t * acc_x_unit = lv_label_create(acc_x_card);
    lv_label_set_text(acc_x_unit, "Acc X (g)");
    lv_obj_add_style(acc_x_unit, &style_label_small, 0);
    lv_obj_align_to(acc_x_unit, acc_x_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);



    /* Gyro y */
    lv_obj_t * gyro_y_card = lv_obj_create(main_screen);
    lv_obj_set_size(gyro_y_card, 110, 70);
    lv_obj_clear_flag(gyro_y_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_style(gyro_y_card, &style_card, 0);
    lv_obj_align(gyro_y_card, LV_ALIGN_TOP_LEFT, 5, 115);

    gyro_y_label = lv_label_create(gyro_y_card);
    lv_label_set_text(gyro_y_label, "--");
    lv_obj_add_style(gyro_y_label, &style_label_value, 0);
    lv_obj_align(gyro_y_label, LV_ALIGN_BOTTOM_MID, 0, -15);

    lv_obj_t * gyro_y_unit = lv_label_create(gyro_y_card);
    lv_label_set_text(gyro_y_unit, "Gyro Y (deg/s)");
    lv_obj_add_style(gyro_y_unit, &style_label_small, 0);
    lv_obj_align_to(gyro_y_unit, gyro_y_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    /* Acc X */
    lv_obj_t * acc_y_card = lv_obj_create(main_screen);
    lv_obj_clear_flag(acc_y_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(acc_y_card, 110, 70);
    lv_obj_add_style(acc_y_card, &style_card, 0);
    lv_obj_align(acc_y_card, LV_ALIGN_TOP_RIGHT, -5, 115);

    acc_y_label = lv_label_create(acc_y_card);
    lv_label_set_text(acc_y_label, "--");
    lv_obj_add_style(acc_y_label, &style_label_value, 0);
    lv_obj_align(acc_y_label, LV_ALIGN_BOTTOM_MID, 0, -15);

    lv_obj_t * acc_y_unit = lv_label_create(acc_y_card);
    lv_label_set_text(acc_y_unit, "Acc Y (g)");
    lv_obj_add_style(acc_y_unit, &style_label_small, 0);
    lv_obj_align_to(acc_y_unit, acc_y_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);



    /* Gyro Z */
    lv_obj_t * gyro_z_card = lv_obj_create(main_screen);
    lv_obj_set_size(gyro_z_card, 110, 70);
    lv_obj_clear_flag(gyro_z_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_style(gyro_z_card, &style_card, 0);
    lv_obj_align(gyro_z_card, LV_ALIGN_TOP_LEFT, 5, 190);

    gyro_z_label = lv_label_create(gyro_z_card);
    lv_label_set_text(gyro_z_label, "--");
    lv_obj_add_style(gyro_z_label, &style_label_value, 0);
    lv_obj_align(gyro_z_label, LV_ALIGN_BOTTOM_MID, 0, -15);

    lv_obj_t * gyro_z_unit = lv_label_create(gyro_z_card);
    lv_label_set_text(gyro_z_unit, "Gyro Z (deg/s)");
    lv_obj_add_style(gyro_z_unit, &style_label_small, 0);
    lv_obj_align_to(gyro_z_unit, gyro_z_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    /* Acc Z */
    lv_obj_t * acc_z_card = lv_obj_create(main_screen);
    lv_obj_clear_flag(acc_z_card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(acc_z_card, 110, 70);
    lv_obj_add_style(acc_z_card, &style_card, 0);
    lv_obj_align(acc_z_card, LV_ALIGN_TOP_RIGHT, -5, 190);

    acc_z_label = lv_label_create(acc_z_card);
    lv_label_set_text(acc_z_label, "--");
    lv_obj_add_style(acc_z_label, &style_label_value, 0);
    lv_obj_align(acc_z_label, LV_ALIGN_BOTTOM_MID, 0, -15);

    lv_obj_t * acc_z_unit = lv_label_create(acc_z_card);
    lv_label_set_text(acc_z_unit, "Acc Z (g)");
    lv_obj_add_style(acc_z_unit, &style_label_small, 0);
    lv_obj_align_to(acc_z_unit, acc_z_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);


//    /* === کارت روشنایی === */
//    lv_obj_t * light_card = lv_obj_create(main_screen);
//    lv_obj_set_size(light_card, 220, 80);
//    lv_obj_add_style(light_card, &style_card, 0);
//    lv_obj_align(light_card, LV_ALIGN_TOP_MID, 0, 150);
//
//    lv_obj_t * light_icon = lv_label_create(light_card);
//    lv_label_set_text(light_icon, "Brightness");
//    lv_obj_add_style(light_icon, &style_label_title, 0);
//    lv_obj_align(light_icon, LV_ALIGN_TOP_LEFT, 15, 5);
//
//    /* مقدار درصد */
//    lv_obj_t * light_percent = lv_label_create(light_card);
//    char percent_buf[8];
//    sprintf(percent_buf, "%d%%", current_brightness);
//    lv_label_set_text(light_percent, percent_buf);
//    lv_obj_add_style(light_percent, &style_label_small, 0);
//    lv_obj_align(light_percent, LV_ALIGN_TOP_RIGHT, -15, 5);
//
//    /* اسلایدر روشنایی */
//    brightness_slider = lv_slider_create(light_card);
//    lv_slider_set_range(brightness_slider, 0, 100);
//    lv_slider_set_value(brightness_slider, current_brightness, LV_ANIM_OFF);
//    lv_obj_set_size(brightness_slider, 180, 8);
//    lv_obj_align(brightness_slider, LV_ALIGN_BOTTOM_MID, 0, -10);
//    lv_obj_add_style(brightness_slider, &style_slider, 0);
//    lv_obj_add_event_cb(brightness_slider, brightness_slider_event, LV_EVENT_VALUE_CHANGED, light_percent);

    /* === دکمه فن === */
    led_btn = lv_btn_create(main_screen);
    lv_obj_set_size(led_btn, 100, 40);
    lv_obj_set_style_bg_color(led_btn, COLOR_SURFACE, 0);
    lv_obj_set_style_border_width(led_btn, 1, 0);
    lv_obj_set_style_border_color(led_btn, COLOR_SECONDARY, 0);
    lv_obj_set_style_radius(led_btn, 20, 0);
    lv_obj_align(led_btn, LV_ALIGN_BOTTOM_LEFT, 5, -10);
    lv_obj_add_event_cb(led_btn, led_btn_event, LV_EVENT_CLICKED, NULL);

    led_label = lv_label_create(led_btn);
    lv_label_set_text(led_label, "LED Off");
    lv_obj_set_style_text_align(led_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(led_label);

    /* === دکمه تنظیمات === */
    settings_btn = lv_btn_create(main_screen);
    lv_obj_set_size(settings_btn, 100, 40);
    lv_obj_add_style(settings_btn, &style_button, 0);
    lv_obj_align(settings_btn, LV_ALIGN_BOTTOM_RIGHT, -5, -10);
    lv_obj_add_event_cb(settings_btn, settings_btn_event, LV_EVENT_CLICKED, NULL);

    lv_obj_t * settings_label = lv_label_create(settings_btn);
    lv_label_set_text(settings_label, "Settings");
    lv_obj_set_style_text_align(settings_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(settings_label);

    /* بارگذاری صفحه */
    lv_scr_load(main_screen);
}

/* ===== ساخت صفحه تنظیمات ===== */
void hmi_create_settings_screen(void)
{
    settings_screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(settings_screen, COLOR_BACKGROUND, 0);

    /* هدر */
    lv_obj_t * header = lv_obj_create(settings_screen);
    lv_obj_set_size(header, 240, 60);
    lv_obj_set_style_bg_color(header, COLOR_PRIMARY, 0);
    lv_obj_set_style_border_width(header, 0, 0);
    lv_obj_set_style_radius(header, 0, 0);
    lv_obj_align(header, LV_ALIGN_TOP_LEFT, 0, 0);

    lv_obj_t * header_title = lv_label_create(header);
    lv_label_set_text(header_title, "Settings");
    lv_obj_set_style_text_color(header_title, COLOR_TEXT_PRIMARY, 0);
    lv_obj_set_style_text_font(header_title, &lv_font_montserrat_18, 0);
    lv_obj_align(header_title, LV_ALIGN_CENTER, 0, 0);

    /* پروفایل‌ها */
    lv_obj_t * profiles_label = lv_label_create(settings_screen);
    lv_label_set_text(profiles_label, "Brightness Profile");
    lv_obj_add_style(profiles_label, &style_label_title, 0);
    lv_obj_align(profiles_label, LV_ALIGN_TOP_LEFT, 15, 80);

    const char * profiles[] = {"Day", "Night", "Auto"};

    for(int i = 0; i < 3; i++) {
        profile_btns[i] = lv_btn_create(settings_screen);
        lv_obj_set_size(profile_btns[i], 65, 55);
        lv_obj_set_style_bg_color(profile_btns[i], (i == 0) ? COLOR_PRIMARY : COLOR_SURFACE, 0);
        lv_obj_set_style_radius(profile_btns[i], 15, 0);
        lv_obj_set_style_border_width(profile_btns[i], (i == 0) ? 0 : 1, 0);
        lv_obj_set_style_border_color(profile_btns[i], COLOR_SECONDARY, 0);
        lv_obj_align(profile_btns[i], LV_ALIGN_TOP_LEFT, 15 + (i * 72), 125);
        lv_obj_add_event_cb(profile_btns[i], profile_btn_event, LV_EVENT_CLICKED, (void *)(uintptr_t)i);

        lv_obj_t * btn_label = lv_label_create(profile_btns[i]);
        lv_label_set_text(btn_label, profiles[i]);
        lv_obj_set_style_text_align(btn_label, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_center(btn_label);
    }

    /* اطلاعات دستگاه */
    lv_obj_t * info_card = lv_obj_create(settings_screen);
    lv_obj_set_size(info_card, 220, 80);
    lv_obj_add_style(info_card, &style_card, 0);
    lv_obj_align(info_card, LV_ALIGN_TOP_MID, 0, 210);

    lv_obj_t * info_title = lv_label_create(info_card);
    lv_label_set_text(info_title, "Device Info.");
    lv_obj_add_style(info_title, &style_label_small, 0);
    lv_obj_align(info_title, LV_ALIGN_TOP_LEFT, 12, 10);

    lv_obj_t * info_version = lv_label_create(info_card);
    lv_label_set_text(info_version, "Version: 1.0.0");
    lv_obj_add_style(info_version, &style_label_small, 0);
    lv_obj_align(info_version, LV_ALIGN_BOTTOM_LEFT, 12, -15);

    lv_obj_t * info_hw = lv_label_create(info_card);
    lv_label_set_text(info_hw, "STM32F429 | LVGL 8.4");
    lv_obj_add_style(info_hw, &style_label_small, 0);
    lv_obj_align(info_hw, LV_ALIGN_BOTTOM_RIGHT, -12, -15);

    /* دکمه برگشت */
    back_btn = lv_btn_create(settings_screen);
    lv_obj_set_size(back_btn, 200, 45);
    lv_obj_add_style(back_btn, &style_button_small, 0);
    lv_obj_align(back_btn, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_obj_add_event_cb(back_btn, back_btn_event, LV_EVENT_CLICKED, NULL);

    lv_obj_t * back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, "Back to Home");
    lv_obj_center(back_label);
}

/* ===== توابع به‌روزرسانی داده‌ها ===== */
void hmi_update_sensor_data(SensorData* data)
{
    char buf[16];
    sprintf(buf, "%.2f", data->gyro_x);
    lv_label_set_text(gyro_x_label, buf);

    sprintf(buf, "%.2f", data->acc_x);
    lv_label_set_text(acc_x_label, buf);

    sprintf(buf, "%.2f", data->gyro_y);
    lv_label_set_text(gyro_y_label, buf);

    sprintf(buf, "%.2f", data->acc_y);
    lv_label_set_text(acc_y_label, buf);

    sprintf(buf, "%.2f", data->gyro_z);
    lv_label_set_text(gyro_z_label, buf);

    sprintf(buf, "%.2f", data->acc_z);
    lv_label_set_text(acc_z_label, buf);
}

void hmi_update_brightness(uint8_t percent)
{
    if(percent > 100) percent = 100;
    current_brightness = percent;
    lv_slider_set_value(brightness_slider, percent, LV_ANIM_ON);
}

void hmi_update_time(uint8_t hour, uint8_t minute, uint8_t second)
{
    char buf[16];
    sprintf(buf, "%02d:%02d", hour, minute);
    lv_label_set_text(time_label, buf);
}

void hmi_update_led_status(bool status)
{
    led_status = status;
    if(led_status) {
        lv_obj_set_style_bg_color(led_btn, COLOR_SUCCESS, 0);
        lv_label_set_text(led_btn, "LED On");
    } else {
        lv_obj_set_style_bg_color(led_btn, COLOR_SURFACE, 0);
        lv_obj_set_style_border_width(led_btn, 1, 0);
        lv_label_set_text(led_btn, "LED Off");
    }
}
