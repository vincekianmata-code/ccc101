// Name: Vince Kian M. Mata
// Section: B182

#include <stdio.h>

#define SIZE 6

int main() {
    int scores[SIZE];
    int sum = 0;
    int highest, highIndex = 0;
    int lowest, lowIndex = 0;
    int aboveAvg = 0;
    double avg;

    printf("Enter %d scores: ", SIZE);
    for (int i = 0; i < SIZE; i++) {
        scanf("%d", &scores[i]);
        sum += scores[i];
    }

    avg = (double)sum / SIZE;

    highest = scores[0];
    lowest = scores[0];

    for (int i = 1; i < SIZE; i++) {
        if (scores[i] > highest) {
            highest = scores[i];
            highIndex = i;
        }
        if (scores[i] < lowest) {
            lowest = scores[i];
            lowIndex = i;
        }
    }

    for (int i = 0; i < SIZE; i++) {
        if (scores[i] > avg) {
            aboveAvg++;
        }
    }

    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", avg);
    printf("Highest: %d at index %d\n", highest, highIndex);
    printf("Lowest: %d at index %d\n", lowest, lowIndex);
    printf("Scores above average: %d\n", aboveAvg);

    return 0;
}
