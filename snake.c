#include <stdlib.h>
#include <ncurses.h>
#include <stdio.h>
#include <time.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define KEY_ESC 27

#define MAXROWS 15
#define MAXCOLS 20

#define GAME_QUIT 1
#define GAME_OK 0

typedef struct Section {
    int x;
    int y;
    struct Section *next;
} Section;

typedef struct Snake {
    Section *head;
    Section *tail;
    int cols;
    int rows;
    int dx;
    int dy;
    int apple_x;
    int apple_y;
} Snake;

void init(Snake *snake)
{
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    snake->rows = MIN(rows, MAXROWS);
    snake->cols = MIN(cols, MAXCOLS);

    snake->head = malloc(sizeof(Section));
    if (!snake->head) {
	perror("malloc failed\n");
	exit(1);
    }
    snake->tail = snake->head;
    snake->tail->next = NULL;
    snake->tail->x = snake->cols / 2;
    snake->tail->y = snake->rows / 2;
    snake->dx = 0;
    snake->dy = -1;
    srand((unsigned int) time(NULL));
    snake->apple_x = (rand() % (snake->cols - 1)) + 1;
    snake->apple_y = (rand() % (snake->rows - 1)) + 1;

}

void destroy(Snake *snake)
{
    Section *section = snake->tail;

    while (section) {
	Section *tmp = section->next;
	free(section);
	section = tmp;
    }
}

int update(Snake *snake, int c)
{
    switch (c) {
    case KEY_LEFT:
	snake->dx = -1;
	snake->dy = 0;
	break;
    case KEY_RIGHT:
	snake->dx = 1;
	snake->dy = 0;
	break;
    case KEY_UP:
	snake->dx = 0;
	snake->dy = -1;
	break;
    case KEY_DOWN:
	snake->dx = 0;
	snake->dy = 1;
	break;
    case KEY_ESC:
	return GAME_QUIT;
	break;
    default:
	break;
    }

    int cx = snake->head->x;
    int cy = snake->head->y;
    int nx = cx + snake->dx;
    int ny = cy + snake->dy;

    if (!(0 < nx && nx < snake->cols && 0 < ny && ny < snake->rows))
	return GAME_QUIT;

    Section *section = malloc(sizeof(Section));
    if (NULL == section) {
	perror("malloc failed\n");
	exit(1);
    }
    section->x = nx;
    section->y = ny;
    section->next = NULL;
    snake->head->next = section;
    snake->head = section;

    chtype ch = mvinch(ny, nx);

    if ((ch & A_CHARTEXT) == 'o') {
	return GAME_QUIT;
    }

    if (snake->apple_x == snake->head->x && snake->apple_y == snake->head->y) {
	snake->apple_x = (rand() % (snake->cols - 1)) + 1;
	snake->apple_y = (rand() % (snake->rows - 1)) + 1;
    } else {
	section = snake->tail->next;
	free(snake->tail);
	snake->tail = section;
    }

    return GAME_OK;

}

void display(Snake *snake)
{
    erase();
    for (int r = 0; r <= snake->rows; r++) {
	for (int c = 0; c <= snake->cols; c++) {
	    if (r == 0 || r == snake->rows || c == 0 || c == snake->cols) {
		move(r, c);
		printw("#");
	    }
	}
    }
    Section *section = snake->tail;
    while (section) {
	move(section->y, section->x);
	printw("o");
	section = section->next;
    }
    move(snake->head->y, snake->head->x);
    printw("O");
    move(snake->apple_y, snake->apple_x);
    printw("%%");
}

int main(void)
{
    initscr();
    curs_set(0);

    Snake snake;
    init(&snake);

    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    while (TRUE) {
	int c;
	int last_key = ERR;
	while ((c = getch()) != ERR)
	    last_key = c;
	c = last_key;
	display(&snake);
	if (update(&snake, c))
	    break;

	refresh();
	napms(200);
    }

    destroy(&snake);

    napms(1000);
    curs_set(1);
    endwin();

    return 0;
}
