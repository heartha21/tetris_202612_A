#include<stdio.h>
#include <windows.h> 
#include <conio.h>



#include <string.h>
#define _CRT_SECURE_NO_WARNINGS


static volatile BOOL g_running = TRUE;
HANDLE hSerial;

void serial_read(const char* read_data)
{
    printf("read_data = %s \n", read_data);
}

DWORD WINAPI rx_thread(LPVOID param) {
    HANDLE hSerial = (HANDLE)param;
    char buf[256];
    DWORD bytesRead = 0;

    while (g_running) {
        if (ReadFile(hSerial, buf, sizeof(buf) - 1, &bytesRead, NULL)) {
            if (bytesRead > 0) {
                buf[bytesRead] = '\0';
                //printf("%s", buf);

                serial_read(buf);

                fflush(stdout);
            }
        }
        else {
            if (GetLastError() != ERROR_OPERATION_ABORTED) {
                break;
            }
        }
    }
    return 0;
}

HANDLE open_serial(const wchar_t* portName, DWORD baudRate) {
    wchar_t fullPath[64];
    swprintf(fullPath, 64, L"\\\\.\\%s", portName);

    HANDLE hSerial = CreateFileW(
        fullPath,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );
    if (hSerial == INVALID_HANDLE_VALUE) {
        return INVALID_HANDLE_VALUE;
    }

    DCB dcb = { 0 };
    dcb.DCBlength = sizeof(dcb);
    if (!GetCommState(hSerial, &dcb)) {
        CloseHandle(hSerial);
        return INVALID_HANDLE_VALUE;
    }

    dcb.BaudRate = baudRate;
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.Parity = NOPARITY;
    dcb.fDtrControl = DTR_CONTROL_ENABLE;
    dcb.fRtsControl = RTS_CONTROL_ENABLE;

    if (!SetCommState(hSerial, &dcb)) {
        CloseHandle(hSerial);
        return INVALID_HANDLE_VALUE;
    }

    COMMTIMEOUTS timeouts = { 0 };
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 50;
    timeouts.ReadTotalTimeoutMultiplier = 10;
    timeouts.WriteTotalTimeoutConstant = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;

    if (!SetCommTimeouts(hSerial, &timeouts)) {
        CloseHandle(hSerial);
        return INVALID_HANDLE_VALUE;
    }

    PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
    return hSerial;
}


void serial_func_init()
{
    const wchar_t* port = L"COM4";
    //DWORD baud = CBR_9600;
    DWORD baud = CBR_115200;

    hSerial = open_serial(port, baud);
    if (hSerial == INVALID_HANDLE_VALUE) {
        wprintf(L"포트 열기 실패: %s (에러 코드: %lu)\n", port, GetLastError());
        return;
    }
    else
    {
        printf("COM Port Open Succeeded !! \n");
    }

    //wprintf(L"%s (%lu bps) 연결됨. 종료하려면 /exit 입력\n", port, baud);
    wprintf(L"%s (%lu bps)\n", port, baud);

    HANDLE hThread = CreateThread(NULL, 0, rx_thread, hSerial, 0, NULL);
    if (!hThread) {
        CloseHandle(hSerial);
        return;
    }

    //char line[256];
    //while (fgets(line, sizeof(line), stdin) != NULL) 
    //{
    //    if (strncmp(line, "/exit", 5) == 0) {
    //        break;
    //    }
    //    DWORD len = (DWORD)strlen(line);
    //    DWORD written = 0;
    //    if (!WriteFile(hSerial, line, len, &written, NULL)) {
    //        printf("전송 실패 (에러 코드: %lu)\n", GetLastError());
    //    }
    //}

    ////char line[256];
    //DWORD len = (DWORD)strlen("haha");
    //DWORD written = 0;
    //if (!WriteFile(hSerial, "haha", len, &written, NULL)) {
    //    printf("전송 실패 (에러 코드: %lu)\n", GetLastError());
    //}

    //while (1);


}

void serial_write(const char* data)
{
    //char line[256];
    DWORD len = (DWORD)strlen((const char* )data);
    DWORD written = 0;
    if (!WriteFile(hSerial, data, len, &written, NULL)) {
        printf("serial failed (error code: %lu)\n", GetLastError());
    }
}



void serial_func_close()
{
    g_running = FALSE;
    CancelIoEx(hSerial, NULL);
    //WaitForSingleObject(hThread, 2000);
    //CloseHandle(hThread);
    CloseHandle(hSerial);
}













void gotoxy(int x, int y) {
    COORD Pos;
    Pos.X = x;
    Pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

void setcolor(int text_color, int bg_color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), text_color + (bg_color << 4));
}


void caculate_score(int score);


//int x = 3;
//int y = 1;

//int count = 0;
//int rotate = 0;
//int which_block = 0;
///*char color_array[block_number_counting] = { 4,9,2,5,6,3,8 }; */
//// 4 : 어두운 빨강, 9 : 밝은 파랑,           2 : 어두운 초록, 5 : 어두운 보라, 
//// 6 : 어두운 노랑, 3 : 어두운 하늘(청록색), 8 : 어두운 회색
//int total_score = 0;
//int preview_block_num = 1;
//int overlap_check_for_ghost = 1;

const int block_number_counting = 4;
char color_array[block_number_counting] = { 4,9,2,5 };

//int prev_x = 0;
//int prev_rotate = 0;
//int prev_ghost_y = 0;

//--------------------------------
struct ghost_variable
{
    int prev_x;
    int prev_rotate;
    int prev_ghost_y;
};

//struct ghost_variable ghost_var;
//--------------------------------
typedef struct
{
    int x;
    int y;
} position_x_y;

//position_x_y pos_x_y;
//--------------------------------
typedef struct 
{
    int count;
    int rotate;
    int which_block;
    int total_score;
    int preview_block_num;
    int overlap_check_for_ghost;
}block_variable;

//block_variable block_var;
//--------------------------------
typedef struct
{
    struct ghost_variable ghost_var;
    position_x_y pos_x_y;
    block_variable block_var;
}global_variable;

global_variable global_var;
//--------------------------------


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
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1}
};

//char block_L[4][4] =
//{
//    {0,0,0,0},
//    {0,1,0,0},
//    {0,1,1,1},
//    {0,0,0,0}
//};

// 3차원 배열 : block_L[회전][가로줄][세로줄]
//char block_L[4][4][4] = {
//    {
//        {0,0,0,0},
//        {0,1,0,0},
//        {0,1,1,1},
//        {0,0,0,0}
//    },
//    {
//        {0,0,0,0},
//        {0,1,1,0},
//        {0,1,0,0},
//        {0,1,0,0}
//    },
//    {
//        {0,0,0,0},
//        {1,1,1,0},
//        {0,0,1,0},
//        {0,0,0,0}
//    },
//    {
//        {0,0,1,0},
//        {0,0,1,0},
//        {0,1,1,0},
//        {0,0,0,0}
//    }};


// 4차원 배열 : block_L[블락종류][회전][가로줄][세로줄]
char block[block_number_counting][4][4][4] = {
// 블락 L 
{
    {
        {0,0,0,0},
        {0,1,0,0},
        {0,1,1,1},
        {0,0,0,0}
    },
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,0,0},
        {0,1,0,0}
    },
    {
        {0,0,0,0},
        {1,1,1,0},
        {0,0,1,0},
        {0,0,0,0}
    },
    {
        {0,0,1,0},
        {0,0,1,0},
        {0,1,1,0},
        {0,0,0,0}
    } 
},

// 블락 ㅁ 자
{
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    }
},

// 블락 1 자
{
    {
        {0,0,1,0},
        {0,0,1,0},
        {0,0,1,0},
        {0,0,1,0}
    },
    {
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0}
    },
    {
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0}
    },
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    }
},


// 블락 ㅗ 자
{
    {
        {0,0,0,0},
        {0,0,1,0},
        {0,1,1,1},
        {0,0,0,0}
    },
    {
        {0,0,0,0},
        {0,1,0,0},
        {0,1,1,0},
        {0,1,0,0}
    },
    {
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,0},
        {0,1,0,0}
    },
    {
        {0,0,0,0},
        {0,1,0,0},
        {1,1,0,0},
        {0,1,0,0}
    }
}

};



void make_background()
{
    for (int j = 0; j < 22; j++) // j : background 가로 22 줄을 실행하기 위한 for문  
    {
        for (int i = 0; i < 12; i++) // i : background 세로 12줄을 실행하기 위한 for문
        {
            if (background[j][i] > 1)  // background 값이 1 이면 "*"을 출력한다.
            {
                gotoxy(i, j);
                setcolor(background[j][i], 0);
                printf("*");
// 
                //if (background[j][i] == 2)
                //{
                //    gotoxy(i, j);
                //    setcolor(4, 0);  // 4 : red
                //    printf("*");
                //}
                //else if (background[j][i] == 3)
                //{
                //    gotoxy(i, j);
                //    setcolor(9, 0);  // 9 : blue
                //    printf("*");
                //}
                //else if (background[j][i] == 4)
                //{
                //    gotoxy(i, j);
                //    setcolor(2, 0);  // 2 : green
                //    printf("*");
                //}
                //else
                //{
                //    gotoxy(i, j);
                //    setcolor(7, 0);
                //    printf("*");
                //}
            }
            else if (background[j][i] == 1)  // background 값이 0 이면 "-"을 출력한다.
            {
                gotoxy(i, j);
                setcolor(7, 0);
                printf("*");
            }
            else if (background[j][i] == 0)  // background 값이 0 이면 "-"을 출력한다.
            {
                gotoxy(i, j);
                setcolor(7, 0);
                printf("-");
            }
        }
    }
}

void make_background_value()
{
    for (int j = 0; j < 22; j++)
    {
        for (int i = 0; i < 12; i++)
        {
            if (background[j][i] > 0)
            {
                if ((i > 0 && i < 11) && (j > 0 && j < 21))
                {
                    setcolor(background[j][i], 0);
                    gotoxy(i + 15, j);
                    printf("%d", background[j][i]);

                    //if (background[j][i] == 2)
                    //{
                    //    setcolor(4, 0);  // 4 : red
                    //    gotoxy(i + 15, j);
                    //    printf("2");
                    //}
                    //else if (background[j][i] == 3)
                    //{
                    //    setcolor(9, 0);  // 9 : blue
                    //    gotoxy(i + 15, j);
                    //    printf("3");
                    //}
                    //else if (background[j][i] == 4)
                    //{
                    //    setcolor(2, 0);  // 2 : green
                    //    gotoxy(i + 15, j);
                    //    printf("4");
                    //}
                }
                else
                {
                    setcolor(7, 0);
                    gotoxy(i + 15, j);
                    printf("1");
                }
            }
            else
            {
                setcolor(7, 0);
                gotoxy(i + 15, j);
                printf("0");
            }
        }
    }
}


// 테트리스 블락을 출력하기 위한 함수
void make_block(int x, int y) // x, y : 백그라운드에서 블락 제일 왼쪽/위를 가리키는 위치 값
{
    for (int j = 0; j < 4; j++) // j : 가로줄 출력
    {
        for (int i = 0; i < 4; i++) // i : 세로줄 출력
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1)
            {
                gotoxy(i + x, j + y);
                setcolor(color_array[global_var.block_var.which_block], 0);  // red color
                printf("*");
// 
                //if (which_block == 0)
                //{
                //    gotoxy(i + x, j + y);
                //    setcolor(4, 0);  // red color
                //    printf("*");
                //}
                //else if (which_block == 1)
                //{
                //    gotoxy(i + x, j + y);
                //    setcolor(9, 0);  // blue color
                //    printf("*");
                //}
                //else if (which_block == 2)
                //{
                //    gotoxy(i + x, j + y);
                //    setcolor(2, 0);  // green color
                //    printf("*");
                //}
            }
            //else if (block[which_block][rotate][j][i] == 0)
            //{
            //    gotoxy(i + x, j + y);
            //    printf("-");
            //}
        }
    }

}


// 블락을 지우는 함수
void delete_block(int x, int y)
{
    // 현재 x 값을 이전 x 값으로 사용하기 위해서 저장해 둔다.
    global_var.ghost_var.prev_x = x;
    global_var.ghost_var.prev_rotate = global_var.block_var.rotate;

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1)
            {
                if (background[j + y][i + x] != 1)
                {
                    gotoxy(i + x, j + y);
                    setcolor(7, 0);  // 7 : gray color
                    printf("-");
                }
                else
                {
                    gotoxy(i + x, j + y);
                    setcolor(7, 0);  // 7 : gray color
                    printf("*");
                }
            }
            //else if (block[which_block][rotate][j][i] == 0)
            //{
            //    gotoxy(i + x, j + y);
            //    printf("-");
            //}
        }
    }
}


void make_ghost_block(int x, int y) // x, y : 백그라운드에서 블락 제일 왼쪽/위를 가리키는 위치 값
{
    global_var.ghost_var.prev_ghost_y = y;

    for (int j = 0; j < 4; j++) // j : 가로줄 출력
    {
        for (int i = 0; i < 4; i++) // i : 세로줄 출력
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1)
            {
                gotoxy(i + x, j + y);
                setcolor(8, 0);  // red color
                printf("*");
            }

        }
    }
}


// 블락을 지우는 함수
void delete_ghost_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][global_var.ghost_var.prev_rotate][j][i] == 1)
            {
                if (background[j + y][i + x] == 0)
                {
                    gotoxy(i + x, j + y);
                    setcolor(7, 0);  // 7 : gray color
                    printf("-");
                }
            }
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
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1 && background[j+y][i+x] > 0)
            {
                overlap_count++;

                //gotoxy(i + x, j + y);
                //setcolor(9, 0); // 9 : 밝은 blue
                //printf("*");
            }
        }
    }

    //gotoxy(1, 25);
    //printf("overlap_count = %d ", overlap_count);

    return overlap_count;
}

int overlap_check_rotate(int x, int y, int rotate)
{
    int overlap_count = 0;
    int rotate_temp = rotate;

    rotate_temp++;
    if (rotate_temp == 4)
    {
        rotate_temp = 0;
    }

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][rotate_temp][j][i] == 1 && background[j + y][i + x] > 1)
            {
                overlap_count++;
            }
        }
    }

    return overlap_count;
}


// insert_block : 블락값 1을 백그라운드 배열에 집어넣는다.
void insert_block(int x, int y)
{
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[global_var.block_var.which_block][global_var.block_var.rotate][j][i] == 1) // 블락값이 1 이면
            {
                background[j + y][i + x] = color_array[global_var.block_var.which_block]; // x/y 를 기준으로 하는 i/j 위치에 값을 넣는다.

                //if (which_block == 0)
                //{
                //    background[j + y][i + x] = 2; // x/y 를 기준으로 하는 i/j 위치에 값을 넣는다.
                //}
                //else if (which_block == 1)
                //{
                //    background[j + y][i + x] = 3; // x/y 를 기준으로 하는 i/j 위치에 값을 넣는다.
                //}
                //else if (which_block == 2)
                //{
                //    background[j + y][i + x] = 4; // x/y 를 기준으로 하는 i/j 위치에 값을 넣는다.
                //}
            }
        }
    }
}


void line_check(int line_num)
{
    int block_number_in_line = 0;

    // 20번줄(line_num) 10 개를 체크해서 별이 몇 개인지 counting 한다.
    for (int i = 0; i < 10; i++)
    {
        if (background[line_num][i + 1] > 1)
        {
            block_number_in_line++;
        }
    }

    if (block_number_in_line == 10)  // 만약에 한 줄에 별이 모두 차 있으면
    {
        //----------------------------
        // 그 줄(20번줄) 위의 모든 줄을 copy 한다.(19 번줄->20 번줄, 18번줄->19번줄, ...) 
        for (int j = line_num; j > 1; j--)
        {
            // 위(19번)의 줄의 10개 값을 아래 줄(20번줄)에 모두 복사한다. 
            for (int i = 0; i < 10; i++)
            {
                background[j][i + 1] = background[j-1][i + 1];
            }
        }
        //----------------------------
        // 백그라운드와 백그라운드 값을 다시 업데이트한다.
        make_background();
        make_background_value();
        //----------------------------
        // 점수 : 한 줄 없앨 때 10 점 가산점.
        global_var.block_var.total_score += 10;
        caculate_score(global_var.block_var.total_score);
    }
}


void caculate_score(int score)
{
    gotoxy(0, 25);
    printf("Total Score = %d", score);
}


void preview_block()
{
    for (int j = 0; j < 4; j++) // j : 가로줄 출력
    {
        for (int i = 0; i < 4; i++) // i : 세로줄 출력
        {
            if (block[global_var.block_var.preview_block_num][0][j][i] == 1)
            {
                gotoxy(30 + i, 0 + j);
                setcolor(color_array[global_var.block_var.preview_block_num], 0);  // red color
                printf("*");  
            }
            else if (block[global_var.block_var.preview_block_num][0][j][i] == 0)
            {
                gotoxy(30 + i, 0 + j);
                setcolor(7, 0);  
                printf("-");
            }
        }
    }
}


int find_y_for_ghost_block(int x, int y)
{
    int overlap_check_for_ghost = 1;

    while (1)
    {
        int overlap_count = overlap_check(x, y + overlap_check_for_ghost); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
        if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
        {
            overlap_check_for_ghost++;
        }
        else
        {
            overlap_check_for_ghost--;

            break;
        }
    }

    return overlap_check_for_ghost;
}

// 제일 밑의 줄을 하나 추가하고 모든 줄을 위로 올리는 함수.
char temp_background_line[10] = {1,1,0,1,1,1,0,1,1,0};
void insert_line()
{
    for (int j = 1; j < 20; j++) 
    {
        for (int i = 0; i < 10; i++) 
        {
            background[j][i] = background[j+1][i];
        }
    }

    for (int i = 0; i < 10; i++)
    {
        background[20][i] = temp_background_line[i];
    }

    make_background();
    make_background_value();
}


void ghost_block(int x, int y)
{
    delete_ghost_block(global_var.ghost_var.prev_x, global_var.ghost_var.prev_ghost_y);
    int overlap_check_for_ghost_after = find_y_for_ghost_block(x, y);
    make_ghost_block(x, y + overlap_check_for_ghost_after);
}

void init_func()
{
    global_var.pos_x_y.x = 3;
    global_var.pos_x_y.y = 1;

    global_var.block_var.count = 0;
    global_var.block_var.rotate = 0;
    global_var.block_var.which_block = 0;
    global_var.block_var.total_score = 0;
    global_var.block_var.preview_block_num = 1;
    global_var.block_var.overlap_check_for_ghost = 1;
 }

void pointer_func()
{
    char bb = 3;
    char* aa;

    aa = &bb;
    char cc;
    cc = *aa;

    printf("bb = %d, aa = %p, cc = %d \n", bb, aa, cc);

    //-----------------------------------------------------
    // 1차원 배열과 포인터 관계
    char aaa[3] = { 1,2,3 };
    printf("aaa = %p aaa[0] = %d, aaa[1] = %d \n", aaa, *(aaa + 0), *(aaa + 1));

    int bbb[3] = { 4,5,7 };
    printf("bbb = %p, bbb[0] = %d, bbb[1] = %d \n", bbb, *(bbb + 0), *(bbb + 1));
    printf("bbb[1] = %d(%d), bbb[2] = %d(%d) \n", bbb[1], *(bbb + 1), bbb[2], *(bbb + 2));

    //-----------------------------------------------------
    // 2차원 배열과 포인터의 관계
    int ccc[2][3] = {
        {1,2,3},
        {4,5,6}
    };

    printf("ccc[0][1] = %d , *(ccc[0] + 1) = %d , *(*(ccc+0) + 1) = %d \n", ccc[0][1], *(ccc[0] + 1), *(*(ccc + 0) + 1));

    //-----------------------------------------------------
    // 3차원 배열과 포인터와의 관계

    char ddd[2][2][3] = {
        {
            {1,2,3},
            {4,5,6}
        },

        {
            {7,8,9},
            {'a','b','c'}
        }
    };

    printf("ddd[0][1][1] = %d , *(ddd[0][1] + 1) = %d \n", ddd[0][1][1], *(ddd[0][1] + 1));
    printf("ddd[1][1][2] = %c, *(ddd[1][1] + 2) = %c \n", ddd[1][1][2], *(ddd[1][1] + 2));
    printf("*(ddd[1][1] + 2) = %c , *(*(ddd[1]+1) + 2) = %c \n", *(ddd[1][1] + 2), *(*(ddd[1] + 1) + 2));
    printf("*(ddd[1][1] + 2) = %c , *(*(ddd[1]+1) + 2) = %c \n", *(ddd[1][1] + 2), *(*(ddd[1] + 1) + 2));
    printf("*(*(ddd[1]+1) + 2) = %c, *(*(*(ddd+1)+1) + 2) = %c \n", *(*(ddd[1] + 1) + 2), *(*(*(ddd + 1) + 1) + 2));

    while (1);

}


void main()
{
    //------------------------------
    init_func();

    //pointer_func();

    //serial_func_init();
    ////const char* serial_data = "hoha";
    //serial_write("haha");

    //while (1);
    //------------------------------
    make_background();
    make_background_value();
    preview_block();
    caculate_score(0);
    //------------------------------
    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
    //int overlap_check_for_ghost_after = find_y_for_ghost_block(x, y);
    //make_ghost_block(x, y + overlap_check_for_ghost_after);
    //------------------------------

    while (1)
    {
        //----------------------------------
        if (_kbhit()) 
        {
            char key = _getch();

            if (key == 'a')
            {
                int overlap_count = overlap_check(global_var.pos_x_y.x-1, global_var.pos_x_y.y);
                if (overlap_count == 0)
                {
                    //int overlap_check_for_ghost_before = find_y_for_ghost_block(x, y);
                    //delete_ghost_block(x, y + overlap_check_for_ghost_before);

                    delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    global_var.pos_x_y.x--;
                    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);

                    //ghost_block();
                    //delete_ghost_block(prev_x, prev_ghost_y);
                    //int overlap_check_for_ghost_after = find_y_for_ghost_block(x, y);
                    //make_ghost_block(x, y + overlap_check_for_ghost_after);
                    
                }
            }
            else if (key == 'd')
            {
                int overlap_count = overlap_check(global_var.pos_x_y.x + 1, global_var.pos_x_y.y);
                if (overlap_count == 0)
                {
                    //int overlap_check_for_ghost_before = find_y_for_ghost_block(x, y);
                    //delete_ghost_block(x, y + overlap_check_for_ghost_before);

                    delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    global_var.pos_x_y.x++;
                    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);

                    //ghost_block();
                    //delete_ghost_block(prev_x, prev_ghost_y);
                    //overlap_check_for_ghost_after = find_y_for_ghost_block(x, y);
                    //make_ghost_block(x, y + overlap_check_for_ghost_after);
                }
            }
            else if (key == 's')
            {
                int overlap_count = overlap_check(global_var.pos_x_y.x, global_var.pos_x_y.y + 1);
                if (overlap_count == 0)
                {
                    delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    global_var.pos_x_y.y++;
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                }
            }
            else if (key == 'w')
            {

            }
            else if (key == 'r')
            {
                //int overlap_check_for_ghost_before = find_y_for_ghost_block(x, y);
                //delete_ghost_block(x, y + overlap_check_for_ghost_before);

                int overlap_count = overlap_check_rotate(global_var.pos_x_y.x, global_var.pos_x_y.y, global_var.block_var.rotate);
                if (overlap_count == 0)
                {
                    delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    global_var.block_var.rotate++;
                    if (global_var.block_var.rotate == 4)
                    {
                        global_var.block_var.rotate = 0;
                    }
                    ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                }

                //ghost_block();
                //delete_ghost_block(prev_x, prev_ghost_y);
                //int overlap_check_for_ghost_after = find_y_for_ghost_block(x, y);
                //make_ghost_block(x, y + overlap_check_for_ghost_after);
            }
            else if (key == ' ')
            {
                while (1)
                {
                    int overlap_count = overlap_check(global_var.pos_x_y.x, global_var.pos_x_y.y + 1); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
                    if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
                    {
                        delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                        global_var.pos_x_y.y++;
                        make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                    }
                    else
                    {
                        break;
                    }

                    Sleep(10);
                }
            }
            else if (key == 'i')
            {
                // 제일 밑에 있는 줄을 임의로 채운다.
                // 그리고 기존의 블락들은 한 줄씩 위로 올린다.

                insert_line();
            }
        }
        //----------------------------------
        if (global_var.block_var.count == 30) // 10 ms * 100 = 1000 ms(1 SEC)
        {
            global_var.block_var.count = 0;
            //-----------------
            int overlap_count = overlap_check(global_var.pos_x_y.x, global_var.pos_x_y.y+1); // 임시로 아래쪽(y+1)을 overlap 이 있는지 체크한다.
            if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
            {
                delete_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                global_var.pos_x_y.y++;
                make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
            }
            else // 블락이 바닥에 닿았을 때 블락을 새로 내린다.
            {
                //----------------------
                insert_block(global_var.pos_x_y.x, global_var.pos_x_y.y);  // background 에 블락값을 넣는다.
                make_background_value();  // 백그운드 값을 출력한다.
                //----------------------
                // 각 라인을 체크하여 10개가 찼으면 그 줄을 지우고 내린다.
                for (int i = 1; i < 21; i++)
                {
                    line_check(i); // 20번 줄이 모두 찼는지 체크한다.
                }                              
                //----------------------
                // 새로 내리기 위한 초기화 작업.
                global_var.pos_x_y.x = 3;
                global_var.pos_x_y.y = 1;
                global_var.block_var.rotate = 0;
                //----------------------
                // preview block 과 현재 블락의 인덱스 값을 생성한다.
                global_var.block_var.which_block = global_var.block_var.preview_block_num;
                global_var.block_var.preview_block_num++;
                if (global_var.block_var.preview_block_num == block_number_counting)
                {
                    global_var.block_var.preview_block_num = 0;
                }
                preview_block();
                //----------------------
                // 바닥에 닿았을 때 바로 블락을 만든다.
                make_block(global_var.pos_x_y.x, global_var.pos_x_y.y);

                // 바닥에 닿았을 때 바로 ghost block 을 만든다.
                int overlap_check_for_ghost_after = find_y_for_ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y);
                make_ghost_block(global_var.pos_x_y.x, global_var.pos_x_y.y + overlap_check_for_ghost_after);
                //----------------------
            }
            //-----------------
            
        }
        //----------------------------------
        global_var.block_var.count++;
        Sleep(10);
        //----------------------------------
    }




}