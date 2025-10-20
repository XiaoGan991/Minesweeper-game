#include "game.h"
//!初始化
void Initboard(char board[ROWS][COLS], int row, int col, char set)
{
    int i = 0;
    int j = 0;
    for (i = 0; i < row; i++)
    {
        for (j = 0; j < col; j++)
        {
            board[i][j] = set;
        }
    }
}

//!随机生成雷
void Createmine(char board[ROWS][COLS], int row, int col, int level)
{
    int count = 0;
    switch (level)
    {
    case 1:
        count = easy;
        break;
    case 2:
        count = normal;
        break;
    case 3:
        count = hard;
        break;
    case 4:
        count = expert;
        break;

    default:
        break;
    }
    while (count)
    {
        int i = rand() % row;
        int j = rand() % col;
        if (board[i + 1][j + 1] == '0')
        {
            board[i + 1][j + 1] = '1';
            count--;
        }
    }
}

//!打印界面
void Displayboard(char board[ROWS][COLS], int row, int col)
{
    int i = 0;
    int j = 0;
    printf("-----minesweeper----\n");
    printf("   ");
    for (j = 1; j <= col; j++)
    {
        printf("%d ", j);
    }
    printf("\n");
    for (j = 0; j <= col; j++)
    {
        printf("--");
    }
    printf("\n");
    for (i = 1; i <= row; i++)
    {
        printf("%d| ", i);
        for (j = 1; j <= col; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("-----minesweeper----\n");
}


int mine_count(char mine[ROWS][COLS], int x, int y)
{
    return  mine[x - 1][y - 1] + mine[x][y - 1] + mine[x + 1][y - 1] +
        mine[x - 1][y] + mine[x + 1][y] +
        mine[x - 1][y + 1] + mine[x][y + 1] + mine[x + 1][y + 1] -
        8 * '0';
}

//!找到雷
void Findmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int level)
{
    int x = 0;
    int y = 0;
    int i = 1;
    int win = 0;
    int count1 = 0;
    switch (level)
    {
    case 1:
        count1 = easy;
        break;
    case 2:
        count1 = normal;
        break;
    case 3:
        count1 = hard;
        break;
    case 4:
        count1 = expert;
        break;

    default:
        break;
    }
    while (win < row * col - count1)
    {
        printf("please enter the position(0 0)->");
        scanf("%d %d", &x, &y);
        //判断输入坐标是否被占用
        Sleep(1000);
        system("cls");
        if (show[x][y] == '*')
        {
            //判断输入坐标范围是否合适
            if (x > 0 && x <= row && y > 0 && y <= col)
            {
                //开始扫雷
                //扫到雷了
                if (mine[x][y] == '1')
                {
                    printf("Game over!!You are blown up and killed\n");
                    Displayboard(mine, ROW, COL);
                    Displayboard(show, ROW, COL);
                    break;
                }
                //没扫到雷
                else
                {
                    /*
                    int count = 0;
                    count = mine_count(mine, x, y);
                    show[x][y] = count + '0';
                    Displayboard(show, ROW, COL);
                    win++;
                    */
                    Searchmine(mine, show, row, col, x, y, &win); //!成片扫雷的函数
                    Displayboard(show, ROW, COL);
                }
            }
            else
                printf("Input error!Location does not exist\n");
        }
        else
        {
            printf("Input error!Location does not exist\n");
        }
        // 标记雷的位置
        int n = 1;
        while (n)
        {
            printf("Whether to mark the location of the mine(0/1)->");
            scanf("%d", &i);
            switch (i)
            {
            case 1:
                printf("Please enter the position->");
                scanf("%d %d", &x, &y);
                show[x][y] = 'X';
                Displayboard(show, ROW, COL);
                break;
            case 0:
                break;
            }
            printf("whether to continue(0/1)->");
            scanf("%d", &n);
        }
        // 取消标记雷的位置
        int m = 1;
        while (m)
        {
            printf("Whether to unmark the location of the mine(0/1)->");
            scanf("%d", &i);
            switch (i)
            {
            case 1:
                printf("Please enter the position->");
                scanf("%d %d", &x, &y);
                show[x][y] = '*';
                Displayboard(show, ROW, COL);
                break;
            case 0:
                break;
            }
            printf("whether to continue(0/1)->");
            scanf("%d", &m);
        }
    }
    if (win == row * col - count1)
    {
        printf("Congratulations!!you've won!!\n");
    }

}

//!成片扫雷的函数
void Searchmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int x, int y, int* win)
{
    //坐标非法直接结束
    if (x<1 || x>row || y<1 || y>col)
        return;
    *win++;
    //计数
    int count = mine_count(mine, x, y) + '0';
    if (count == '0')
    {
        show[x][y] = ' ';
        int i = 0;
        int j = 0;
        for (i = -1;i <= 1;i++)
        {
            for (j = -1;j <= 1;j++)
            {
                int nx = x + i;
                int ny = y + j;
                if (show[nx][ny] == '*')
                    Searchmine(mine, show, row, col, nx, ny, win);
            }
        }
    }
    else
    {
        show[x][y] = count;
    }


}