/**
 * main.c - 文字王国历险记 主程序
 *
 * 小黄的奇妙探险游戏
 * 使用 WASD 控制移动，找到所有宝藏！
 */

#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "map.h"
#include "ui.h"
#include "input.h"

// 全局变量：自定义关卡存储
static Map g_custom_maps[MAX_CUSTOM_LEVELS];
static int g_custom_count = 0;

/**
 * 处理新建定制关卡
 * @return 成功返回 1，失败返回 0
 */
static int handle_new_custom(void) {
    if (g_custom_count >= MAX_CUSTOM_LEVELS) {
        ui_show_error("已达到最大定制关卡数量！");
        ui_wait_key();
        return 0;
    }

    ui_custom_map_prompt();

    Map temp_map;
    if (!map_load_custom(&temp_map)) {
        ui_show_error("地图数据格式错误！");
        ui_wait_key();
        return 0;
    }

    // 预览地图
    ui_clear_screen();
    printf("地图预览：\n\n");
    map_render(&temp_map, temp_map.start_x, temp_map.start_y, 0);

    if (ui_ask_save_custom()) {
        map_copy(&g_custom_maps[g_custom_count], &temp_map);
        g_custom_count++;
        printf("\n关卡已保存！\n");
        ui_wait_key();
        return 1;
    }

    return 0;
}

/**
 * 运行一局游戏
 * @param level 关卡号 (1, 2, 或 -1 表示自定义)
 * @param custom_idx 自定义关卡索引（仅当 level == -1 时有效）
 */
static void run_game(int level, int custom_idx) {
    // 选择模式
    int mode = ui_mode_select();

    Game game;

    if (level > 0) {
        // 预设关卡
        if (!game_init(&game, level, mode)) {
            ui_show_error("加载关卡失败！");
            ui_wait_key();
            return;
        }
    } else {
        // 自定义关卡
        if (custom_idx < 0 || custom_idx >= g_custom_count) {
            ui_show_error("无效的定制关卡！");
            ui_wait_key();
            return;
        }
        if (!game_init_custom(&game, &g_custom_maps[custom_idx], mode)) {
            ui_show_error("加载定制关卡失败！");
            ui_wait_key();
            return;
        }
    }

    // 运行游戏
    if (mode == MODE_REALTIME) {
        game_run_realtime(&game);
    } else {
        game_run_programming(&game);
    }

    // 显示结算
    ui_show_result(&game);
    ui_wait_key();
}

/**
 * 主函数
 */
int main(void) {
    while (1) {
        int choice = ui_welcome_menu(g_custom_count);

        switch (choice) {
            case MENU_LEVEL1:
                run_game(1, -1);
                break;

            case MENU_LEVEL2:
                run_game(2, -1);
                break;

            case MENU_NEW_CUSTOM:
                handle_new_custom();
                break;

            case MENU_EXIT:
                printf("感谢游玩，再见！\n");
                return 0;

            default:
                // 自定义关卡
                if (choice >= MENU_CUSTOM_BASE &&
                    choice < MENU_CUSTOM_BASE + g_custom_count) {
                    int custom_idx = choice - MENU_CUSTOM_BASE;
                    run_game(-1, custom_idx);
                }
                break;
        }
    }

    return 0;
}
