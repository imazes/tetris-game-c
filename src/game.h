#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

/* ============== 游戏配置常量 ============== */
#define BOARD_WIDTH       10      /* 棋盘宽度(格子数) */
#define BOARD_HEIGHT      20      /* 棋盘高度(格子数) */
#define BOARD_HIDDEN_ROWS 2       /* 棋盘顶部隐藏区域(方块生成区上方) */
#define NUM_PIECES        7       /* 7种标准方块 */

/* 渲染用的额外列(右侧信息面板) */
#define INFO_WIDTH        12

/* ============== 类型定义 ============== */
typedef enum {
    PIECE_I = 0,
    PIECE_O,
    PIECE_T,
    PIECE_S,
    PIECE_Z,
    PIECE_J,
    PIECE_L
} PieceType;

typedef enum {
    GAME_RUNNING,     /* 游戏中 */
    GAME_PAUSED,      /* 暂停 */
    GAME_OVER,        /* 游戏结束 */
    GAME_QUIT         /* 退出 */
} GameState;

typedef struct {
    int x, y;                       /* 方块左上角在棋盘上的坐标 */
    PieceType type;                 /* 方块类型 */
    int rotation;                   /* 旋转状态(0~3) */
    int color;                      /* 颜色(配对ncurses颜色对) */
} Piece;

typedef struct {
    int  board[BOARD_HEIGHT + BOARD_HIDDEN_ROWS][BOARD_WIDTH]; /* 棋盘:0为空,>0为颜色 */
    int  total_lines;               /* 累计消除行数 */
    int  total_score;               /* 累计得分 */
    int  level;                     /* 当前等级 */
    int  cells_dropped_in_level;    /* 本等级已下落格子数(用于升级) */
    Piece current;                  /* 当前方块 */
    Piece next;                     /* 下一个方块(预览) */
    GameState state;                /* 游戏状态 */
} Game;

/* ============== 公开接口 ============== */
void game_init(Game *g);
void game_spawn_piece(Game *g);
bool game_move(Game *g, int dx, int dy);
bool game_rotate(Game *g);
void game_soft_drop(Game *g);
void game_hard_drop(Game *g);
int  game_clear_lines(Game *g);
bool game_is_over(const Game *g);
void game_update_level(Game *g, int cleared);

#endif /* GAME_H */
