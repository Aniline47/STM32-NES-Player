
/**
 * @file simple_test.c
 *
 */



/*********************
 *      INCLUDES
 *********************/
#include "simple_test.h"

#if LV_100ASK_2048_SIMPLE_TEST != 0

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/



/**********************
 *  STATIC PROTOTYPES
 **********************/


/**********************
 *  STATIC VARIABLES
 **********************/


/**********************
 *      MACROS
 **********************/
extern uint8_t switch_flag;

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
static void game_2048_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj_2048 = lv_event_get_target(e);
    lv_obj_t * label = lv_event_get_user_data(e);
    
    if(code == LV_EVENT_VALUE_CHANGED) {
        if (lv_100ask_2048_get_best_tile(obj_2048) >= 2048)
            lv_label_set_text(label, "#00b329 YOU WIN! #");
        else if(lv_100ask_2048_get_status(obj_2048))
            lv_label_set_text(label, "# #ff0000 GAME OVER! #");
        else
            lv_label_set_text_fmt(label, "SCORE: #ff00ff %d #", lv_100ask_2048_get_score(obj_2048));
    }
}

static void new_game_btn_event_handler(lv_event_t * e)
{
    lv_obj_t * obj_2048 = lv_event_get_user_data(e);

    lv_100ask_2048_set_new_game(obj_2048);
}


void lv_100ask_2048_simple_test(void)
{
    /*Create 2048 game*/
    lv_obj_t * obj_2048 = lv_100ask_2048_create(lv_scr_act());
#if LV_FONT_MONTSERRAT_36    
    lv_obj_set_style_text_font(obj_2048, &lv_font_montserrat_36, 0);
#endif
    lv_obj_set_size(obj_2048, 400, 400);
//    lv_obj_center(obj_2048);
		lv_obj_align(obj_2048, LV_ALIGN_CENTER, 0, 20);

    /*Information*/
    lv_obj_t * label = lv_label_create(lv_scr_act());
    lv_label_set_recolor(label, true); 
    lv_label_set_text_fmt(label, "SCORE: #ff00ff %d #", lv_100ask_2048_get_score(obj_2048));
    lv_obj_align_to(label, obj_2048, LV_ALIGN_OUT_TOP_RIGHT, 0, -20);

    lv_obj_add_event_cb(obj_2048, game_2048_event_cb, LV_EVENT_ALL, label);

    /*New Game*/
    lv_obj_t * btn = lv_btn_create(lv_scr_act());
		lv_obj_set_size(btn, 100, 40); // 设置按钮大小
		lv_obj_set_style_bg_color(btn, lv_color_make(255, 150, 255), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_align(btn, LV_ALIGN_TOP_LEFT, 10, 70); // 距离左上角偏移 10px
    lv_obj_add_event_cb(btn, new_game_btn_event_handler, LV_EVENT_CLICKED, obj_2048);

    label = lv_label_create(btn);
    lv_label_set_text(label, "New Game");
    lv_obj_center(label);
		
		  /*********************************************************
     * 新增：蓝色 Menu 按钮，位于屏幕左上角
     ********************************************************/
    lv_obj_t * menu_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(menu_btn, 100, 40); // 设置按钮大小
    lv_obj_align(menu_btn, LV_ALIGN_TOP_LEFT, 10, 10); // 距离左上角偏移 10px

    // 设置背景颜色为蓝色
    lv_obj_set_style_bg_color(menu_btn, lv_color_make(255, 150, 255), LV_PART_MAIN | LV_STATE_DEFAULT);

    // 添加标签到按钮上
    lv_obj_t * menu_label = lv_label_create(menu_btn);
    lv_label_set_text(menu_label, "Menu");
    lv_obj_center(menu_label);

    // 添加点击事件回调
    lv_obj_add_event_cb(menu_btn, menu_btn_event_handler, LV_EVENT_CLICKED, NULL);
		
}


/*=====================
 * Other functions
 *====================*/
void menu_btn_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        LV_LOG_USER("Menu button clicked!");

				switch_flag=2;
    }
}
/**********************
 *   STATIC FUNCTIONS
 **********************/


#endif  /*SIMPLE_TEST*/
