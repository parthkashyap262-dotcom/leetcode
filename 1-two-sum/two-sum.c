#include <stdlib.h>

typedef struct {
    int key;
    int value;
    int occupied;
} HashEntry;

static unsigned int hash_int(int key, unsigned int mask) {
    unsigned int x = (unsigned int)key;
    x = ((x >> 16) ^ x) * 0x45d9f3bU;
    x = ((x >> 16) ^ x) * 0x45d9f3bU;
    x = (x >> 16) ^ x;
    return x & mask;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    unsigned int cap = 16;
    while (cap < (unsigned int)numsSize * 2) {
        cap <<= 1;
    }
    unsigned int mask = cap - 1;

    HashEntry* table = (HashEntry*)calloc(cap, sizeof(HashEntry));
    int* result = (int*)malloc(2 * sizeof(int));
    *returnSize = 0;

    if (!table || !result) {
        free(table);
        free(result);
        return NULL;
    }

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        unsigned int idx = hash_int(complement, mask);

        while (table[idx].occupied) {
            if (table[idx].key == complement) {
                result[0] = table[idx].value;
                result[1] = i;
                *returnSize = 2;
                free(table);
                return result;
            }
            idx = (idx + 1) & mask;
        }

        unsigned int insert_idx = hash_int(nums[i], mask);
        while (table[insert_idx].occupied) {
            insert_idx = (insert_idx + 1) & mask;
        }
        table[insert_idx].key = nums[i];
        table[insert_idx].value = i;
        table[insert_idx].occupied = 1;
    }

    free(table);
    free(result);
    return NULL;
}