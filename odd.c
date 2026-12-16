#include "stdio.h"

void main() {
    int kian;
    int mata;
    printf("input a number: ");
    scanf("%d", &kian);
    mata = kian;
    while(kian>=1){
        
        mata = mata - 2;
    }

    if(mata==0){
    printf("the number %d is even", kian);
    }else{
    printf("the number %d is odd", kian);
    }
}