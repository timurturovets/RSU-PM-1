#include <iostream>
#include "task1.c"
#include "task2.c"

int main(int argc, char **argv) {
    // todo redo
    int N;
    printf("Enter task number: ");
    scanf("%d", &N);

    switch (N) {
        case 1:
            return task1(argc, argv);
        case 2:
            return task2(argc, argv);
        default:
            printf("Invalid task choice.");
            return -5;
    }
}