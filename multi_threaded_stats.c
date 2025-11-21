#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

typedef struct {
    long start; //start line index for this thread 
    long end; //end line index for this thread 
    double sum;  
    long count;  
} ThreadData;

ThreadData *threadData;
int numThreads;

//worker thread function
void* worker(void *arg) {
    long index = *(long*)arg;
    free(arg); //free memory allocated for argument 

    long start = threadData[index].start;
    long end = threadData[index].end;

    FILE *fp = fopen("data.txt", "r");
    if (!fp) {
        perror("Error opening file");
        pthread_exit(NULL);
    }

    double num;
    long line = 0;
    threadData[index].sum = 0.0;
    threadData[index].count = 0;

    //read numbers and accumulate sum/count for this thread's chunk
    while (fscanf(fp, "%lf", &num) == 1) {
        if (line >= start && line < end) {
            threadData[index].sum += num;
            threadData[index].count++;
        }
        line++;
        if (line >= end) break; //stoping after end line 
    }

    fclose(fp);
    pthread_exit(NULL);
}

//function to count total number of numbers in the file
long getLineCount(const char* filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0;

    double tmp;
    long count = 0;
    while (fscanf(fp, "%lf", &tmp) == 1) count++;//count each number 
    fclose(fp);
    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <num_threads>\n", argv[0]);
        return 1;
    }

    numThreads = atoi(argv[1]); //convert  argument to integer 
    long totalLines = getLineCount("data.txt");  // get total number of numbers 
    pthread_t threads[numThreads];
    threadData = malloc(sizeof(ThreadData) * numThreads);//allocate memory for thread info 

    long chunk = totalLines / numThreads; // calculaute lines per thread 
    for (long i = 0; i < numThreads; i++) {
        threadData[i].start = i * chunk;
        threadData[i].end = (i == numThreads - 1) ? totalLines : (i + 1) * chunk; // last thread handles remainder 
    }

    struct timeval startTime, endTime;
    gettimeofday(&startTime, NULL);// start timing 

    //create worker threads 
    for (long i = 0; i < numThreads; i++) {
        long *arg = malloc(sizeof(long));
        *arg = i;
        pthread_create(&threads[i], NULL, worker, arg);
    }

    double totalSum = 0.0;
    long totalCount = 0;

    //wait for all threads to finish and collect results 
    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
        totalSum += threadData[i].sum;
        totalCount += threadData[i].count;
    }

    gettimeofday(&endTime, NULL);//end timing 
    double elapsed = (endTime.tv_sec - startTime.tv_sec) * 1000.0;
    elapsed += (endTime.tv_usec - startTime.tv_usec) / 1000.0; //convert to milliseconds 

    //final results
    printf("Count: %ld\n", totalCount);
    printf("Sum: %f\n", totalSum);
    printf("Average: %f\n", totalSum / totalCount);
    printf("Time taken: %.3f ms\n", elapsed);

    free(threadData);
    return 0;
}
