/**
 * map.c - 地图模块实现
 */

#include <stdio.h>
#include <string.h>
#include "map.h"

// * 关卡 1 数据 (15x15)
static const int LEVEL1_WIDTH = 15;
static const int LEVEL1_HEIGHT = 15;
static const int LEVEL1_START_X = 1;
static const int LEVEL1_START_Y = 1;
static const int LEVEL1_DATA[15][15] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,1,0,0,0,0,0,0,0,1,0,0,0,1},
    {1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,1,0,0,0,1,0,1,0,0,0,1},
    {1,1,1,0,1,1,1,0,1,0,1,0,1,1,1},
    {1,0,1,0,1,0,0,0,1,0,1,0,0,0,1},
    {1,0,1,0,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,1,0,1,0,1,0,1,0,0,0,1},
    {1,0,1,1,1,0,1,0,1,0,1,0,1,0,1},
    {1,0,0,0,0,3,1,0,1,0,1,0,1,0,1},
    {1,1,1,1,1,1,1,0,1,0,1,0,1,1,1},
    {1,0,0,0,1,0,0,0,1,0,1,0,0,0,1},
    {1,0,1,1,1,0,1,0,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,1,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

// * 关卡 2 数据 (21x21)
static const int LEVEL2_WIDTH = 21;
static const int LEVEL2_HEIGHT = 21;
static const int LEVEL2_START_X = 1;
static const int LEVEL2_START_Y = 1;
static const int LEVEL2_DATA[21][21] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,1,2,2,0,1,0,0,0,0,2,0,2,0,0,1},
    {1,1,1,1,0,1,0,1,2,1,1,1,1,1,0,1,1,1,0,1,1},
    {1,0,2,0,1,0,0,2,1,0,0,2,0,0,1,0,0,2,1,0,1},
    {1,1,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,0,1,0,1},
    {1,0,0,0,2,0,1,0,0,0,0,0,1,2,1,0,0,0,1,0,1},
    {1,0,1,0,1,1,1,2,1,1,1,0,1,0,1,0,1,1,1,0,1},
    {1,0,1,0,1,0,0,0,1,2,1,0,0,0,1,0,1,0,0,0,1},
    {1,0,1,0,1,0,1,1,1,2,1,1,1,1,1,1,1,2,1,0,1},
    {1,0,1,0,1,0,0,0,0,0,0,2,2,0,0,0,1,0,1,0,1},
    {1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,2,1,0,1,0,1},
    {1,0,1,0,0,0,1,0,0,2,0,0,0,0,1,0,1,0,1,0,1},
    {1,0,1,1,1,1,1,0,1,1,1,0,1,0,1,0,1,0,1,0,1},
    {1,0,0,0,1,0,0,0,1,0,0,0,1,0,1,2,0,0,1,0,1},
    {1,0,1,0,1,0,1,1,1,2,1,1,1,0,1,1,1,1,1,0,1},
    {1,0,1,0,1,2,1,0,0,0,1,0,1,2,1,0,0,0,1,0,1},
    {1,0,1,0,1,0,1,1,1,0,1,0,1,0,1,0,1,1,1,0,1},
    {1,0,1,0,1,3,1,0,0,2,1,0,1,0,0,0,1,0,1,2,1},
    {1,0,1,0,1,0,1,2,1,0,1,2,1,1,1,1,1,0,1,0,1},
    {1,0,1,0,0,0,2,2,1,0,1,3,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

void map_init(Map *map) {
    memset(map, 0, sizeof(Map));
    map->width = 0;
    map->height = 0;
    map->treasure_count = 0;
    map->treasures_remaining = 0;
}

int map_load_level(Map *map, int level) {
    map_init(map);

    if (level == 1) {
        map->width = LEVEL1_WIDTH;
        map->height = LEVEL1_HEIGHT;
        map->start_x = LEVEL1_START_X;
        map->start_y = LEVEL1_START_Y;

        for (int y = 0; y < map->height; y++) {
            for (int x = 0; x < map->width; x++) {
                map->tiles[y][x] = LEVEL1_DATA[y][x];
                if (LEVEL1_DATA[y][x] == TILE_TREASURE) {
                    map->treasures[map->treasure_count].x = x;
                    map->treasures[map->treasure_count].y = y;
                    map->treasures[map->treasure_count].found = 0;
                    map->treasure_count++;
                }
            }
        }
        map->treasures_remaining = map->treasure_count;
        return 1;
    }
    else if (level == 2) {
        map->width = LEVEL2_WIDTH;
        map->height = LEVEL2_HEIGHT;
        map->start_x = LEVEL2_START_X;
        map->start_y = LEVEL2_START_Y;

        for (int y = 0; y < map->height; y++) {
            for (int x = 0; x < map->width; x++) {
                map->tiles[y][x] = LEVEL2_DATA[y][x];
                if (LEVEL2_DATA[y][x] == TILE_TREASURE) {
                    map->treasures[map->treasure_count].x = x;
                    map->treasures[map->treasure_count].y = y;
                    map->treasures[map->treasure_count].found = 0;
                    map->treasure_count++;
                }
            }
        }
        map->treasures_remaining = map->treasure_count;
        return 1;
    }

    return 0;
}

int map_load_custom(Map *map) {
    map_init(map);

    // 读取地图尺寸
    if (scanf("%d %d", &map->width, &map->height) != 2) {
        return 0;
    }

    if (map->width <= 0 || map->width > MAX_MAP_WIDTH ||
        map->height <= 0 || map->height > MAX_MAP_HEIGHT) {
        return 0;
    }

    // 读取起始位置
    if (scanf("%d %d", &map->start_x, &map->start_y) != 2) {
        return 0;
    }

    // 读取地图数据
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            int tile;
            if (scanf("%d", &tile) != 1) {
                return 0;
            }
            map->tiles[y][x] = tile;

            if (tile == TILE_TREASURE) {
                map->treasures[map->treasure_count].x = x;
                map->treasures[map->treasure_count].y = y;
                map->treasures[map->treasure_count].found = 0;
                map->treasure_count++;
            }
        }
    }

    map->treasures_remaining = map->treasure_count;
    return 1;
}

void map_render(const Map *map, int player_x, int player_y, int stamina) {
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            char ch;

            // 玩家位置优先显示
            if (x == player_x && y == player_y) {
                ch = CHAR_PLAYER;
            } else {
                int tile = map->tiles[y][x];
                switch (tile) {
                    case TILE_EMPTY:    ch = CHAR_EMPTY; break;
                    case TILE_WALL:     ch = CHAR_WALL; break;
                    case TILE_TRAP:     ch = CHAR_TRAP; break;
                    case TILE_TREASURE: ch = CHAR_TREASURE; break;
                    default:            ch = '?'; break;
                }
            }

            printf("%c ", ch);
        }
        printf("\n");
    }

    printf("体力消耗：%d\n", stamina);
}

int map_get_tile(const Map *map, int x, int y) {
    if (x < 0 || x >= map->width || y < 0 || y >= map->height) {
        return TILE_WALL;  // 越界视为墙
    }
    return map->tiles[y][x];
}

int map_is_passable(const Map *map, int x, int y) {
    int tile = map_get_tile(map, x, y);
    return tile != TILE_WALL;
}

int map_remove_treasure(Map *map, int x, int y) {
    if (map_get_tile(map, x, y) != TILE_TREASURE) {
        return 0;
    }

    map->tiles[y][x] = TILE_EMPTY;

    // 更新宝藏状态
    for (int i = 0; i < map->treasure_count; i++) {
        if (map->treasures[i].x == x && map->treasures[i].y == y) {
            map->treasures[i].found = 1;
            break;
        }
    }

    map->treasures_remaining--;
    return 1;
}

void map_copy(Map *dest, const Map *src) {
    memcpy(dest, src, sizeof(Map));
}
