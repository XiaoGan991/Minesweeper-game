#include "game.h"
int level = 0;
void manu1()
{
    printf("------------------------\n");
    printf("---------1.play---------\n");
    printf("---------2.exit---------\n");
    printf("------------------------\n");
}
void manu2()
{
    printf("------------------------\n");
    printf("---------1.easy---------\n");
    printf("---------2.normal-------\n");
    printf("---------3.hard---------\n");
    printf("---------4.expert-------\n");
    printf("------------------------\n");
}
void game()
{
    //创建二维数组标记雷的位置
    char mine[ROWS][COLS] = { '0' };
    //创建二维数组显示雷的个数
    char show[ROWS][COLS] = { '0' };
    //初始化数组
    Initboard(mine, ROWS, COLS, '0');
    Initboard(show, ROWS, COLS, '*');
    //随机生成雷
    Createmine(mine, ROW, COL, level);
    //打印界面
    //Displayboard(mine, ROW, COL);
    Displayboard(show, ROW, COL);
    Findmine(mine, show, ROW, COL, level);
}
int main()
{
    int input = 0;
    srand((unsigned int)time(NULL));
    do
    {
        manu1();
        printf("please choose->");
        scanf("%d", &input);
        Sleep(1000);
        system("cls");
        manu2();
        printf("please choose->");
        scanf("%d", &level);
        Sleep(1000);
        system("cls");
        switch (input)
        {
        case(1):
            printf("start game\n");
            game();
            break;
        case(0):
            printf("game over\n");
            break;
        default:
            break;
        }
    } while (input);
    return 0;
}