#pragma once

#include <stdio.h>
#include "../include/task1.h"


int task1(int argc, char **argv) {
    FILE *file;
    const int ARR_SIZE = 11, MY_BUFSIZ = 4;
    int c, n, i;
    unsigned int arr[] = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    unsigned int buf[MY_BUFSIZ];

    file = fopen(argv[1], "wb");
    if (file == NULL) {
        printf("Error: file could not be opened.\n");
        return -1;
    }

    fwrite(arr, sizeof(unsigned int), ARR_SIZE, file);

    fclose(file);

    file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: file could not be opened.\n");
        return -1;
    }

    while (!feof(file)) {
        c = fgetc(file);

        printf("Byte: %c\n", c);
        printf("file->_charbuf: %d\n", file->_charbuf);
        printf("file->_base: %s\n", file->_base);
        printf("file->_bufsiz: %d\n", file->_bufsiz);
        printf("file->_cnt: %d\n", file->_cnt);
        printf("file->_file: %d\n", file->_file);
        printf("file->_flag: %d\n", file->_flag);
        printf("file->_ptr: %p\n", file->_ptr);
        printf("file->_tmpfname: %s\n\n", file->_tmpfname);
    }

    fclose(file);

    file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: file could not be opened.\n");
        return -1;
    }

    if (fseek(file, 3, SEEK_SET) != 0) {
        printf("Error: could not move seek pointer.\n");
        return -2;
    }

    n = (int)fread(buf, sizeof(unsigned int), 4, file);

    fclose(file);

    printf("%d bytes read after moving seek pointer to 3\n", n);
    for (i = 0; i < n; i++) {
        printf("%d ", buf[i]); // buffer contains four bytes starting off position 3
    }

    printf("\n");

    return 0;
}