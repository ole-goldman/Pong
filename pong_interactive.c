#include <ncurses.h>

// Константы игры
#define WIDTH 80
#define HEIGHT 25
#define PADDLE_SIZE 3
#define WIN_SCORE 21

struct GameState {
    int ball_x;
    int ball_y;
    int ball_dx;
    int ball_dy;
    int left_paddle;
    int right_paddle;
    int left_score;
    int right_score;
    int game_over;
};

struct GameState initialize_game(void) {
    struct GameState game;
    game.ball_x = WIDTH / 2;
    game.ball_y = HEIGHT / 2;
    game.ball_dx = 1;
    game.ball_dy = 1;
    game.left_paddle = HEIGHT / 2 - PADDLE_SIZE / 2;
    game.right_paddle = HEIGHT / 2 - PADDLE_SIZE / 2;
    game.left_score = 0;
    game.right_score = 0;
    game.game_over = 0;
    return game;
}

void draw_borders(void) {
    int i = 0;
    while (i < WIDTH + 2) {
        printw("#");
        i = i + 1;
    }
    printw("\n");
}

void draw_game_row(int y, struct GameState game) {
    printw("#");
    int x = 0;

    while (x < WIDTH) {
        char symbol = ' ';
        int should_print = 0;

        if (x == 0 && y >= game.left_paddle && y < game.left_paddle + PADDLE_SIZE) {
            symbol = '|';
            should_print = 1;
        } else if (x == WIDTH - 1 && y >= game.right_paddle && y < game.right_paddle + PADDLE_SIZE) {
            symbol = '|';
            should_print = 1;
        } else if (x == game.ball_x && y == game.ball_y) {
            symbol = 'o';
            should_print = 1;
        } else if (x == WIDTH / 2) {
            symbol = ':';
            should_print = 1;
        }

        if (should_print == 1) {
            printw("%c", symbol);
        } else {
            printw(" ");
        }

        x = x + 1;
    }

    printw("#\n");
}

void draw_field(struct GameState game) {
    clear();

    draw_borders();

    int y = 0;
    while (y < HEIGHT) {
        draw_game_row(y, game);
        y = y + 1;
    }

    draw_borders();

    printw("Player 1: %d\t\tPlayer 2: %d\n", game.left_score, game.right_score);
    printw("Controls: A/Z - Player 1, K/M - Player 2, Q - Quit\n");
    refresh();
}

struct GameState process_input(struct GameState game) {
    int ch = getch();

    // Обработка ввода для левой ракетки (A/Z)
    if (ch == 'a' || ch == 'A') {
        if (game.left_paddle > 0) {
            game.left_paddle = game.left_paddle - 1;
        }
    }

    if (ch == 'z' || ch == 'Z') {
        if (game.left_paddle < HEIGHT - PADDLE_SIZE) {
            game.left_paddle = game.left_paddle + 1;
        }
    }

    // Обработка ввода для правой ракетки (стрелки вверх/вниз)
    if (ch == 'k' || ch == 'K') {
        if (game.right_paddle > 0) {
            game.right_paddle = game.right_paddle - 1;
        }
    }

    if (ch == 'm' || ch == 'M') {
        if (game.right_paddle < HEIGHT - PADDLE_SIZE) {
            game.right_paddle = game.right_paddle + 1;
        }
    }

    // Выход из игры
    if (ch == 'q' || ch == 'Q') {
        game.game_over = 1;
    }

    return game;
}

struct GameState check_paddle_collision(struct GameState game) {
    // Проверка столкновения с левой ракеткой
    if (game.ball_x == 1) {
        if (game.ball_y >= game.left_paddle) {
            if (game.ball_y < game.left_paddle + PADDLE_SIZE) {
                game.ball_dx = -game.ball_dx;
            }
        }
    }

    // Проверка столкновения с правой ракеткой
    if (game.ball_x == WIDTH - 2) {
        if (game.ball_y >= game.right_paddle) {
            if (game.ball_y < game.right_paddle + PADDLE_SIZE) {
                game.ball_dx = -game.ball_dx;
            }
        }
    }

    return game;
}

struct GameState check_goals(struct GameState game) {
    int is_goal = 0;
    int goal_side = 0;

    if (game.ball_x < 0) {
        game.right_score = game.right_score + 1;
        is_goal = 1;
        goal_side = 1;
    }

    if (game.ball_x >= WIDTH) {
        game.left_score = game.left_score + 1;
        is_goal = 1;
        goal_side = 2;
    }

    if (is_goal == 1) {
        game.ball_x = WIDTH / 2;
        game.ball_y = HEIGHT / 2;
        game.ball_dy = 1;

        if (goal_side == 1) {
            game.ball_dx = -1;
        } else {
            game.ball_dx = 1;
        }
    }

    return game;
}

struct GameState check_win_condition(struct GameState game) {
    if (game.right_score == WIN_SCORE) {
        game.game_over = 1;
    }

    if (game.left_score == WIN_SCORE) {
        game.game_over = 1;
    }

    return game;
}

struct GameState update_game(struct GameState game) {
    game.ball_x = game.ball_x + game.ball_dx;
    game.ball_y = game.ball_y + game.ball_dy;

    // Отскок от верхней и нижней границ
    if (game.ball_y <= 0) {
        game.ball_dy = -game.ball_dy;
    }

    if (game.ball_y >= HEIGHT - 1) {
        game.ball_dy = -game.ball_dy;
    }

    // Проверка различных игровых событий
    game = check_paddle_collision(game);
    game = check_goals(game);
    game = check_win_condition(game);

    return game;
}

void show_winner(struct GameState game) {
    clear();
    printw("\n\n");
    printw("########################################\n");
    printw("#           GAME OVER!                 #\n");

    if (game.left_score >= WIN_SCORE) {
        printw("#      PLAYER 1 WINS! CONGRATS!        #\n");
    } else {
        printw("#      PLAYER 2 WINS! CONGRATS!        #\n");
    }

    printw("#      Final Score: %d - %d              #\n", game.left_score, game.right_score);
    printw("########################################\n");
    printw("\nPress any key to exit...\n");
    refresh();
    // Временно отключаем nodelay для ожидания нажатия Q
    nodelay(stdscr, FALSE);

    int ch;
    do {
        ch = getch();
    } while (ch != 'q' && ch != 'Q');
}

void show_welcome(void) {
    clear();
    printw("Welcome to INTERACTIVE PONG!\n");
    printw("Controls:\n");
    printw("  Player 1:  A (up), Z (down)\n");
    printw("  Player 2: K (up), M (down)\n");
    printw("  Q - quit game\n");
    printw("Press any key to start...\n");
    refresh();
    getch();
}

int main(void) {
    struct GameState game;

    // Инициализация ncurses
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    nodelay(stdscr, TRUE);
    curs_set(0);

    game = initialize_game();
    show_welcome();

    while (game.game_over == 0) {
        // Обработка ввода
        game = process_input(game);

        // Проверка на досрочный выход по Q
        if (game.game_over == 1) {
            break;
        }

        // Обновление игры
        game = update_game(game);

        // Отрисовка
        draw_field(game);

        // Задержка для контроля скорости игры
        napms(100);
    }

    show_winner(game);

    // Завершение ncurses
    endwin();

    return 0;
}
