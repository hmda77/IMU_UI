/*
 * ui_actions.h
 *
 *  Created on: 5 Jun 2026
 *      Author: Hamid
 */


#include "actions.h"
#include "ui.h"
#include "screens.h"

extern objects_t objects;
void action_go_to_main(lv_event_t *e) {
	lv_scr_load_anim(objects.ui_main, LV_SCR_LOAD_ANIM_FADE_ON, 300, 0, false);}

void action_go_to_page(lv_event_t *e) {
	lv_scr_load_anim(objects.ui_page, LV_SCR_LOAD_ANIM_FADE_ON, 300, 0, false);}
