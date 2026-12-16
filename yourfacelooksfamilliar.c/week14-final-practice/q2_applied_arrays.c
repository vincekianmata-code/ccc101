// Name: Vince Kian M. Mata
// Section: B182

#include <stdio.h>

// Checks elements one by one and returns its index, or -1 if missing
int linearSearch(const int a[], int n, int target) {
    int pos = 0;
    while (pos < n) {
        if (a[pos] == target) {
            return pos;
        }
        pos++;
    }
    return -1;
}

// Sorts the array from smallest to largest by swapping adjacent values
void bubbleSort(int a[], int n) {
    int pass, idx, hold;
    for (pass = 0; pass < n - 1; pass++) {
        for (idx = 0; idx < n - 1 - pass; idx++) {
            if (a[idx] > a[idx + 1]) {
                hold = a[idx];
                a[idx] = a[idx + 1];
                a[idx + 1] = hold;
            }
        }
    }
}

int main() {
    int data[6] = {42, 15, 8, 23, 4, 16};
    int size = 6;
    int key, foundIdx;

    // Print starting array values
    printf("Original: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    // Ask user for a number to look for
    printf("Enter a number to search: ");
    scanf("%d", &key);

    foundIdx = linearSearch(data, size, key);
    if (foundIdx >= 0) {
        printf("Found %d at index %d\n", key, foundIdx);
    } else {
        printf("%d not found\n", key);
    }

    // Sort and print the updated array
    bubbleSort(data, size);

    printf("Sorted: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}
