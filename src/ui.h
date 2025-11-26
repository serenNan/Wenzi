/**
 * ui.h - 用户界面模块
 * 负责菜单显示、结算界面等
 */

#ifndef UI_H
#define UI_H

#include "game.h"

// 菜单选项定义
#define MENU_LEVEL1     0
#define MENU_LEVEL2     1
#define MENU_CUSTOM_BASE 2  // 自定义关卡从这里开始
#define MENU_NEW_CUSTOM 100 // 新建定制关卡
#define MENU_EXIT       -1

/**
 * 清空屏幕
 */
void ui_clear_screen(void);

/**
 * 显示欢迎界面并获取用户选择
 * @param custom_count 已保存的自定义关卡数量
 * @return 选择的菜单项
 */
int ui_welcome_menu(int custom_count);

/**
 * 显示控制模式选择界面
 * @return 0=实时模式, 1=编程模式
 */
int ui_mode_select(void);

/**
 * 显示游戏结算界面
 * @param game 游戏状态指针
 */
void ui_show_result(const Game *game);

/**
 * 等待用户按任意键
 */
void ui_wait_key(void);

/**
 * 打印游戏控制提示
 * @param mode 当前游戏模式
 */
void ui_print_controls(int mode);

/**
 * 显示错误提示
 * @param message 错误信息
 */
void ui_show_error(const char *message);

/**
 * 显示定制关卡输入提示
 */
void ui_custom_map_prompt(void);

/**
 * 询问是否保存定制关卡
 * @return 1=保存, 0=不保存
 */
int ui_ask_save_custom(void);

#endif // UI_H
