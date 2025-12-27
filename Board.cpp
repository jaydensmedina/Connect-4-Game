
#include "Board.hpp"
#include <iostream>
#include <string>
using namespace std;

Board::Board() : Board(6, 4) {}

Board::Board(int numBins, int capacity) {
    if (numBins < 5) numBins = 5;
    if (capacity < 4) capacity = 4;
    this->numBins = numBins;
    this->capacity = capacity;
    grid.resize(numBins);
}

int Board::add(int player) {
    int bin;
    while (true) {
        cout << "Enter a bin index in [0, " << numBins << ") that is not full: ";
        cin >> bin;
        if (bin < 0 || bin >= numBins)
            cout << "invalid bin index, needs to be in [0, " << numBins << ")\n";
        else if ((int)grid[bin].size() >= capacity)
            cout << "the bin is full\n";
        else {
            grid[bin].push_back(player);
            return bin;
        }
    }
}

void Board::display() const {
    string symbols[] = {
        "\033[31m\u2b24\033[0m", // red circle ●
        "\033[34m\u2b1f\033[0m", // blue pentagon ⬟
        "\033[31m\u25c9\033[0m", // red double circle ◎
        "\033[34m\u2b54\033[0m"  // blue hollow pentagon ⭔
    };

    for (int row = capacity - 1; row >= 0; --row) {
        cout << "+";
        for (int i = 0; i < numBins; ++i)
            cout << "--+";
        cout << "\n|";
        for (int col = 0; col < numBins; ++col) {
            if (row < (int)grid[col].size())
                cout << symbols[grid[col][row]];
            else
                cout << " ";
            cout << "|";
        }
        cout << "\n";
    }

    cout << "+";
    for (int i = 0; i < numBins; ++i)
        cout << "--+";
    cout << "\n";
    for (int i = 0; i < numBins; ++i)
        cout << " " << i;
    cout << "\n";
}

int Board::winInHorizontal(int bin) {
    if (bin < 0 || bin >= numBins || grid[bin].empty())
        return -1;

    int row = grid[bin].size() - 1;
    int player = grid[bin][row];
    if (player >= 2) player -= 2;

    for (int col = 0; col <= numBins - 4; ++col) {
        bool found = true;
        for (int k = 0; k < 4; ++k) {
            if ((int)grid[col + k].size() <= row) {
                found = false;
                break;
            }
            int val = grid[col + k][row];
            if (val >= 2) val -= 2;
            if (val != player) {
                found = false;
                break;
            }
        }
        if (found) {
            for (int k = 0; k < 4; ++k)
                grid[col + k][row] = player + 2;
            return player;
        }
    }
    return -1;
}

int Board::winInVertical(int bin) {
    if (bin < 0 || bin >= numBins || (int)grid[bin].size() < 4)
        return -1;

    int player = grid[bin].back();
    if (player >= 2) player -= 2;

    int count = 0;
    for (int row = 0; row < (int)grid[bin].size(); ++row) {
        int val = grid[bin][row];
        if (val >= 2) val -= 2;
        if (val == player) {
            count++;
            if (count == 4) {
                for (int k = 0; k < 4; ++k)
                    grid[bin][row - k] = player + 2;
                return player;
            }
        } else {
            count = 0;
        }
    }
    return -1;
}

int Board::winInDiagonal(int bin) {
    if (bin < 0 || bin >= numBins || grid[bin].empty())
        return -1;

    int row = grid[bin].size() - 1;
    int player = grid[bin][row];
    if (player >= 2) player -= 2;

    // Diagonal (\)
    for (int col = 0; col <= numBins - 4; ++col) {
        for (int r = 0; r <= capacity - 4; ++r) {
            bool found = true;
            for (int k = 0; k < 4; ++k) {
                if ((int)grid[col + k].size() <= r + k) {
                    found = false;
                    break;
                }
                int val = grid[col + k][r + k];
                if (val >= 2) val -= 2;
                if (val != player) {
                    found = false;
                    break;
                }
            }
            if (found) {
                for (int k = 0; k < 4; ++k)
                    grid[col + k][r + k] = player + 2;
                return player;
            }
        }
    }

    // Anti-diagonal (/)
    for (int col = 0; col <= numBins - 4; ++col) {
        for (int r = 3; r < capacity; ++r) {
            bool found = true;
            for (int k = 0; k < 4; ++k) {
                if ((int)grid[col + k].size() <= r - k) {
                    found = false;
                    break;
                }
                int val = grid[col + k][r - k];
                if (val >= 2) val -= 2;
                if (val != player) {
                    found = false;
                    break;
                }
            }
            if (found) {
                for (int k = 0; k < 4; ++k)
                    grid[col + k][r - k] = player + 2;
                return player;
            }
        }
    }
    return -1;
}

int Board::win(int binIndex) {
    if (binIndex < 0 || binIndex >= numBins || grid[binIndex].empty())
        return -1;

    int player = grid[binIndex].back();
    if (player >= 2) player -= 2;

    if (winInHorizontal(binIndex) == player) return player;
    if (winInVertical(binIndex) == player) return player;
    if (winInDiagonal(binIndex) == player) return player;

    return -1;
}

void Board::play() {
    display(); // Show empty board

    int player = 0;
    int numAdded = 0;
    int winner = -1;
    int bin;

    while (winner == -1 && numAdded < numBins * capacity) {
        bin = add(player);
        winner = win(bin);
        numAdded++;
        display();
        player = 1 - player;
    }

    if (winner == 0)
        cout << "winner: red" << endl;
    else if (winner == 1)
        cout << "winner: blue" << endl;
    else
        cout << "a tie" << endl;
}