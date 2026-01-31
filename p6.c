#include <stdio.h>

int alloc[100][100], max[100][100], available[100], need[100][100], work[100], seq[100], finish[100],needc[100][100];
int rn, pn;

int safety() {
    int i, j, k, m, l = 0;
    for (i = 0; i < rn; i++) {
        work[i] = available[i];
    }
    for (i = 0; i < pn; i++) {
        finish[i] = 0;
    }
    printf("Need Matrix : \n");
    for (i = 0; i < pn; i++) {
        for (j = 0; j < rn; j++) {
            needc[i][j] = max[i][j] - alloc[i][j];
            printf("%d ", needc[i][j]);
        }
        printf("\n");
    }
    int f, flag;
    for (i = 0; i < pn; i++) {
        for (j = 0; j < pn; j++) {
            f = 0;
            if (finish[j] == 0) {
                for (k = 0; k < rn; k++) {
                    if (needc[j][k] > work[k]) {
                        f = 1;
                        break;
                    }
                }
                if (f == 0) {
                    for (m = 0; m < rn; m++) {
                        work[m] += alloc[j][m];
                    }
                    finish[j] = 1;
                    seq[l] = j + 1;
                    l++;
                }
            }
        }
    }
    flag = 0;
    for (i = 0; i < pn; i++) {
        if (finish[i] == 0) {
            flag = 1;
            break;
        }
    }

    if (flag != 1) {
        printf("The given state is safe.\nThe safe sequence is : ");
        for (i = 0; i < l; i++) {
            printf("P%d ", seq[i]);
        }
        printf("\n");
        return 1;
    } else {
        printf("The given state is not safe.\n");
        return 0;
    }
}

int main() {
    int i, j, k;
    printf("Enter the number of resource types : ");
    scanf("%d", &rn);
    printf("Enter the number of processes : ");
    scanf("%d", &pn);

    printf("Enter the number of instances of each resource type allocated to processes :\n");
    for (i = 0; i < pn; i++) {
        printf("P%d : ", i + 1);
        for (j = 0; j < rn; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }
    printf("Enter the maximum number of instances of each resource type allocated to processes : \n");
    for (i = 0; i < pn; i++) {
        printf("P%d : ", i + 1);
        for (j = 0; j < rn; j++) {
            scanf("%d", &max[i][j]);
        }
    }
    printf("Enter the number of instances of each resource type available : ");
    for (i = 0; i < rn; i++) {
        scanf("%d", &available[i]);
    }

    printf("Need Matrix : \n");
    for (i = 0; i < pn; i++) {
        for (j = 0; j < rn; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }
    int s = safety();
    if (s == 1) {
        int check, n, adr;
        printf("Does any other process request for more resources :(0:No/1:yes) : ");
        scanf("%d", &check);
        if (check == 1) {
            printf("Enter the process no which is requesting for resources : ");
            scanf("%d", &n);
            printf("Enter the additional resources requested : ");
            for (i = 0; i < rn; i++) {
                scanf("%d", &adr);
                if (adr > available[i] || adr > need[n-1][i]) {
                    printf("Request cannot be granted.\n");
                    return 0;
                }
                available[i] -= adr;
                alloc[n-1][i] += adr;
            }
            s = safety();
        }
    }
    return 0;
}
