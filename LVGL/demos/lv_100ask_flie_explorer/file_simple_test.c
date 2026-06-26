
/**
 * @file simple_test.c
 *
 */



/*********************
 *      INCLUDES
 *********************/
#include "file_simple_test.h"
#include "lv_100ask_file_explorer.h"
#if LV_100ASK_FILE_EXPLORER_SIMPLE_TEST != 0
#include <stdio.h>
/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/



/**********************
 *  STATIC PROTOTYPES
 **********************/
static void file_explorer_simple_test_event_handler(lv_event_t * e);
static lv_obj_t * selected_file_label=NULL;
extern char file_name_game[128];
/**********************
 *  STATIC VARIABLES
 **********************/


/**********************
 *      MACROS
 **********************/
 
/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_100ask_file_explorer_simple_test(void)
{
    lv_obj_t * file_explorer = lv_100ask_file_explorer_create(lv_scr_act());

#if LV_USE_FS_WIN32
    //跨磁盘访问要先设置 lv_conf.h 中的 LV_FS_WIN32_LETTER
    // [windows]打开某个磁盘的根目录
    //lv_100ask_file_explorer_open_dir(file_explorer, "D:");
    //lv_100ask_file_explorer_open_dir(file_explorer, "D:/100ask");
    lv_100ask_file_explorer_open_dir(file_explorer, "D:/100ask/tmp");

#if LV_100ASK_FILE_EXPLORER_QUICK_ACCESS
    // [windows]设置快速访问路径，跨磁盘访问要先设置 lv_conf.h 中的 LV_FS_WIN32_LETTER
    // 但是由于windows系统的权限问题，我们不能访问系统盘，这里只是给出示例，模拟windows资源管理器中的快速访问栏
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_HOME_DIR, "C:/Users/Public/Desktop");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_VIDEO_DIR, "C:/Users/Public/Videos");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_PICTURES_DIR, "C:/Users/Public/Pictures");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_MUSIC_DIR, "C:/Users/Public/Music");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_DOCS_DIR, "C:/Users/Public/Documents");
#endif

#else

#if defined(ESP_PLATFORM)
    lv_100ask_file_explorer_open_dir(file_explorer, "S:/");
#else
    // [linux]打开根目录
    lv_100ask_file_explorer_open_dir(file_explorer, "/");
#endif

#if LV_100ASK_FILE_EXPLORER_QUICK_ACCESS
    // [linux]设置快速访问路径
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_HOME_DIR, "/root");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_VIDEO_DIR, "/root/Videos");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_PICTURES_DIR, "/root/Pictures");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_MUSIC_DIR, "/root/Music");
    lv_100ask_file_explorer_set_quick_access_path(file_explorer, LV_100ASK_EXPLORER_DOCS_DIR, "/root/Documents");
#endif

#endif

    lv_obj_add_event_cb(file_explorer, file_explorer_simple_test_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
		
    lv_obj_t * label = lv_label_create(lv_scr_act());
    lv_label_set_text(label, "Choose NES game or 2048");
    lv_obj_align(label, LV_ALIGN_TOP_LEFT, 10, 10); // 距离左上角偏移 10px
		
		// 创建确认按钮
		lv_obj_t * btn_confirm = lv_btn_create(lv_scr_act());  // parent 是你的主界面对象
		lv_obj_set_size(btn_confirm, 100, 40);
		lv_obj_align(btn_confirm, LV_ALIGN_TOP_RIGHT, -10, 10); // 距离右上角偏移 (x=-10, y=10)

		// 设置按钮样式（蓝色背景 + 圆角）
		lv_obj_set_style_bg_color(btn_confirm, lv_color_hex(0xff96ff), LV_STATE_DEFAULT);
		lv_obj_set_style_radius(btn_confirm, 10, LV_STATE_DEFAULT);

		// 添加标签文本 "Confirm"
		lv_obj_t * label_confirm = lv_label_create(btn_confirm);
		lv_label_set_text(label_confirm, "Confirm");
		lv_obj_center(label_confirm);
		// 绑定点击事件
		lv_obj_add_event_cb(btn_confirm, confirm_event_handler, LV_EVENT_CLICKED, NULL);
		
	    // 创建新标签显示选中的文件名
    selected_file_label = lv_label_create(lv_scr_act());
    lv_label_set_text(selected_file_label, "Selected Game File");
		
    // 设置标签样式（优化后）
    lv_obj_set_style_bg_color(selected_file_label, lv_color_hex(0xF0F0F0), LV_STATE_DEFAULT);  // 浅灰色背景
    lv_obj_set_style_border_width(selected_file_label, 2, LV_STATE_DEFAULT);                 // 边框宽度
    lv_obj_set_style_border_color(selected_file_label, lv_color_hex(0xff96ff), LV_STATE_DEFAULT);  // 蓝色边框
    lv_obj_set_style_radius(selected_file_label, 8, LV_STATE_DEFAULT);                       // 圆角
    lv_obj_set_style_pad_all(selected_file_label, 10, LV_STATE_DEFAULT);                     // 内边距
    lv_obj_set_style_text_color(selected_file_label, lv_color_hex(0x333333), LV_STATE_DEFAULT);  // 文字颜色
    lv_obj_set_style_text_font(selected_file_label, &lv_font_montserrat_16, LV_STATE_DEFAULT);  // 字体大小

    // 添加阴影效果
    lv_obj_set_style_shadow_width(selected_file_label, 5, LV_STATE_DEFAULT);                 // 阴影宽度
    lv_obj_set_style_shadow_color(selected_file_label, lv_color_hex(0xDDDDDD), LV_STATE_DEFAULT);  // 阴影颜色
    lv_obj_set_style_shadow_ofs_x(selected_file_label, 2, LV_STATE_DEFAULT);              // 阴影水平偏移
    lv_obj_set_style_shadow_ofs_y(selected_file_label, 2, LV_STATE_DEFAULT);              // 阴影垂直偏移

    // 自动调整大小以适应内容
    lv_obj_set_size(selected_file_label, LV_SIZE_CONTENT, LV_SIZE_CONTENT);

    // 定位到确认按钮左侧
    lv_obj_align(selected_file_label, LV_ALIGN_TOP_RIGHT, -120, 10);  // -10 表示距离右侧 10 像素

}


/*=====================
 * Other functions
 *====================*/

/**********************
 *   STATIC FUNCTIONS
 **********************/


static void file_explorer_simple_test_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);

    if(code == LV_EVENT_VALUE_CHANGED) {
        char * cur_path =  lv_100ask_file_explorer_get_cur_path(obj);
        char * sel_fn = lv_100ask_file_explorer_get_sel_fn(obj);
        LV_LOG_USER("%s%s", cur_path, sel_fn);
    }
		
		    // 如果已有显示对象，先删除
    if (selected_file_label) {
        lv_obj_del(selected_file_label);
        selected_file_label = NULL;
    }
//		printf("Selected file: %s\n", file_name_game);
    // 创建新标签显示选中的文件名
    selected_file_label = lv_label_create(lv_scr_act());
    lv_label_set_text(selected_file_label, file_name_game);
		
    // 设置标签样式（优化后）
    lv_obj_set_style_bg_color(selected_file_label, lv_color_hex(0xF0F0F0), LV_STATE_DEFAULT);  // 浅灰色背景
    lv_obj_set_style_border_width(selected_file_label, 2, LV_STATE_DEFAULT);                 // 边框宽度
    lv_obj_set_style_border_color(selected_file_label, lv_color_hex(0xff96ff), LV_STATE_DEFAULT);  // 蓝色边框
    lv_obj_set_style_radius(selected_file_label, 8, LV_STATE_DEFAULT);                       // 圆角
    lv_obj_set_style_pad_all(selected_file_label, 10, LV_STATE_DEFAULT);                     // 内边距
    lv_obj_set_style_text_color(selected_file_label, lv_color_hex(0x333333), LV_STATE_DEFAULT);  // 文字颜色
    lv_obj_set_style_text_font(selected_file_label, &lv_font_montserrat_16, LV_STATE_DEFAULT);  // 字体大小

    // 添加阴影效果
    lv_obj_set_style_shadow_width(selected_file_label, 5, LV_STATE_DEFAULT);                 // 阴影宽度
    lv_obj_set_style_shadow_color(selected_file_label, lv_color_hex(0xDDDDDD), LV_STATE_DEFAULT);  // 阴影颜色
    lv_obj_set_style_shadow_ofs_x(selected_file_label, 2, LV_STATE_DEFAULT);              // 阴影水平偏移
    lv_obj_set_style_shadow_ofs_y(selected_file_label, 2, LV_STATE_DEFAULT);              // 阴影垂直偏移

    // 自动调整大小以适应内容
    lv_obj_set_size(selected_file_label, LV_SIZE_CONTENT, LV_SIZE_CONTENT);

    // 定位到确认按钮左侧
    lv_obj_align(selected_file_label, LV_ALIGN_TOP_RIGHT, -120, 10);  // -10 表示距离右侧 10 像素
}

#endif  /*SIMPLE_TEST*/
