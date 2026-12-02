#include <limits.h>

double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    if (nums1Size > nums2Size) {
        return findMedianSortedArrays(nums2, nums2Size, nums1, nums1Size);
    }

    int m = nums1Size;
    int n = nums2Size;
    int half = (m + n + 1) / 2;

    int low = 0;
    int high = m;

    while (low <= high) {
        int i = low + (high - low) / 2;
        int j = half - i;

        int nums1Left = (i == 0) ? INT_MIN : nums1[i - 1];
        int nums1Right = (i == m) ? INT_MAX : nums1[i];
        int nums2Left = (j == 0) ? INT_MIN : nums2[j - 1];
        int nums2Right = (j == n) ? INT_MAX : nums2[j];

        if (nums1Left <= nums2Right && nums2Left <= nums1Right) {
            if ((m + n) % 2 == 1) {
                return (double)(nums1Left > nums2Left ? nums1Left : nums2Left);
            }
            int maxLeft = nums1Left > nums2Left ? nums1Left : nums2Left;
            int minRight = nums1Right < nums2Right ? nums1Right : nums2Right;
            return (maxLeft + minRight) / 2.0;
        } else if (nums1Left > nums2Right) {
            high = i - 1;
        } else {
            low = i + 1;
        }
    }

    return 0.0;
}