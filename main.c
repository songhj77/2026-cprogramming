#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUM 25
#define WIN_COUNT 5

int player[SIZE][SIZE];
int computer[SIZE][SIZE];

int playerMarked[MAX_NUM + 1] = {0};
int computerMarked[MAX_NUM + 1] = {0};

void makeBoard(int board[SIZE][SIZE]) {
    int numbers[MAX_NUM];
    int i, j, temp, randomIndex;

    for (i = 0; i < MAX_NUM; i++) {
        numbers[i] = i + 1;
    }

    for (i = MAX_NUM - 1; i > 0; i--) {
        randomIndex = rand() % (i + 1);

        temp = numbers[i];
        numbers[i] = numbers[randomIndex];
        numbers[randomIndex] = temp;
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = numbers[i * SIZE + j];
        }
    }
}

void printBoard(int board[SIZE][SIZE], int marked[]) {
    int i, j;

    printf("\n");

    printf(" +----+----+----+----+----+\n");

    for (i = 0; i < SIZE; i++) {
        printf(" |");

        for (j = 0; j < SIZE; j++) {
            int num = board[i][j];

            if (marked[num]) {
                printf(" XX |");
            }
            else {
                printf("%3d |", num);
            }
        }

        printf("\n");
        printf(" +----+----+----+----+----+\n");
    }
}

int countBingo(int marked[]) {
    int bingo = 0;
    int i, j;
    int complete;

    for (i = 0; i < SIZE; i++) {
        complete = 1;

        for (j = 0; j < SIZE; j++) {
            if (!marked[player[i][j]]) {
                complete = 0;
                break;
            }
        }

        if (complete)
            bingo++;
    }

    for (j = 0; j < SIZE; j++) {
        complete = 1;

        for (i = 0; i < SIZE; i++) {
            if (!marked[player[i][j]]) {
                complete = 0;
                break;
            }
        }

        if (complete)
            bingo++;
    }

    complete = 1;

    for (i = 0; i < SIZE; i++) {
        if (!marked[player[i][i]]) {
            complete = 0;
            break;
        }
    }

    if (complete)
        bingo++;

    complete = 1;

    for (i = 0; i < SIZE; i++) {
        if (!marked[player[i][SIZE - 1 - i]]) {
            complete = 0;
            break;
        }
    }

    if (complete)
        bingo++;

    return bingo;
}

int countComputerBingo(int marked[]) {
    int bingo = 0;
    int i, j;
    int complete;

    for (i = 0; i < SIZE; i++) {
        complete = 1;

        for (j = 0; j < SIZE; j++) {
            if (!marked[computer[i][j]]) {
                complete = 0;
                break;
            }
        }

        if (complete)
            bingo++;
    }

    for (j = 0; j < SIZE; j++) {
        complete = 1;

        for (i = 0; i < SIZE; i++) {
            if (!marked[computer[i][j]]) {
                complete = 0;
                break;
            }
        }

        if (complete)
            bingo++;
    }

    complete = 1;

    for (i = 0; i < SIZE; i++) {
        if (!marked[computer[i][i]]) {
            complete = 0;
            break;
        }
    }

    if (complete)
        bingo++;

    complete = 1;

    for (i = 0; i < SIZE; i++) {
        if (!marked[computer[i][SIZE - 1 - i]]) {
            complete = 0;
            break;
        }
    }

    if (complete)
        bingo++;

    return bingo;
}

int playerTurn() {
    int num;

    while (1) {
        printf("\n숫자를 선택하세요 (1~25) : ");

        if (scanf("%d", &num) != 1) {
            printf("숫자를 입력해주세요.\n");

            while (getchar() != '\n');
            continue;
        }

        if (num < 1 || num > 25) {
            printf("1~25 사이의 숫자만 입력 가능합니다.\n");
            continue;
        }

        if (playerMarked[num]) {
            printf("이미 선택한 숫자입니다!\n");
            continue;
        }

        playerMarked[num] = 1;
        computerMarked[num] = 1;

        printf("\n당신이 선택한 숫자 : %d\n", num);

        return num;
    }
}

int computerTurn() {
    int num;

    do {
        num = rand() % MAX_NUM + 1;
    } while (computerMarked[num]);

    playerMarked[num] = 1;
    computerMarked[num] = 1;

    printf("\n컴퓨터가 선택한 숫자 : %d\n", num);

    return num;
}

int main() {
    int playerBingo = 0;
    int computerBingo = 0;

    srand((unsigned int)time(NULL));

    printf("====================================\n");
    printf("          5 X 5 NUMBER BINGO\n");
    printf("====================================\n");

    printf("\n[ 게임 규칙 ]\n");
    printf("1. 사용자와 컴퓨터가 대결합니다.\n");
    printf("2. 숫자 1~25 중 하나를 선택합니다.\n");
    printf("3. 선택한 숫자는 양쪽 빙고판에 표시됩니다.\n");
    printf("4. 가로, 세로, 대각선 5줄을 완성하면 승리합니다.\n");

    makeBoard(player);
    makeBoard(computer);

    printf("\n[ 나의 빙고판 ]\n");
    printBoard(player, playerMarked);

    printf("\n게임을 시작합니다!\n");

    while (1) {

        playerTurn();

        playerBingo = countBingo(playerMarked);

        printf("\n[ 나의 빙고판 ]\n");
        printBoard(player, playerMarked);

        printf("나의 빙고 : %d줄\n", playerBingo);

        if (playerBingo >= WIN_COUNT) {
            printf("\n********************************\n");
            printf("       YOU WIN! 축하합니다!\n");
            printf("********************************\n");
            break;
        }

        computerTurn();

        computerBingo = countComputerBingo(computerMarked);

        printf("\n[ 컴퓨터 빙고판 ]\n");
        printBoard(computer, computerMarked);

        printf("컴퓨터 빙고 : %d줄\n", computerBingo);

        if (computerBingo >= WIN_COUNT) {
            printf("\n********************************\n");
            printf("       COMPUTER WIN!\n");
            printf("********************************\n");
            break;
        }

        printf("\n--------------------------------\n");
    }

    printf("\n========== GAME RESULT ==========\n");
    printf("나의 최종 빙고 : %d줄\n", playerBingo);
    printf("컴퓨터 최종 빙고 : %d줄\n", computerBingo);

    printf("\n게임을 종료합니다.\n");

    return 0;
}