/**
 * input.h - 输入处理模块
 * 负责键盘输入的获取和处理
 */

#ifndef INPUT_H
#define INPUT_H

// 移动方向定义
#define DIR_UP    'U'
#define DIR_DOWN  'D'
#define DIR_LEFT  'L'
#define DIR_RIGHT 'R'
#define DIR_STAY  'I'

// 特殊按键
#define KEY_QUIT   'Q'
#define KEY_UNDO   'Z'
#define KEY_REDO   'Y'
#define KEY_ENTER  13

// 输入模式
#define MODE_REALTIME    0
#define MODE_PROGRAMMING 1

/**
 * 获取单个字符输入（无需回车）
 * @return 读取的字符
 */
char input_get_char(void);

/**
 * 获取编程模式下的指令序列
 * @param buffer 存储指令的缓冲区
 * @param max_len 缓冲区最大长度
 * @return 实际读取的指令数
 */
int input_get_sequence(char *buffer, int max_len);

/**
 * 检查字符是否为有效的移动指令
 * @param c 输入字符
 * @return 有效返回 1，无效返回 0
 */
int input_is_valid_move(char c);

/**
 * 检查字符是否为有效的游戏控制指令（包括移动、退出、撤销等）
 * @param c 输入字符
 * @return 有效返回 1，无效返回 0
 */
int input_is_valid_control(char c);

/**
 * 将输入字符转换为标准方向
 * W/w -> U, S/s -> D, A/a -> L, D/d -> R, I/i -> I
 * @param c 输入字符
 * @return 标准方向字符，无效返回 0
 */
char input_to_direction(char c);

/**
 * 将字符转为大写
 */
char input_to_upper(char c);

#endif // INPUT_H
