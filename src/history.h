/**
 * history.h - 撤销/恢复模块
 * 负责游戏状态的历史记录管理
 */

#ifndef HISTORY_H
#define HISTORY_H

#include "map.h"

// 最大历史记录数
#define MAX_HISTORY 1000

// 游戏状态快照
typedef struct {
    int player_x;           // 玩家位置 X
    int player_y;           // 玩家位置 Y
    int stamina;            // 已消耗体力
    int next_cost;          // 下一步体力消耗
    int treasures_found;    // 已找到宝藏数
    int treasures_remaining; // 剩余宝藏数
    int treasure_status[20]; // 每个宝藏的状态
    char last_move;         // 这一步的移动方向
    int path_len;           // 路径长度
} GameState;

// 历史记录管理器
typedef struct {
    GameState states[MAX_HISTORY]; // 状态数组
    int count;              // 当前记录数
    int current;            // 当前位置（用于redo）
} History;

/**
 * 初始化历史记录
 */
void history_init(History *history);

/**
 * 保存当前游戏状态到历史记录
 * @param history 历史记录指针
 * @param state 要保存的状态
 */
void history_push(History *history, const GameState *state);

/**
 * 撤销操作，获取上一个状态
 * @param history 历史记录指针
 * @return 上一个状态的指针，如果没有历史则返回 NULL
 */
GameState* history_undo(History *history);

/**
 * 恢复操作，获取下一个状态
 * @param history 历史记录指针
 * @return 下一个状态的指针，如果没有可恢复的则返回 NULL
 */
GameState* history_redo(History *history);

/**
 * 清除当前位置之后的所有历史（用于新操作后）
 */
void history_clear_future(History *history);

/**
 * 检查是否可以撤销
 * @return 可以撤销返回 1，否则返回 0
 */
int history_can_undo(const History *history);

/**
 * 检查是否可以恢复
 * @return 可以恢复返回 1，否则返回 0
 */
int history_can_redo(const History *history);

#endif // HISTORY_H
