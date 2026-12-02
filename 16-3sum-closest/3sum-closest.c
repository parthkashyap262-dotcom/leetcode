#include <stdlib.h>

static int cmpInt(const void* a, const void* b) {
    int va = *(const int*)a;
    int vb = *(const int*)b;
    if (va < vb) return -1;
    if (va > vb) return 1;
    return 0;
}

static int absDiff(int a, int b) {
    return a > b ? a - b : b - a;
}

int threeSumClosest(int* nums, int numsSize, int target) {
    qsort(nums, (size_t)numsSize, sizeof(int), cmpInt);

    int closestSum = nums[0] + nums[1] + nums[2];

    for (int i = 0; i < numsSize - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            int sum = nums[i] + nums[left] + nums[right];

            if (sum == target) {
                return sum;
            }

            if (absDiff(sum, target) < absDiff(closestSum, target)) {
                closestSum = sum;
            }

            if (sum < target) {
                left++;
            } else {
                right--;
            }
        }
    }

    return closestSum;
}