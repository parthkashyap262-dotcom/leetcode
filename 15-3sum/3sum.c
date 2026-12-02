#include <stdlib.h>

static int cmpInt(const void* a, const void* b) {
    int va = *(const int*)a;
    int vb = *(const int*)b;
    if (va < vb) return -1;
    if (va > vb) return 1;
    return 0;
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (nums == NULL || numsSize < 3) {
        return NULL;
    }

    qsort(nums, (size_t)numsSize, sizeof(int), cmpInt);

    int capacity = 64;
    int** result = (int**)malloc((size_t)capacity * sizeof(int*));
    int* colSizes = (int*)malloc((size_t)capacity * sizeof(int));
    if (!result || !colSizes) {
        free(result);
        free(colSizes);
        return NULL;
    }

    for (int i = 0; i < numsSize - 2; i++) {
        if (nums[i] > 0) {
            break;
        }
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + nums[left] + nums[right];

            if (sum == 0) {
                if (*returnSize == capacity) {
                    capacity *= 2;
                    int** nextRes = (int**)realloc(result, (size_t)capacity * sizeof(int*));
                    int* nextCols = (int*)realloc(colSizes, (size_t)capacity * sizeof(int));
                    if (!nextRes || !nextCols) {
                        for (int k = 0; k < *returnSize; k++) {
                            free(result[k]);
                        }
                        free(nextRes ? nextRes : result);
                        free(nextCols ? nextCols : colSizes);
                        *returnSize = 0;
                        return NULL;
                    }
                    result = nextRes;
                    colSizes = nextCols;
                }

                int* triplet = (int*)malloc(3 * sizeof(int));
                if (!triplet) {
                    for (int k = 0; k < *returnSize; k++) {
                        free(result[k]);
                    }
                    free(result);
                    free(colSizes);
                    *returnSize = 0;
                    return NULL;
                }

                triplet[0] = nums[i];
                triplet[1] = nums[left];
                triplet[2] = nums[right];
                result[*returnSize] = triplet;
                colSizes[*returnSize] = 3;
                (*returnSize)++;

                left++;
                right--;

                while (left < right && nums[left] == nums[left - 1]) {
                    left++;
                }
                while (left < right && nums[right] == nums[right + 1]) {
                    right--;
                }
            } else if (sum < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    *returnColumnSizes = colSizes;
    return result;
}