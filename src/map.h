/**
 * map.h - 地图模块
 * 负责地图数据结构、加载和渲染
 */

#ifndef MAP_H
#define MAP_H

// 地块类型定义
#define TILE_EMPTY    0   // 空地
#define TILE_WALL     1   // 墙壁
#define TILE_TRAP     2   // 陷阱
#define TILE_TREASURE 3   // 宝藏

// 地块符号
#define CHAR_EMPTY    ' '
#define CHAR_WALL     'W'
#define CHAR_TRAP     'D'
#define CHAR_TREASURE 'T'
#define CHAR_PLAYER   'Y'

// 最大地图尺寸
#define MAX_MAP_WIDTH  50
#define MAX_MAP_HEIGHT 50

// 最大自定义关卡数
#define MAX_CUSTOM_LEVELS 3

// 宝藏位置结构
typedef struct {
    int x;
    int y;
    int found;  // 是否已找到
} TreasurePos;

// 地图结构
typedef struct {
    int width;                      // 地图宽度
    int height;                     // 地图高度
    int tiles[MAX_MAP_HEIGHT][MAX_MAP_WIDTH];  // 地块数组
    int start_x;                    // 起始位置 X
    int start_y;                    // 起始位置 Y
    TreasurePos treasures[20];      // 宝藏位置数组
    int treasure_count;             // 宝藏总数
    int treasures_remaining;        // 剩余宝藏数
} Map;

// * 核心函数

/**
 * 初始化地图结构
 */
void map_init(Map *map);

/**
 * 加载预设关卡
 * @param map 地图指针
 * @param level 关卡号 (1 或 2)
 * @return 成功返回 1，失败返回 0
 */
int map_load_level(Map *map, int level);

/**
 * 从标准输入读取自定义地图
 * @param map 地图指针
 * @return 成功返回 1，失败返回 0
 */
int map_load_custom(Map *map);

/**
 * 渲染地图到屏幕
 * @param map 地图指针
 * @param player_x 玩家 X 坐标
 * @param player_y 玩家 Y 坐标
 * @param stamina 当前消耗的体力值
 */
void map_render(const Map *map, int player_x, int player_y, int stamina);

/**
 * 获取指定位置的地块类型
 * @return 地块类型，越界返回 TILE_WALL
 */
int map_get_tile(const Map *map, int x, int y);

/**
 * 检查位置是否可通行
 * @return 可通行返回 1，不可通行返回 0
 */
int map_is_passable(const Map *map, int x, int y);

/**
 * 移除指定位置的宝藏
 * @return 成功返回 1，失败返回 0
 */
int map_remove_treasure(Map *map, int x, int y);

/**
 * 复制地图（用于撤销功能）
 */
void map_copy(Map *dest, const Map *src);

#endif // MAP_H
