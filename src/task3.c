#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/task3.h"

int task3(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Error: invalid command line arguments quantity.");
        return -1;
    }

    const char *src_path = argv[1], *dst_path = argv[2];

    if (strcmp(src_path, dst_path) == 0) {
        printf("Error: source and destination files are the same.");
        return -3;
    }

    FILE *src = fopen(src_path, "rb");
    if (src == NULL) {
        printf("Error: unable to open source file.");
        return -2;
    }

    FILE *dest = fopen(dst_path, "wb");
    if (dest == NULL) {
        printf("Error: unable to open destination file.");
        fclose(src);
        return -2;
    }

    char buffer[BUFSIZ];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        size_t bytesWritten = fwrite(buffer, 1, bytesRead, dest);

        if (bytesWritten != bytesRead) {
            printf("Error: unable to write to the destination file.");

            fclose(src);
            fclose(dest);
            return -4;
        }
    }

    fclose(src);
    fclose(dest);

    printf("Copying successful!\n");
    return 0;
}