#include <iostream>
#include <array>
#include <limits>
#include <algorithm>

using namespace std;
using Board = array<char, 9>;

void printBoard(const Board& b) {
    cout << "\n";
    for (int r = 0; r < 3; ++r) {
        cout << " ";
        for (int c = 0; c < 3; ++c) {
            int i = r * 3 + c;
            char cell = b[i];
            if (cell == ' ') cout << (i + 1);
            else cout << cell;

            if (c < 2)cout << " | ";
        }
        cout << "\n";
        if (r < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

char winner(const Board& b) {
    const int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (auto &w : wins) {
        char a = b[w[0]];
        if (a != ' ' && a == b[w[1]] && a == b[w[2]]) return a;
    }
    return ' ';
}

bool isFull(const Board& b) {
    for (char c : b) 
    {
        if (c == ' ') return false;
    }
    return true;
}

int evaluateTerminal(const Board& b, char ai, char human, int depth) {
    char w = winner(b);
    if (w == ai)    return 10 - depth; 
    if (w == human) return depth - 10;   
    return 0; 
}

int minimax(Board& b, int depth, bool maximizing, int alpha, int beta, char ai, char human) {
    char w = winner(b);
    if (w != ' ' || isFull(b)) {
        return evaluateTerminal(b, ai, human, depth);
    }
    if (maximizing) {
        int best = numeric_limits<int>::min();
        for (int i = 0; i < 9; ++i) {
            if (b[i] == ' ') {
                b[i] = ai;
                int score = minimax(b, depth + 1, false, alpha, beta, ai, human);
                b[i] = ' ';
                best = max(best, score);
                alpha = max(alpha, best);
                if (beta <= alpha) break; // prune
            }
        }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (int i = 0; i < 9; ++i) {
            if (b[i] == ' ') {
                b[i] = human;
                int score = minimax(b, depth + 1, true, alpha, beta, ai, human);
                b[i] = ' ';
                best = min(best, score);
                beta = min(beta, best);
                if (beta <= alpha) break; // prune
            }
        }
        return best;
    }
}

int bestMove(Board& b, char ai, char human) {
    int bestScore = numeric_limits<int>::min();
    int move = -1;

    // FIX: return index 4 (center), not 5
    if (b[4] == ' ') return 4;

    for (int i = 0; i < 9; ++i) {
        if (b[i] == ' ') {
            b[i] = ai;
            int score = minimax(b, 0, false,
                                numeric_limits<int>::min(),
                                numeric_limits<int>::max(),
                                ai, human);
            b[i] = ' ';
            if (score > bestScore) {
                bestScore = score;
                move = i;
            }
        }
    }
    return move;
}

int readHumanMove(const Board& b) {
    while (true) {
        cout << "Your move (1-9): ";
        int pos;
        if (!(cin >> pos)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number 1-9.\n";
            continue;
        }
        if (pos < 1 || pos > 9) {
            cout << "Out of range. Choose 1-9.\n";
            continue;
        }
        if (b[pos - 1] != ' ') {
            cout << "That spot is taken.\n";
            continue;
        }
        return pos - 1;
    }
}

int main() {
    const char human = 'X';
    const char ai = 'O';

    cout << "=== Tic-Tac-Toe: Human (X) vs AI (O) ===\n";

    Board b{};
    b.fill(' ');

    while (true) {
        printBoard(b);

        // Human turn
        int hm = readHumanMove(b);
        //int hm = bestMove(b, human, ai);
        b[hm] = human;

        if (winner(b) == human) {
            printBoard(b);
            cout << "You win! (nice)\n";
            break;
        }
        if (isFull(b)) {
            printBoard(b);
            cout << "Draw!\n";
            break;
        }

        // AI turn
        int am = bestMove(b, ai, human);
        b[am] = ai;
        cout << "AI plays at " << (am + 1) << ".\n";

        if (winner(b) == ai) {
            printBoard(b);
            cout << "AI wins!\n";
            break;
        }
        if (isFull(b)) {
            printBoard(b);
            cout << "Draw!\n";
            break;
        }
    }

    return 0;
}