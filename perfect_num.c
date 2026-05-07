#include <stdio.h>
#include <pthread.h>
#include <math.h>
#include <stdlib.h>


long long global_sum = 0;
long long N;
int num_t;
pthread_mutex_t lock;

struct range {
    int start;
    int end;
};

void* check_factor(void* arg) {
    struct range* r = (struct range*)arg;
    long long local_sum = 0;

    for (int i = r->start; i <= r->end; i++) {
        if (i == 0) continue; // Avoid division by zero

        if (N % i == 0) {
            
            local_sum += i;


            long long pair = N / i;

            
            if (pair != i && pair != N) {
                local_sum += pair;
            }
        }
    }

    pthread_mutex_lock(&lock);
    global_sum += local_sum;
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <N> <threads>\n", argv[0]);
        return 1;
    }


    N = atoll(argv[1]);
    num_t = atoi(argv[2]);

    if (N <= 1 || num_t <= 0) {
        printf("Not a Perfect Number (N must be > 1 and threads > 0)\n");
        return 0;
    }

    pthread_mutex_init(&lock, NULL);

    
    int limit = (int)sqrt(N);

    
    if (num_t > limit) num_t = limit;

    pthread_t t[num_t];
    struct range ranges[num_t];

    int chunk = limit / num_t;
    int start = 1;

    for (int i = 0; i < num_t; i++) {
        ranges[i].start = start;
        ranges[i].end = (i == num_t - 1) ? limit : (start + chunk - 1);
        
        pthread_create(&t[i], NULL, check_factor, &ranges[i]);
        start = ranges[i].end + 1;
    }

    for (int i = 0; i < num_t; i++) {
        pthread_join(t[i], NULL);
    }

    printf("Sum of divisors: %lld\n", global_sum);

    if (global_sum == N)
        printf("%lld is a Perfect Number\n", N);
    else
        printf("%lld is Not a Perfect Number\n", N);

    pthread_mutex_destroy(&lock);
    return 0;
}