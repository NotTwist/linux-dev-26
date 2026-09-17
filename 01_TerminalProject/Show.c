#define _POSIX_C_SOURCE 200809L

#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void remove_line_ending(char *line)
{
    size_t length = strlen(line);

    while (length > 0 &&
           (line[length - 1] == '\n' || line[length - 1] == '\r'))
    {
        line[--length] = '\0';
    }
}

int main(int argc, char *argv[])
{
    FILE *file;
    WINDOW *frame;
    WINDOW *content;
    char *line = NULL;
    size_t line_capacity = 0;
    int height;
    int width;
    int key;
    int at_end = 0;

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    file = fopen(argv[1], "r");
    if (file == NULL)
    {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    setlocale(LC_ALL, "");

    initscr();
    noecho();
    cbreak();

    if (LINES < 5 || COLS < 10)
    {
        endwin();
        fprintf(stderr, "Terminal is too small\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    frame = newwin(LINES, COLS, 0, 0);
    content = newwin(LINES - 2, COLS - 2, 1, 1);
    if (frame == NULL || content == NULL)
    {
        if (content != NULL)
        {
            delwin(content);
        }
        if (frame != NULL)
        {
            delwin(frame);
        }
        endwin();
        fclose(file);
        fprintf(stderr, "Cannot create ncurses window\n");
        return EXIT_FAILURE;
    }

    height = LINES - 2;
    width = COLS - 2;

    box(frame, 0, 0);
    mvwprintw(frame, 0, 2, " %.*s ", COLS - 6, argv[1]);

    keypad(content, TRUE);
    scrollok(content, FALSE);

    for (int row = 0; row < height; ++row)
    {
        if (getline(&line, &line_capacity, file) == -1)
        {
            at_end = 1;
            break;
        }

        remove_line_ending(line);
        mvwaddnstr(content, row, 0, line, width - 1);
    }

    scrollok(content, TRUE);
    wrefresh(frame);
    wrefresh(content);

    while ((key = wgetch(content)) != 27)
    {
        if (key != ' ' || at_end)
        {
            continue;
        }

        if (getline(&line, &line_capacity, file) == -1)
        {
            at_end = 1;
            continue;
        }

        remove_line_ending(line);
        wmove(content, height - 1, 0);
        waddnstr(content, line, width - 1);
        waddch(content, '\n');
        wrefresh(content);
    }

    free(line);
    delwin(content);
    delwin(frame);
    endwin();
    fclose(file);

    return EXIT_SUCCESS;
}
