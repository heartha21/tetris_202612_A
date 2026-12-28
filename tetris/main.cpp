#include<stdio.h>
#include <windows.h> // API 사용을 위한 헤더
#include <conio.h>


void gotoxy(int x, int y) {
    COORD Pos; // 커서의 좌표를 저장하는 구조체
    Pos.X = x;
    Pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

void setcolor(int text_color, int bg_color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), text_color + (bg_color << 4));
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


void func()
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

}



// bit : 1 과 0 => 8 bit(1 1 1 1_0 0 0 0) -> 1 byte -> 헥사(0xf0) : 16 bit
// 32bit 기준 (변수통 : 변수를 담는 공간 - 메모리) => char : 1 byte , short : 2 byte, int : 4 byte
char aaa = 3;
char bbb = 5;
char aaa_array[3] = { 1,2,3 }; // aaa_array[0] == 1, aaa_array[1] == 2, aaa_array[2] == 3

void func2(int a)
{
    // %d :정수, %c :문자, %s:문자열, %x:헥사, %p:포인터
    // \n : 줄내리기, \r:캐리지리턴, \b:back, \t: tap
    printf("aaa_array[0] = %d, %d \n", aaa_array[0], a);

    // 
    //for(a,b,c)
    //{
    //  d;
    //}
    // a : 초기값, b : 조건, c : 증감, d : 실행 : a -> b -> d, c -> b -> d, c -> b -> d, ...
    for (int i = 0; i < 3; i++)
    {
        if (i == 1)  // == , !=, >=, <= , >, < , &&, ||
        {
            printf("if : aaa_array[%d] = %d \n", i, aaa_array[i]);
        }
        else
        {
            printf("else : aaa_array[%d] = %d \n", i, aaa_array[i]);
        }
    }

    while (1);
}




char background[22][12] =
{
    {1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,1,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1}
};

char block_L[4][4] =
{
    {0,0,0,0},
    {0,1,0,0},
    {0,1,1,1},
    {0,0,0,0}
};


void make_background()
{
    for (int j = 0; j < 22; j++)
    {
        for (int i = 0; i < 12; i++)
        {
            if (background[j][i] == 1)
            {
                gotoxy(i, j);
                printf("*");
            }
            else if (background[j][i] == 0)
            {
                gotoxy(i, j);
                printf("-");
            }
        }
    }
}


void make_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block_L[j][i] == 1)
            {
                gotoxy(i + x, j + y);
                setcolor(4, 0);  // red color
                printf("*");
            }
            //else if (block_L[j][i] == 0)
            //{
            //    gotoxy(i + x, j + y);
            //    printf("-");
            //}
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
                setcolor(7, 0);  // gray color
                printf("-");
            }
            //else if (block_L[j][i] == 0)
            //{
            //    gotoxy(i + x, j + y);
            //    printf("-");
            //}
        }
    }
}

//setcolor(7, 0);  // blue color
int overlap_check(int x, int y)
{
    int overlap_count = 0;

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block_L[j][i] == 1 && background[j+y][i+x] == 1)
            {
                overlap_count++;
            }
        }
    }

    gotoxy(1, 25);
    printf("overlap_count = %d ", overlap_count);

    return overlap_count;
}


int x = 3;
int y = 1;
int count = 0;


void main()
{
    

    //------------------------------
    //func();
    //func2(3);
    //------------------------------
    //for (int i = 0; i < 10; i++)
    //{
    //    make_block(0, i);
    //    Sleep(1000);
    //    delete_block(0, i);
    //}
    //------------------------------

    make_background();

    //make_block(x, y);



    while (1)
    {
        //----------------------------------
        if (_kbhit()) 
        {
            char key = _getch();

            if (key == 'a')
            {
                delete_block(x, y);
                x--;
                make_block(x, y);
            }
            else if (key == 'd')
            {
                delete_block(x, y);
                x++;
                make_block(x, y);
            }
            else if (key == 's')
            {
                delete_block(x, y);
                y++;
                make_block(x, y);
            }
            else if (key == 'w')
            {
                delete_block(x, y);
                y--;
                make_block(x, y);
            }
        }
        //----------------------------------
        if (count == 100)
        {
            count = 0;


            //if (y < 18)
            {
                delete_block(x, y);
                y++;
                make_block(x, y);
            }

            overlap_check(x, y);
        }
        //----------------------------------
        count++;
        Sleep(10);
        //----------------------------------
    }




}