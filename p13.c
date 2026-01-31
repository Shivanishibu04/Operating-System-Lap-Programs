#include <stdio.h>
#include <string.h>

struct file {
    char fname[50];
    int sb, nob;
} f[20];

int main() {
    int i, j, k, n, s, bn, t, ind;
    char name[20];
    int block[100] = {0}; // Initialize all blocks to 0
    int flag;

    printf("Enter the number of files: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        flag = 0; // Reset flag for each new file
        printf("Enter file name: ");
        scanf("%s", name);
        printf("Enter starting block: ");
        scanf("%d", &s);
        printf("Enter the number of blocks: ");
        scanf("%d", &bn);

        ind = s;
        for (j = 0; j < bn; j++) {
            if (block[ind] == 1) {
                flag = 1;
                break;
            }
            ind++;
        }

        if (flag != 1) {
            strcpy(f[i].fname, name); 
            f[i].sb = s;
            f[i].nob = bn;
            ind = s;
            for (j = 0; j < bn; j++) {
                block[ind] = 1;
                ind++;
            }
        } else {
            printf("Error: Blocks are already allocated");
        }
    }

    printf("Enter the file name to be searched: ");
    scanf("%s", name);

    flag = 0; 
    for (i = 0; i < n; i++) {
        if (strcmp(name, f[i].fname) == 0) {
            flag = 1;
            ind = i;
            break;
        }
    }

    if (flag == 0) {
        printf("File not found\n");
    } else {
        printf("File name: %s\n", f[ind].fname);
        printf("Starting block: %d\n", f[ind].sb);
        printf("File size: %d\n", f[ind].nob);
        printf("Blocks allocated: ");
        for (i = 0; i < f[ind].nob; i++) {
            printf("%d ", f[ind].sb + i);
        }
        printf("\n");
    }

    return 0;
}
