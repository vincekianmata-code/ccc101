// Name: Vince Kian M. Mata
// Section: B182

#include <stdio.h>
#include <string.h>

struct Student {
    char name[30];
    int score;
};

int main() {
    struct Student list[3] = {
        {"Ana Reyes", 88},
        {"Ben Cruz", 92},
        {"Carla Dizon", 79}
    };

    int best_idx = 0;
    char query[30];
    int matched = 0;

    // Display each student's name length and score while tracking the highest score
    for (int idx = 0; idx < 3; idx++) {
        size_t name_len = strlen(list[idx].name);
        printf("%d. %s (%zu letters) - %d\n", idx + 1, list[idx].name, name_len, list[idx].score);

        if (list[idx].score > list[best_idx].score) {
            best_idx = idx;
        }
    }

    printf("Top scorer: %s with %d\n", list[best_idx].name, list[best_idx].score);

    // Read full name input and strip the trailing newline character
    printf("Enter a name to search: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';

    // Search for an exact name match in the student list
    for (int idx = 0; idx < 3; idx++) {
        if (strcmp(query, list[idx].name) == 0) {
            printf("%s is on the list, score %d\n", list[idx].name, list[idx].score);
            matched = 1;
            break;
        }
    }

    if (matched == 0) {
        printf("not found\n");
    }

    return 0;
}
