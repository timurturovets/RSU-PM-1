#pragma once

#include <stdio.h>
#include "include/task1.h"
#include "include/task2.h"
#include "include/task3.h"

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
        case 3:
            return task3(argc, argv);
        default:
            printf("Invalid task choice.");
            return -5;
    }
}