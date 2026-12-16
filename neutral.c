#include "stdio.h"

void main() {
    int kian;
    float mata;

    printf("Enter two numbers: (int float) ");
    scanf("%i %f" , &kian, &dmata);

    if (kian == 0)  printf("%i is neutral.\n", kian);
    else if (kian < 0) printf("%i is negative.\n", kian);
    else printf("%i is positive.\n", kian);

        if (mata == 0)   printf("%f is neutral.\n", mata);
    else if (mata < 0) printf("%f is negative.\n", mata);
    else printf("%f is positive.\n", mata);
}
