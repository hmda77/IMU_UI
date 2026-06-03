/* hmi_styles.h */
#ifndef HMI_STYLES_H
#define HMI_STYLES_H

#include "lvgl.h"

/* رنگ‌های اصلی - پالت مدرن */
#define COLOR_PRIMARY    lv_color_hex(0x1A73E8)    /* آبی پررنگ */
#define COLOR_SECONDARY  lv_color_hex(0x03DAC6)    /* فیروزه‌ای */
#define COLOR_BACKGROUND lv_color_hex(0x121212)    /* تیره مات */
#define COLOR_SURFACE    lv_color_hex(0x1E1E1E)    /* سطح کارت */
#define COLOR_ERROR      lv_color_hex(0xCF6679)    /* قرمز خطا */
#define COLOR_SUCCESS    lv_color_hex(0x4CAF50)    /* سبز موفق */
#define COLOR_WARNING    lv_color_hex(0xFFC107)    /* زرد هشدار */
#define COLOR_TEXT_PRIMARY   lv_color_hex(0xFFFFFF)  /* سفید */
#define COLOR_TEXT_SECONDARY lv_color_hex(0xB0BEC5)  /* خاکستری روشن */

/* استایل‌های از پیش تعریف شده */
void hmi_styles_init(void);

/* استایل‌های آماده */
extern lv_style_t style_card;        /* کارت‌های گرد */
extern lv_style_t style_button;      /* دکمه اصلی */
extern lv_style_t style_button_small; /* دکمه کوچک */
extern lv_style_t style_slider;      /* اسلایدر مدرن */
extern lv_style_t style_label_title;  /* عنوان بزرگ */
extern lv_style_t style_label_value;  /* مقدار بزرگ */
extern lv_style_t style_label_small;  /* متن کوچک */

#endif
