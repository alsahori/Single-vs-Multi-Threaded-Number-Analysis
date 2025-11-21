#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    FILE *fp = fopen("data.txt", "w");//open file
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    srand(time(NULL));//generating million ranodm num
    for (int i = 0; i < 1000000; i++) {
        double num = (double)rand() / RAND_MAX;
        fprintf(fp, "%f\n", num);
    }

    fclose(fp);
    printf("data.txt generated with 1,000,000 random numbers.\n");
    return 0;
}
