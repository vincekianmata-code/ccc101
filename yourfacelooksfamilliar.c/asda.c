#include "stdio.h"

int maximun (int kian[]){
    int max = kian[0];

    for (int i = 1; i < 5; i++) {
        if (kian[i] > max) {
            max = kian[i];
        }
    }
    return max;
}

int minimum (int mata[]){
    int min = mata[0];

    for (int i = 1; i < 5; i++) {
        if (mata[i] < min) {
            min = mata[i];
        }
    }
    return min;
}
   
void main() {
    int kian[10], mata[10];

    printf("Enter 10 numbers: \n");
    for (int i = 0; i < 10; i++) {
        scanf("%i", &kian[i]);
    }
    printf("The maximum number is: %i\n", maximun(kian));
    printf("The minimum number is: %i\n", minimum(kian));

}

   


