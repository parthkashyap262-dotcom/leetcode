#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int len = (int)strlen(s);
    if (numRows <= 1 || numRows >= len) {
        char* copy = (char*)malloc((size_t)len + 1);
        if (copy != NULL) {
            memcpy(copy, s, (size_t)len + 1);
        }
        return copy;
    }

    int rowsToAlloc = numRows < len ? numRows : len;
    char** rows = (char**)malloc((size_t)rowsToAlloc * sizeof(char*));
    int* rowLens = (int*)calloc((size_t)rowsToAlloc, sizeof(int));
    char* result = (char*)malloc((size_t)len + 1);

    if (!rows || !rowLens || !result) {
        if (rows) {
            for (int r = 0; r < rowsToAlloc; r++) {
                free(rows[r]);
            }
        }
        free(rows);
        free(rowLens);
        free(result);
        return NULL;
    }

    for (int r = 0; r < rowsToAlloc; r++) {
        rows[r] = (char*)malloc((size_t)len + 1);
        if (!rows[r]) {
            for (int k = 0; k < r; k++) {
                free(rows[k]);
            }
            free(rows);
            free(rowLens);
            free(result);
            return NULL;
        }
        rows[r][0] = '\0';
    }

    int currentRow = 0;
    int goingDown = 0;

    for (int i = 0; i < len; i++) {
        int idx = rowLens[currentRow]++;
        rows[currentRow][idx] = s[i];
        rows[currentRow][idx + 1] = '\0';

        if (currentRow == 0 || currentRow == rowsToAlloc - 1) {
            goingDown = !goingDown;
        }

        currentRow += goingDown ? 1 : -1;
    }

    int pos = 0;
    for (int r = 0; r < rowsToAlloc; r++) {
        memcpy(result + pos, rows[r], (size_t)rowLens[r]);
        pos += rowLens[r];
        free(rows[r]);
    }
    result[len] = '\0';

    free(rows);
    free(rowLens);
    return result;
}