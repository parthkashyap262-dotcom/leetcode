#include <stdlib.h>
#include <string.h>

char* longestCommonPrefix(char** strs, int strsSize) {
    if (strs == NULL || strsSize <= 0 || strs[0] == NULL) {
        char* empty = (char*)malloc(1);
        if (empty != NULL) {
            empty[0] = '\0';
        }
        return empty;
    }

    int prefixLen = 0;

    for (int col = 0; strs[0][col] != '\0'; col++) {
        char target = strs[0][col];

        for (int row = 1; row < strsSize; row++) {
            if (strs[row][col] == '\0' || strs[row][col] != target) {
                char* ans = (char*)malloc((size_t)prefixLen + 1);
                if (ans != NULL) {
                    memcpy(ans, strs[0], (size_t)prefixLen);
                    ans[prefixLen] = '\0';
                }
                return ans;
            }
        }

        prefixLen++;
    }

    char* ans = (char*)malloc((size_t)prefixLen + 1);
    if (ans != NULL) {
        memcpy(ans, strs[0], (size_t)prefixLen);
        ans[prefixLen] = '\0';
    }
    return ans;
}