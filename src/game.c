/**
 * game.c - 游戏核心逻辑实现
 */

#include <stdio.h>
#include <string.h>
#include "game.h"
#include "input.h"
#include "ui.h"

// * 内部辅助函数声明
static void player_init(Player *player, int x, int y);
static void record_move(Player *player, char direction);
static void apply_state(Game *game, const GameState *state);
static void capture_state(const Game *game, GameState *state, char move);

int game_init(Game *game, int level, int mode) {
    memset(game, 0, sizeof(Game));

    game->level = level;
    game->mode = mode;
    game->game_over = 0;
    game->end_reason = 0;

    // 加载地图
    if (!map_load_level(&game->map, level)) {
        return 0;
    }

    // 初始化玩家
    player_init(&game->player, game->map.start_x, game->map.start_y);

    // 初始化历史记录
    history_init(&game->history);

    // 保存初始状态
    game_save_state(game);

    return 1;
}

int game_init_custom(Game *game, const Map *custom_map, int mode) {
    memset(game, 0, sizeof(Game));

    game->level = -1;  // 自定义关卡
    game->mode = mode;
    game->game_over = 0;
    game->end_reason = 0;

    // 复制地图
    map_copy(&game->map, custom_map);

    // 初始化玩家
    player_init(&game->player, game->map.start_x, game->map.start_y);

    // 初始化历史记录
    history_init(&game->history);

    // 保存初始状态
    game_save_state(game);

    return 1;
}

static void player_init(Player *player, int x, int y) {
    player->x = x;
    player->y = y;
    player->stamina = 0;
    player->next_cost = 1;
    player->treasures_found = 0;
    player->path_len = 0;
    memset(player->path, 0, MAX_PATH_LEN);
}

int game_move(Game *game, char direction) {
    Player *player = &game->player;
    Map *map = &game->map;

    int dx = 0, dy = 0;
    char path_char = 0;

    switch (direction) {
        case DIR_UP:
            dy = -1;
            path_char = 'U';
            break;
        case DIR_DOWN:
            dy = 1;
            path_char = 'D';
            break;
        case DIR_LEFT:
            dx = -1;
            path_char = 'L';
            break;
        case DIR_RIGHT:
            dx = 1;
            path_char = 'R';
            break;
        case DIR_STAY:
            // 原地不动也消耗体力
            player->stamina += player->next_cost;
            // 检查是否在陷阱上
            if (map_get_tile(map, player->x, player->y) == TILE_TRAP) {
                player->next_cost = 2;
            } else {
                player->next_cost = 1;
            }
            return 1;
        default:
            return 0;
    }

    int new_x = player->x + dx;
    int new_y = player->y + dy;

    // 消耗体力（无论是否移动成功）
    player->stamina += player->next_cost;

    // 检查是否可通行
    if (!map_is_passable(map, new_x, new_y)) {
        // 撞墙，不移动但已消耗体力
        // 撞墙后重置体力消耗（因为没有进入陷阱）
        player->next_cost = 1;
        // 记录路径
        record_move(player, path_char);
        return 0;
    }

    // 移动成功
    player->x = new_x;
    player->y = new_y;

    // 记录路径
    record_move(player, path_char);

    // 检查是否在陷阱上
    if (map_get_tile(map, player->x, player->y) == TILE_TRAP) {
        player->next_cost = 2;
    } else {
        player->next_cost = 1;
    }

    return 1;
}

static void record_move(Player *player, char direction) {
    if (player->path_len < MAX_PATH_LEN - 1) {
        player->path[player->path_len++] = direction;
        player->path[player->path_len] = '\0';
    }
}

void game_check_treasure(Game *game) {
    Player *player = &game->player;
    Map *map = &game->map;

    // 检查上下左右四个方向
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    for (int i = 0; i < 4; i++) {
        int check_x = player->x + dx[i];
        int check_y = player->y + dy[i];

        if (map_get_tile(map, check_x, check_y) == TILE_TREASURE) {
            map_remove_treasure(map, check_x, check_y);
            player->treasures_found++;
        }
    }
}

int game_is_over(const Game *game) {
    return game->game_over;
}

void game_run_realtime(Game *game) {
    while (!game->game_over) {
        ui_clear_screen();
        map_render(&game->map, game->player.x, game->player.y, game->player.stamina);
        ui_print_controls(MODE_REALTIME);

        char ch = input_get_char();
        ch = input_to_upper(ch);

        if (ch == 'Q') {
            game->game_over = 1;
            game->end_reason = END_QUIT;
            break;
        }

        if (ch == 'Z') {
            // 撤销
            if (game_undo(game)) {
                // 撤销成功
            }
            continue;
        }

        if (ch == 'Y') {
            // 恢复
            if (game_redo(game)) {
                // 恢复成功
            }
            continue;
        }

        if (!input_is_valid_move(ch)) {
            ui_show_error("输入错误，请重新输入");
            continue;
        }

        // 保存状态（用于撤销）
        history_clear_future(&game->history);

        char direction = input_to_direction(ch);
        game_move(game, direction);
        game_check_treasure(game);

        // 保存移动后的状态
        game_save_state(game);

        // 检查是否找到所有宝藏
        if (game->map.treasures_remaining == 0) {
            game->game_over = 1;
            game->end_reason = END_COMPLETE;
        }
    }
}

void game_run_programming(Game *game) {
    ui_clear_screen();
    map_render(&game->map, game->player.x, game->player.y, game->player.stamina);
    ui_print_controls(MODE_PROGRAMMING);

    char sequence[MAX_PATH_LEN];
    int len = input_get_sequence(sequence, MAX_PATH_LEN);

    for (int i = 0; i < len; i++) {
        char ch = input_to_upper(sequence[i]);

        if (ch == 'Q') {
            game->game_over = 1;
            game->end_reason = END_QUIT;
            break;
        }

        if (!input_is_valid_move(ch)) {
            // 非法输入，终止程序
            game->game_over = 1;
            game->end_reason = END_INVALID;
            break;
        }

        char direction = input_to_direction(ch);
        game_move(game, direction);
        game_check_treasure(game);

        // 检查是否找到所有宝藏
        if (game->map.treasures_remaining == 0) {
            game->game_over = 1;
            game->end_reason = END_COMPLETE;
            break;
        }
    }

    // 如果执行完所有指令但还没结束，标记为按Q退出
    if (!game->game_over) {
        game->game_over = 1;
        game->end_reason = END_QUIT;
    }
}

void game_save_state(Game *game) {
    GameState state;
    capture_state(game, &state, 0);
    history_push(&game->history, &state);
}

static void capture_state(const Game *game, GameState *state, char move) {
    state->player_x = game->player.x;
    state->player_y = game->player.y;
    state->stamina = game->player.stamina;
    state->next_cost = game->player.next_cost;
    state->treasures_found = game->player.treasures_found;
    state->treasures_remaining = game->map.treasures_remaining;
    state->last_move = move;
    state->path_len = game->player.path_len;

    // 保存宝藏状态
    for (int i = 0; i < game->map.treasure_count; i++) {
        state->treasure_status[i] = game->map.treasures[i].found;
    }
}

static void apply_state(Game *game, const GameState *state) {
    game->player.x = state->player_x;
    game->player.y = state->player_y;
    game->player.stamina = state->stamina;
    game->player.next_cost = state->next_cost;
    game->player.treasures_found = state->treasures_found;
    game->map.treasures_remaining = state->treasures_remaining;
    game->player.path_len = state->path_len;

    // 恢复宝藏状态
    for (int i = 0; i < game->map.treasure_count; i++) {
        game->map.treasures[i].found = state->treasure_status[i];
        int x = game->map.treasures[i].x;
        int y = game->map.treasures[i].y;
        if (state->treasure_status[i]) {
            game->map.tiles[y][x] = TILE_EMPTY;
        } else {
            game->map.tiles[y][x] = TILE_TREASURE;
        }
    }
}

int game_undo(Game *game) {
    GameState *state = history_undo(&game->history);
    if (state == NULL) {
        return 0;
    }

    apply_state(game, state);

    // 路径也要恢复
    if (game->player.path_len > 0) {
        game->player.path_len--;
        game->player.path[game->player.path_len] = '\0';
    }

    return 1;
}

int game_redo(Game *game) {
    GameState *state = history_redo(&game->history);
    if (state == NULL) {
        return 0;
    }

    apply_state(game, state);

    // 路径恢复
    if (state->last_move != 0 && game->player.path_len < MAX_PATH_LEN - 1) {
        game->player.path[game->player.path_len++] = state->last_move;
        game->player.path[game->player.path_len] = '\0';
    }

    return 1;
}
