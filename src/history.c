/**
 * history.c - 撤销/恢复模块实现
 */

#include <string.h>
#include "history.h"

void history_init(History *history) {
    memset(history, 0, sizeof(History));
    history->count = 0;
    history->current = -1;
}

void history_push(History *history, const GameState *state) {
    // 如果当前不在最后，清除后面的历史
    if (history->current < history->count - 1) {
        history->count = history->current + 1;
    }

    // 检查是否超出容量
    if (history->count >= MAX_HISTORY) {
        // 移动所有记录向前一位
        memmove(&history->states[0], &history->states[1],
                (MAX_HISTORY - 1) * sizeof(GameState));
        history->count = MAX_HISTORY - 1;
        history->current = history->count - 1;
    }

    // 添加新状态
    memcpy(&history->states[history->count], state, sizeof(GameState));
    history->count++;
    history->current = history->count - 1;
}

GameState* history_undo(History *history) {
    if (!history_can_undo(history)) {
        return NULL;
    }

    history->current--;
    return &history->states[history->current];
}

GameState* history_redo(History *history) {
    if (!history_can_redo(history)) {
        return NULL;
    }

    history->current++;
    return &history->states[history->current];
}

void history_clear_future(History *history) {
    if (history->current < history->count - 1) {
        history->count = history->current + 1;
    }
}

int history_can_undo(const History *history) {
    return history->current > 0;
}

int history_can_redo(const History *history) {
    return history->current < history->count - 1;
}
