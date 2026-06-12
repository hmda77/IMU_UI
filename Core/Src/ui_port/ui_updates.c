/*
 * ui_updates.c
 *
 *  Created on: 8 Jun 2026
 *      Author: Hamid
 */

#include <stdio.h>
#include "lvgl.h"
#include "ui.h"
#include "ui_updates.h"
#include "ui_vars.h"

static lv_chart_series_t *series_1, *series_2, *series_3;
static char buf[16];


void init_charts()
{
	lv_chart_set_update_mode(objects.ui_plot, LV_CHART_UPDATE_MODE_SHIFT);
	lv_chart_set_point_count(objects.ui_plot, 100);
	lv_chart_set_range(objects.ui_plot, LV_CHART_AXIS_PRIMARY_Y, -200, 200);
	lv_chart_set_type(objects.ui_plot, LV_CHART_TYPE_LINE);

	series_1 = lv_chart_add_series(objects.ui_plot, lv_palette_main(LV_PALETTE_RED), LV_CHART_AXIS_PRIMARY_Y);
	series_2 = lv_chart_add_series(objects.ui_plot, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);
	series_3 = lv_chart_add_series(objects.ui_plot, lv_palette_main(LV_PALETTE_BLUE), LV_CHART_AXIS_PRIMARY_Y);
}


void update_charts(int new_value_1, int new_value_2, int new_value_3)
{

    lv_chart_set_next_value(objects.ui_plot, series_1, new_value_1);
    lv_chart_set_next_value(objects.ui_plot, series_2, new_value_2);
    lv_chart_set_next_value(objects.ui_plot, series_3, new_value_3);
}

void set_imu_vars(MPU6050_Data_t *imu_data)
{
	sprintf(buf, "%.2f", imu_data->gyro_x);
	set_var_ui_x_gyro(buf);

	sprintf(buf, "%.2f", imu_data->gyro_y);
	set_var_ui_y_gyro(buf);

	sprintf(buf, "%.2f", imu_data->gyro_z);
	set_var_ui_z_gyro(buf);

	sprintf(buf, "%.2f", imu_data->acc_x);
	set_var_ui_x_acc(buf);

	sprintf(buf, "%.2f", imu_data->acc_y);
	set_var_ui_y_acc(buf);

	sprintf(buf, "%.2f", imu_data->acc_z);
	set_var_ui_z_acc(buf);
}
