/* hmi_styles.c */
#include "hmi_styles.h"

/* تعریف استایل‌ها */
lv_style_t style_card;
lv_style_t style_button;
lv_style_t style_button_small;
lv_style_t style_slider;
lv_style_t style_label_title;
lv_style_t style_label_value;
lv_style_t style_label_small;

void hmi_styles_init(void)
{
    /* === استایل کارت === */
    lv_style_init(&style_card);
    lv_style_set_bg_color(&style_card, COLOR_SURFACE);
    lv_style_set_border_width(&style_card, 0);
    lv_style_set_radius(&style_card, 16);
    lv_style_set_shadow_width(&style_card, 8);
    lv_style_set_shadow_color(&style_card, lv_color_hex(0x000000));
    lv_style_set_shadow_ofs_x(&style_card, 0);
    lv_style_set_shadow_ofs_y(&style_card, 4);


    /* === استایل دکمه اصلی === */
    lv_style_init(&style_button);
    lv_style_set_bg_color(&style_button, COLOR_PRIMARY);
    lv_style_set_bg_grad_color(&style_button, COLOR_SECONDARY);
    lv_style_set_bg_grad_dir(&style_button, LV_GRAD_DIR_HOR);
    lv_style_set_radius(&style_button, 25);
    lv_style_set_shadow_width(&style_button, 6);
    lv_style_set_shadow_color(&style_button, COLOR_PRIMARY);
    lv_style_set_shadow_opa(&style_button, LV_OPA_50);
    lv_style_set_border_width(&style_button, 0);
    lv_style_set_text_color(&style_button, COLOR_TEXT_PRIMARY);

    /* === استایل دکمه کوچک === */
    lv_style_init(&style_button_small);
    lv_style_set_bg_color(&style_button_small, lv_color_hex(0x2C2C2C));
    lv_style_set_radius(&style_button_small, 20);
    lv_style_set_border_width(&style_button_small, 1);
    lv_style_set_border_color(&style_button_small, COLOR_SECONDARY);
    lv_style_set_text_color(&style_button_small, COLOR_TEXT_PRIMARY);

    /* === استایل اسلایدر === */
    lv_style_init(&style_slider);
    lv_style_set_bg_color(&style_slider, lv_color_hex(0x3D3D3D));
    lv_style_set_border_width(&style_slider, 0);
    lv_style_set_radius(&style_slider, 8);

    /* === استایل عنوان === */
    lv_style_init(&style_label_title);
    lv_style_set_text_color(&style_label_title, COLOR_TEXT_PRIMARY);
    lv_style_set_text_font(&style_label_title, &lv_font_montserrat_20);

    /* === استایل مقدار بزرگ === */
    lv_style_init(&style_label_value);
    lv_style_set_text_color(&style_label_value, COLOR_SECONDARY);
    lv_style_set_text_font(&style_label_value, &lv_font_montserrat_28);

    /* === استایل متن کوچک === */
    lv_style_init(&style_label_small);
    lv_style_set_text_color(&style_label_small, COLOR_TEXT_SECONDARY);
    lv_style_set_text_font(&style_label_small, &lv_font_montserrat_12);
}
