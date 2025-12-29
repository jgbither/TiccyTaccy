#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xos.h>
#include <iostream>
#include <cstring>
#include <cstdlib>

const int WINDOW_WIDTH = 600;
const int WINDOW_HEIGHT = 600;
const int CELL_SIZE = 200;
const int LINE_WIDTH = 5;

class TicTacToe {
private:
    Display* display;
    Window window;
    GC gc;
    char board[3][3];
    char currentPlayer;
    bool gameOver;
    char winner;

public:
    TicTacToe() : currentPlayer('X'), gameOver(false), winner(' ') {
        // Initialize board
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = ' ';
            }
        }
    }

    void initWindow() {
        display = XOpenDisplay(nullptr);
        if (display == nullptr) {
            std::cerr << "Cannot open display\n";
            exit(1);
        }

        int screen = DefaultScreen(display);

        window = XCreateSimpleWindow(display, RootWindow(display, screen),
                                     10, 10, WINDOW_WIDTH, WINDOW_HEIGHT, 1,
                                     BlackPixel(display, screen),
                                     WhitePixel(display, screen));

        XSelectInput(display, window, ExposureMask | ButtonPressMask);
        XMapWindow(display, window);

        gc = XCreateGC(display, window, 0, nullptr);
        XSetForeground(display, gc, BlackPixel(display, screen));
        XSetLineAttributes(display, gc, LINE_WIDTH, LineSolid, CapRound, JoinRound);

        // Set window title
        XStoreName(display, window, "Tic Tac Toe");
    }

    void drawGrid() {
        // Draw vertical lines
        XDrawLine(display, window, gc, CELL_SIZE, 0, CELL_SIZE, WINDOW_HEIGHT);
        XDrawLine(display, window, gc, CELL_SIZE * 2, 0, CELL_SIZE * 2, WINDOW_HEIGHT);

        // Draw horizontal lines
        XDrawLine(display, window, gc, 0, CELL_SIZE, WINDOW_WIDTH, CELL_SIZE);
        XDrawLine(display, window, gc, 0, CELL_SIZE * 2, WINDOW_WIDTH, CELL_SIZE * 2);
    }

    void drawX(int row, int col) {
        int x = col * CELL_SIZE;
        int y = row * CELL_SIZE;
        int padding = 40;

        XDrawLine(display, window, gc,
                 x + padding, y + padding,
                 x + CELL_SIZE - padding, y + CELL_SIZE - padding);
        XDrawLine(display, window, gc,
                 x + CELL_SIZE - padding, y + padding,
                 x + padding, y + CELL_SIZE - padding);
    }

    void drawO(int row, int col) {
        int x = col * CELL_SIZE;
        int y = row * CELL_SIZE;
        int padding = 40;
        int diameter = CELL_SIZE - 2 * padding;

        XDrawArc(display, window, gc,
                x + padding, y + padding,
                diameter, diameter,
                0, 360 * 64);
    }

    void drawBoard() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 'X') {
                    drawX(i, j);
                } else if (board[i][j] == 'O') {
                    drawO(i, j);
                }
            }
        }
    }

    bool checkWinner() {
        // Check rows
        for (int i = 0; i < 3; i++) {
            if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
                winner = board[i][0];
                return true;
            }
        }

        // Check columns
        for (int j = 0; j < 3; j++) {
            if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
                winner = board[0][j];
                return true;
            }
        }

        // Check diagonals
        if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
            winner = board[0][0];
            return true;
        }

        if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
            winner = board[0][2];
            return true;
        }

        return false;
    }

    bool checkDraw() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    return false;
                }
            }
        }
        return true;
    }

    void handleClick(int x, int y) {
        if (gameOver) {
            // Reset game
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    board[i][j] = ' ';
                }
            }
            currentPlayer = 'X';
            gameOver = false;
            winner = ' ';
            XClearWindow(display, window);
            drawGrid();
            return;
        }

        int row = y / CELL_SIZE;
        int col = x / CELL_SIZE;

        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == ' ') {
            board[row][col] = currentPlayer;

            if (currentPlayer == 'X') {
                drawX(row, col);
            } else {
                drawO(row, col);
            }

            if (checkWinner()) {
                gameOver = true;
                std::cout << "Player " << winner << " wins! Click to play again.\n";
            } else if (checkDraw()) {
                gameOver = true;
                std::cout << "It's a draw! Click to play again.\n";
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }
    }

    void run() {
        initWindow();

        XEvent event;
        bool running = true;

        while (running) {
            XNextEvent(display, &event);

            switch (event.type) {
                case Expose:
                    XClearWindow(display, window);
                    drawGrid();
                    drawBoard();
                    break;

                case ButtonPress:
                    handleClick(event.xbutton.x, event.xbutton.y);
                    break;
            }
        }

        XCloseDisplay(display);
    }
};

int main() {
    std::cout << "Tic Tac Toe - X starts first\n";
    std::cout << "Click on a cell to place your mark\n";
    std::cout << "After game ends, click anywhere to play again\n\n";

    TicTacToe game;
    game.run();

    return 0;
}
