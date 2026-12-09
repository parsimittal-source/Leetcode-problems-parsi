#include <stdlib.h>

#define TABLE_SIZE 20011 // Prime number larger than max constraints (10^4)

typedef struct {
    int key;
    int val;
    int used;
} HashEntry;

int hash(int key) {
    int h = key % TABLE_SIZE;
    return h < 0 ? h + TABLE_SIZE : h;
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    HashEntry* table = (HashEntry*)calloc(TABLE_SIZE, sizeof(HashEntry));
    int* result = (int*)malloc(2 * sizeof(int));
    *returnSize = 2;

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        int idx = hash(complement);

        // Search for complement in hash table
        while (table[idx].used) {
            if (table[idx].key == complement) {
                result[0] = table[idx].val;
                result[1] = i;
                free(table);
                return result;
            }
            idx = (idx + 1) % TABLE_SIZE;
        }

        // Insert current number and its index
        int insertIdx = hash(nums[i]);
        while (table[insertIdx].used) {
            insertIdx = (insertIdx + 1) % TABLE_SIZE;
        }
        table[insertIdx].key = nums[i];
        table[insertIdx].val = i;
        table[insertIdx].used = 1;
    }

    free(table);
    *returnSize = 0;
    return NULL;
}
