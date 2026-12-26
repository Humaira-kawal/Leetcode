
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    int on[101] = {0};

    // Toggle bulbs
    for (int i = 0; i < bulbsSize; i++) {
        on[bulbs[i]] = !on[bulbs[i]];
    }

    // Allocate result array
    int* result = (int*)malloc(100 * sizeof(int));
    *returnSize = 0;

    // Collect bulbs that are ON
    for (int i = 1; i <= 100; i++) {
        if (on[i]) {
            result[(*returnSize)++] = i;
        }
    }

    return result;
}
