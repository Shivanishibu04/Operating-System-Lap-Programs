#include <stdio.h>

int isPageFound(int frame[], int n, int page) {
    for (int i = 0; i < n; i++) {
        if (frame[i] == page) {
            return 1;
        }
    }
    return 0;
}

void lfu(int fno, int pno, int frame[], int page[]) {
    int i, j, k, count = 0, pf = 0, index, min;
    int lfuArr[fno][pno];
    int frequency[fno];

    // Initialize frame and frequency arrays
    for (i = 0; i < fno; i++) {
        frame[i] = -1; // Use -1 to indicate empty frame
        frequency[i] = 0;
    }

    for (i = 0; i < pno; i++) { 
        if (isPageFound(frame, fno, page[i])){
            for (j = 0; j < fno; j++) {
                if (frame[j] == page[i]) {
                    frequency[j]++;
                    break;
                }
            }
        } else {
            pf++;
            if (count == fno) { // If frames are full
                min = frequency[0];
                index = 0;
                for (j = 1; j < fno; j++) {
                    if (frequency[j] < min) {
                        min = frequency[j];
                        index = j;
                    }
                }
                frame[index] = page[i];
                frequency[index] = 1;
            } else { // If there are empty frames
                frame[count] = page[i];
                frequency[count] = 1;
                count++;
            }
        }

        // Populate the LFU array for display
        for (j = 0; j < fno; j++) {
            lfuArr[j][i] = frame[j];
        }
    }

    // Display results
    printf("Pages\n");
    for (i = 0; i < pno; i++) {
        printf("%d  ", page[i]);
    }
    printf("\n");

    for (i = 0; i < fno; i++) {
        for (j = 0; j < pno; j++) {
            if (lfuArr[i][j] != -1) {
                printf("%d\t", lfuArr[i][j]);
            } else {
                printf(" \t");
            }
        }
        printf("\n");
    }
    printf("No. of page faults: %d\n", pf);
}

int main() {
    int fno, pno, frame[100], page[100];
    printf("Enter the number of frames: ");
    scanf("%d", &fno);
    printf("Enter the number of page requests: ");
    scanf("%d", &pno);
    printf("Enter the page string: ");
    for (int i = 0; i < pno; i++) {
        scanf("%d", &page[i]);
    }
    lfu(fno, pno, frame, page);
    return 0;
}
