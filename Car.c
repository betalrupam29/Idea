#include <stdio.h>
#include <string.h>

#define CAPACITY 10
#define MAX 100

int main() {
    char garage[CAPACITY][MAX];   // stack of cars
    int move_count[CAPACITY];     // movement count
    int top = -1;                 // stack top

    char action;
    char plate[MAX];

    while (scanf(" %c %s", &action, plate) != EOF) {

        // 🚘 ARRIVAL
        if (action == 'A') {
            printf("Car %s arrives. ", plate);

            if (top == CAPACITY - 1) {
                printf("Garage is full. Car leaves.\n");
            } else {
                top++;
                strcpy(garage[top], plate);
                move_count[top] = 0;
                printf("Car parked.\n");
            }
        }

        // 🚗 DEPARTURE
        else if (action == 'D') {
            printf("Car %s departs. ", plate);

            char temp[CAPACITY][MAX];
            int temp_move[CAPACITY];
            int temp_top = -1;
            int found = 0;

            // Remove cars until found
            while (top >= 0) {
                if (strcmp(garage[top], plate) == 0) {
                    printf("Moved %d times.\n", move_count[top]);
                    top--;   // remove the car
                    found = 1;
                    break;
                } else {
                    // move blocking car
                    move_count[top]++;
                    temp_top++;
                    strcpy(temp[temp_top], garage[top]);
                    temp_move[temp_top] = move_count[top];
                    top--;
                }
            }

            if (!found) {
                printf("Car not found.\n");
            }

            // Restore cars
            while (temp_top >= 0) {
                top++;
                strcpy(garage[top], temp[temp_top]);
                move_count[top] = temp_move[temp_top];
                temp_top--;
            }
        }
    }

    return 0;
}
