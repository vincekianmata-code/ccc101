// Name: Vince Kian M. Mata
// Section: B182

#include <stdio.h>

void swap(int *a, int *b);

int main() {
    int x, y;

    // Read two integer inputs from the user
    printf("Enter two numbers: ");
    scanf("%d %d", &x, &y);

    // Show values before swapping
    printf("Before: x=%d y=%d\n", x, y);

    // Pass memory addresses of x and y so swap modifies them directly
    swap(&x, &y);

    // Show updated values and print the memory address of x
    printf("After:  x=%d y=%d\n", x, y);
    printf("Address of x: %p\n", (void *)&x);

    return 0;
}

// Swap the integer values stored at pointers a and b
void swap(int *a, int *b) {
    int box = *a;
    *a = *b;
    *b = box;
}
