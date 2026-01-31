#include <stdio.h>

// Function to draw Gantt chart
void draw_gantt_chart(int duration[], int n) {
    int i, j;
    int max_duration = 0;

    // Find the maximum duration
    for (i = 0; i < n; i++) {
        if (duration[i] > max_duration) {
            max_duration = duration[i];
        }
    }

    // Print Gantt chart
    printf("Gantt Chart:\n");
    printf(" ");
    for (i = 0; i < max_duration; i++) {
        printf("-");
    }
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("|");
        for (j = 0; j < duration[i]; j++) {
            printf(" ");
        }
        printf("|");
    }
    printf("\n");

    printf(" ");
    for (i = 0; i < max_duration; i++) {
        printf("-");
    }
    printf("\n");

    // Print task numbers
    printf(" ");
    for (i = 0; i < n; i++) {
        printf("%d", i + 1);
        for (j = 0; j < duration[i] - 1; j++) {
            printf(" ");
        }
    }
    printf("%d\n", n);
}

int main() {
    int duration[] = {2, 3, 1, 4}; // Duration of tasks
    int n = sizeof(duration) / sizeof(duration[0]); // Number of tasks

    // Draw Gantt chart
    draw_gantt_chart(duration, n);

    return 0;
}
