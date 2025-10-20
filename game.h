//包含头文件
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <windows.h>

//定义显示雷数组的行列数
#define ROW 9
#define COL 9
#define ROWS ROW + 2
#define COLS COL + 2
//定义难度
#define easy 10
#define normal 20
#define hard 30
#define expert 80

//声明函数
void Initboard(char board[ROWS][COLS], int row, int col, char set);
void Createmine(char board[ROWS][COLS], int row, int col, int level);
void Displayboard(char board[ROWS][COLS], int row, int col);
void Findmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int level);
int mine_count(char mine[ROWS][COLS], int x, int y);
void Searchmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int x, int y, int* win);
