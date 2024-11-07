#include <iostream>
#include <cmath>
#include <string>
using namespace std;

const int BOARD_SIZE = 8;
int queenColInRow[BOARD_SIZE];
char board[BOARD_SIZE][BOARD_SIZE];

bool threat(int r1, int c1, int r2, int c2)
{
    return (r1 == r2 || c1 == c2 || abs(r1 - r2) == abs(c1 - c2));
}

bool isSafeToPlace(int row, int col)
{
    if (board[row][col] == '*')
    {
        return false;
    }

    for (int prevRow = 0; prevRow < row; prevRow++)
    {
        if (threat(row, col, prevRow, queenColInRow[prevRow]))
        {
            return false;
        }
    }
    return true;
}

void solve(int row, int &solutionsCount)
{
    if (row == BOARD_SIZE)
    {
        solutionsCount++;
        return;
    }

    for (int col = 0; col < BOARD_SIZE; col++)
    {
        if (isSafeToPlace(row, col))
        {
            queenColInRow[row] = col;
            solve(row + 1, solutionsCount);
            queenColInRow[row] = -1;
        }
    }
}

void setupBoard()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        cin >> board[i];
    }
}

int main()
{
    setupBoard();
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        queenColInRow[row] = -1;
    }
    int count = 0;
    solve(0, count);
    cout << count << endl;

    return 0;
}
