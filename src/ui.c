/**
 * ui.c - 用户界面模块实现
 */

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "ui.h"
#include "input.h"

void ui_clear_screen(void) {
    system("cls");
}

int ui_welcome_menu(int custom_count) {
    int selected = 0;
    int total_options = 3 + custom_count;  // 关卡1, 关卡2, 定制关卡, 退出
    if (custom_count < MAX_CUSTOM_LEVELS) {
        total_options++;  // 还可以新建定制关卡
    }

    while (1) {
        ui_clear_screen();

        printf("    小黄的奇妙探险！\n\n");

        // 关卡1
        printf("    %s 开始第一关\n", (selected == 0) ? ">" : " ");
        // 关卡2
        printf("    %s 开始第二关\n", (selected == 1) ? ">" : " ");

        // 已保存的定制关卡
        for (int i = 0; i < custom_count; i++) {
            printf("    %s 开始定制关卡%d\n", (selected == 2 + i) ? ">" : " ", i + 1);
        }

        // 新建定制关卡选项
        int new_custom_idx = 2 + custom_count;
        if (custom_count < MAX_CUSTOM_LEVELS) {
            printf("    %s 定制关卡\n", (selected == new_custom_idx) ? ">" : " ");
        }

        // 退出选项
        int exit_idx = (custom_count < MAX_CUSTOM_LEVELS) ? new_custom_idx + 1 : new_custom_idx;
        printf("    %s 退出\n", (selected == exit_idx) ? ">" : " ");

        printf("\n    控制方法：按 W 向上移动，按 S 向下移动，按<Enter>选择。\n");

        char ch = input_get_char();
        ch = input_to_upper(ch);

        if (ch == 'W') {
            selected = (selected - 1 + total_options) % total_options;
        } else if (ch == 'S') {
            selected = (selected + 1) % total_options;
        } else if (ch == KEY_ENTER || ch == '\n') {
            // 返回选择
            if (selected == 0) return MENU_LEVEL1;
            if (selected == 1) return MENU_LEVEL2;
            if (selected >= 2 && selected < 2 + custom_count) {
                return MENU_CUSTOM_BASE + (selected - 2);
            }
            if (custom_count < MAX_CUSTOM_LEVELS && selected == new_custom_idx) {
                return MENU_NEW_CUSTOM;
            }
            return MENU_EXIT;
        }
    }
}

int ui_mode_select(void) {
    int selected = 0;

    while (1) {
        ui_clear_screen();

        printf("    请选择控制模式：\n");
        printf("    %s 0: 实时模式\n", (selected == 0) ? ">" : " ");
        printf("    %s 1: 编程模式\n", (selected == 1) ? ">" : " ");
        printf("\n    控制方法：按 W 向上移动，按 S 向下移动，按<Enter>选择。\n");

        char ch = input_get_char();
        ch = input_to_upper(ch);

        if (ch == 'W' || ch == 'S') {
            selected = 1 - selected;
        } else if (ch == KEY_ENTER || ch == '\n') {
            return selected;
        }
    }
}

void ui_show_result(const Game *game) {
    ui_clear_screen();

    // 第一行：结束原因
    switch (game->end_reason) {
        case END_QUIT:
            printf("小黄按下了 Q 键，结束了冒险。\n");
            break;
        case END_INVALID:
            printf("输入了非法指令，程序终止。\n");
            break;
        case END_COMPLETE:
            printf("恭喜你，小黄找到了所有宝藏！\n");
            break;
    }

    printf("\n");

    // 第二行：行动路径
    printf("行动路径：\n");
    if (game->player.path_len > 0) {
        for (int i = 0; i < game->player.path_len; i++) {
            printf("%c", game->player.path[i]);
            // 每 60 个字符换行
            if ((i + 1) % 60 == 0) {
                printf("\n");
            }
        }
        printf("\n");
    } else {
        printf("(无移动)\n");
    }

    // 第三行：消耗的体力
    printf("消耗的体力：%d\n", game->player.stamina);

    // 第四行：找到的宝箱数量
    printf("找到的宝箱的数量：%d\n", game->player.treasures_found);

    printf("\n<按任意键继续>\n");
}

void ui_wait_key(void) {
    input_get_char();
}

void ui_print_controls(int mode) {
    if (mode == MODE_REALTIME) {
        printf("控制方法：按W向上移动，按S向下移动，按A向左移动，按D向右移动，按I原地不动，按Q结束冒险，按Z撤销，按Y恢复\n");
    } else {
        printf("请输入指令序列（WASD移动，I原地不动，Q结束），然后按回车执行：\n");
    }
}

void ui_show_error(const char *message) {
    printf("%s\n", message);
}

void ui_custom_map_prompt(void) {
    ui_clear_screen();
    printf("请输入自定义地图数据：\n");
    printf("格式说明：\n");
    printf("  第一行：宽度 高度\n");
    printf("  第二行：起始X 起始Y\n");
    printf("  接下来：地图数据（0=空地, 1=墙, 2=陷阱, 3=宝藏）\n");
    printf("\n请开始输入：\n");
}

int ui_ask_save_custom(void) {
    printf("\n是否保存此关卡？(Y/N): ");
    char ch = input_get_char();
    ch = input_to_upper(ch);
    return (ch == 'Y');
}
