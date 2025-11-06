#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 4  // change this to solve for other sizes

// print board: 'Q' for queen, '.' for empty
void printBoard(int board[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            printf("%c ", board[i][j] ? 'Q' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

// Check if it's safe to place a queen at board[row][col]
bool isSafe(int board[N][N], int row, int col) {
    int i, j;

    // Check this row on left side (not strictly needed if we place one queen per row)
    for (i = 0; i < col; ++i)
        if (board[row][i]) return false;

    // Check upper diagonal on left side
    for (i = row, j = col; i >= 0 && j >= 0; --i, --j)
        if (board[i][j]) return false;

    // Check lower diagonal on left side
    for (i = row, j = col; j >= 0 && i < N; ++i, --j)
        if (board[i][j]) return false;

    return true;
}

// Recursive utility to solve the problem by placing queens column by column
void solveNQUtil(int board[N][N], int col, int *solutionCount) {
    if (col == N) {
        // All queens placed
        (*solutionCount)++;
        printf("Solution %d:\n", *solutionCount);
        printBoard(board);
        return;
    }

    // Try placing this queen in all rows one by one
    for (int i = 0; i < N; ++i) {
        if (isSafe(board, i, col)) {
            board[i][col] = 1;           // place queen
            solveNQUtil(board, col + 1, solutionCount);
            board[i][col] = 0;           // backtrack
        }
    }
}

int main() {
    // initialize board to 0
    int board[N][N];
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            board[i][j] = 0;

    int solutionCount = 0;
    solveNQUtil(board, 0, &solutionCount);

    printf("Total solutions for N = %d: %d\n", N, solutionCount);
    return 0;
}
