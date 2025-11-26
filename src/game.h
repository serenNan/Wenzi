/**
 * game.h - 游戏核心逻辑模块
 * 负责游戏主循环、移动逻辑、状态管理
 */

#ifndef GAME_H
#define GAME_H

#include "map.h"
#include "history.h"

// 游戏结束原因
#define END_QUIT       0  // 按 Q 退出
#define END_INVALID    1  // 编程模式下非法输入
#define END_COMPLETE   2  // 找到所有宝藏

// 路径最大长度
#define MAX_PATH_LEN 10000

// 玩家状态
typedef struct {
    int x;                  // 当前位置 X
    int y;                  // 当前位置 Y
    int stamina;            // 已消耗体力
    int next_cost;          // 下一步体力消耗（陷阱影响）
    int treasures_found;    // 已找到宝藏数
    char path[MAX_PATH_LEN]; // 行动路径记录
    int path_len;           // 路径长度
} Player;

// 游戏状态
typedef struct {
    int level;              // 关卡号
    int mode;               // 0=实时模式, 1=编程模式
    Map map;                // 地图
    Player player;          // 玩家状态
    History history;        // 历史记录（用于撤销/恢复）
    int game_over;          // 游戏结束标志
    int end_reason;         // 结束原因
} Game;

/**
 * 初始化游戏
 * @param game 游戏状态指针
 * @param level 关卡号
 * @param mode 游戏模式
 * @return 成功返回 1，失败返回 0
 */
int game_init(Game *game, int level, int mode);

/**
 * 使用自定义地图初始化游戏
 * @param game 游戏状态指针
 * @param custom_map 自定义地图
 * @param mode 游戏模式
 * @return 成功返回 1，失败返回 0
 */
int game_init_custom(Game *game, const Map *custom_map, int mode);

/**
 * 执行一次移动
 * @param game 游戏状态指针
 * @param direction 移动方向 (U/D/L/R/I)
 * @return 1=移动成功, 0=撞墙
 */
int game_move(Game *game, char direction);

/**
 * 检查并收集相邻宝藏
 * @param game 游戏状态指针
 */
void game_check_treasure(Game *game);

/**
 * 检查游戏是否结束
 * @return 结束返回 1，未结束返回 0
 */
int game_is_over(const Game *game);

/**
 * 运行实时模式游戏循环
 * @param game 游戏状态指针
 */
void game_run_realtime(Game *game);

/**
 * 运行编程模式游戏循环
 * @param game 游戏状态指针
 */
void game_run_programming(Game *game);

/**
 * 保存当前状态到历史记录
 */
void game_save_state(Game *game);

/**
 * 从历史记录恢复状态（撤销）
 * @return 成功返回 1，失败返回 0
 */
int game_undo(Game *game);

/**
 * 从历史记录恢复状态（恢复）
 * @return 成功返回 1，失败返回 0
 */
int game_redo(Game *game);

#endif // GAME_H
