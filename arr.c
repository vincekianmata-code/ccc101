#include "stdio.h"
int maximum(int []);
int minimum(int []);


void main(){
    int x[10] = {11, 2, 3, 4, -5, 6, 7, 8, 9, 10};

    printf("The maximum is %i \n", maximum (x));
    printf("The minimum is %i \n", minimum (x));

    
}
int maximum(int Zoe[]){
    int max = Zoe[0];

    for(int i = 0; i < 10; i++){
        if(Zoe[i] > max)
           max = Zoe[i];
    }

    return max;
}

int minimum(int Dumaog[]){
    int min = Dumaog[0];

    for(int i = 0; i < 10; i++){
        if(Dumaog[i] < min)
           min = Dumaog[i];
    }

    return min;
}