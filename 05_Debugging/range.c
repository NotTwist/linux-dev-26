#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int start = 0;
    int stop = 0;
    int step = 1;

    if (argc == 1) {
        printf("Usage: %s [start] stop [step]\n", argv[0]);
        return 0;
    }
    if (argc == 2) {
        stop = atoi(argv[1]);
    } else if (argc == 3) {
        start = atoi(argv[1]);
        stop = atoi(argv[2]);
    } else if (argc == 4) {
        start = atoi(argv[1]);
        stop = atoi(argv[2]);
        step = atoi(argv[3]);
    }

    for (int i = start; step > 0 ? i < stop : i > stop; i += step) {
        printf("%d\n", i);
    }

    return 0;
}
