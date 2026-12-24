#include<stdio.h>
#include <windows.h> // API 사용을 위한 헤더

void gotoxy(int x, int y) {
    COORD Pos; // 커서의 좌표를 저장하는 구조체
    Pos.X = x;
    Pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}


void function()
{
    printf("haha \n");
}

int a = 3;
int function1(int a, int b)
{
    printf("haha = %d, %d \n", a, b);
    int c = a + b;

    return c;
}



char block_L[4][4] =
{
    {0,0,0,0},
    {0,1,0,0},
    {0,1,1,1},
    {0,0,0,0}
};



void make_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block_L[j][i] == 1)
            {
                gotoxy(i + x, j + y);
                printf("*");
            }
            else if (block_L[j][i] == 0)
            {
                gotoxy(i + x, j + y);
                printf("-");
            }
        }
    }
}



void delete_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block_L[j][i] == 1)
            {
                gotoxy(i + x, j + y);
                printf(" ");
            }
            else if (block_L[j][i] == 0)
            {
                gotoxy(i + x, j + y);
                printf(" ");
            }
        }
    }
}



void main()
{
    //function();
    //int aa = function1(3, 2);
    //printf("aa = %d \n", aa);

    //Sleep(2000);


////    gotoxy(0, 0);
//    printf("*");
//
//    Sleep(300);
//    printf("*");
//
//    Sleep(300);
//    printf("*");
//
//    Sleep(300);
//    printf("*");
//
//    Sleep(300);
//    printf("*");
//
//
//    //---------------------------
//    Sleep(300);
//    printf("\b");
//    printf(" ");
//
//    Sleep(300);
//    printf("\b\b");
//    printf(" ");

    //---------------------------
   /* for (int i = 0; i < 5; i++)
    {
        gotoxy(i, 0);

        printf("*");

        Sleep(300);
    }

    for (int i = 0; i < 5; i++)
    {
        gotoxy(4-i, 0);

        printf(" ");

        Sleep(300);
    }*/



    make_block(0,0);
    Sleep(1000);

    delete_block(0,0);
    make_block(0, 1);


	while (1);

}