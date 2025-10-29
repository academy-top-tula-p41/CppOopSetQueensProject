#include <iostream>
#include <vector>

//typedef std::vector<std::vector<bool>> Board;
using Board = std::vector<std::vector<bool>>;

void BoardPrint(const Board& board);
bool IsValidSet(const Board& board, int row, int column);
bool SetQueen(Board& board, int row);

int count{};

int main()
{
    int size{ 8 };

    Board board(size);
    for (int i{}; i < board.size(); i++)
        board[i].resize(size);

    //SetQueen(board, 0);

    if (SetQueen(board, 0))
        BoardPrint(board);
}

void BoardPrint(const Board& board)
{
    for (auto line : board)
    {
        for (auto cell : line)
            std::cout << ((cell) ? " Q" : "__");
        std::cout << "\n";
    }
}

bool IsValidSet(const Board& board, int row, int column)
{
    // vertical column
    for (int r{ row - 1 }; r >= 0; r--)
        if (board[r][column])
            return false;

    // left diagonal
    for (int r{ row - 1 }, c{ column - 1 };
        r >= 0 && c >= 0; r--, c--)
        if (board[r][c])
            return false;

    // right diagonal
    for(int r{ row - 1 }, c{ column + 1 };
        r >= 0 && c < board.size();
        r--, c++)
        if (board[r][c])
            return false;

    return true;
}

bool SetQueen(Board& board, int row)
{
    if (row >= board.size())
    {
        /*std::cout << ++count << "\n";
        BoardPrint(board);
        std::cout << "\n";*/

        return true;
    }

    for (int column{}; column < board.size(); column++)
    {
        if (IsValidSet(board, row, column))
        {
            board[row][column] = true;
            if (SetQueen(board, row + 1))
                return true;
            board[row][column] = false;
        }
    }
    return false;
}
