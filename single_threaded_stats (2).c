#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

int main() {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) { //check if file opened successfully 
        perror("Error opening file");
        return 1; //exit if file cannot be opened 
    }

    //variables to measure execution time 
    struct timeval start, end;
    gettimeofday(&start, NULL);//start timing 

    //variables for computation
    double num, sum = 0.0;//num stores each number, while sum accumulates total 
    long count = 0;//counter for total numbers read 

    //read each floating point number from the file and update sum and count
    while (fscanf(fp, "%lf", &num) == 1) {
        sum += num; 
        count++;  
    }

    fclose(fp);//close the file when done 

    gettimeofday(&end, NULL);//end timing 

    //calculate elapsed time in milliseconds 
    double elapsed = (end.tv_sec - start.tv_sec) * 1000.0;
    elapsed += (end.tv_usec - start.tv_usec) / 1000.0;
//results 
    printf("Count: %ld\n", count);
    printf("Sum: %f\n", sum);
    printf("Average: %f\n", sum / count);
    printf("Time taken: %.3f ms\n", elapsed);

    return 0;
}
