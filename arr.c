#include "stdio.h"
int maximum(int []);
int minimum(int []);


void main(){
    int x[10] = {11, 2, 3, 4, -5, 6, 7, 8, 9, 10};

    printf("The maximum is %i \n", maximum (x));
    printf("The minimum is %i \n", minimum (x));

    
}
int maximum(int Kian[]){
    int max = Kian[0];

    for(int i = 0; i < 10; i++){
        if(Kian[i] > max)
           max = Kian[i];
    }

    return max;
}

int minimum(int Mata[]){
    int min = Mata[0];

    for(int i = 0; i < 10; i++){
        if(Mata[i] < min)
           min = Mata[i];
    }

    return min;
}
