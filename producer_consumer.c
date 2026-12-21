#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int *buffer;
int capacity;
int front = 0, rear = 0, count = 0;

int total_consumed = 0;
long long sum = 0;

int *arr;
int N, P, C;

int finished_producers = 0;

pthread_mutex_t mutex;
pthread_cond_t not_full;
pthread_cond_t not_empty;

struct thread_data
{
    int start;
    int end;
};

void insert(int value)
{
    pthread_mutex_lock(&mutex);

    while(count == capacity)
    {
        pthread_cond_wait(&not_full, &mutex);
    }

    buffer[rear] = value;
    rear = (rear + 1) % capacity;
    count++;

    pthread_cond_signal(&not_empty);

    pthread_mutex_unlock(&mutex);
}

int remove_element()
{
    pthread_mutex_lock(&mutex);
    while(count == 0 && finished_producers < P)
    {
        pthread_cond_wait(&not_empty, &mutex);
    }
    if(count == 0 && finished_producers == P)
    {
        pthread_mutex_unlock(&mutex);
        return -1;
    }
    int value = buffer[front];
    front = (front + 1) % capacity;
    count--;
    pthread_cond_signal(&not_full);
    pthread_mutex_unlock(&mutex);
    return value;
}

void* produce(void* arg)
{
    struct thread_data *data = (struct thread_data*)arg;
    for(int i = data->start; i < data->end; i++)
    {
        insert(arr[i]);
    }
    pthread_mutex_lock(&mutex);
    finished_producers++;
    pthread_cond_broadcast(&not_empty);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void* consume(void* arg)
{
    while(1)
    {
        int value = remove_element();
        if(value == -1)
        {
            break;
        }
        pthread_mutex_lock(&mutex);
        total_consumed++;
        sum += value;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main()
{
    scanf("%d %d %d %d", &N, &P, &C, &capacity);

    arr = malloc(N * sizeof(int));
    buffer = malloc(capacity * sizeof(int));

    for(int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i]);
    }

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    pthread_t producers[P], consumers[C];
    struct thread_data data[P];
    for(int i = 0; i < C; i++)
    {
        pthread_create(&consumers[i], NULL, consume, NULL);
    }
    int base = N / P;
    int remainder = N % P;
    int start = 0;

    for(int i = 0; i < P; i++)
    {
        int elements = base + (i < remainder ? 1 : 0);

        data[i].start = start;
        data[i].end = start + elements;

        start = data[i].end;
        pthread_create(&producers[i], NULL, produce, &data[i]);
    }

    for(int i = 0; i < P; i++)
    {
        pthread_join(producers[i], NULL);
    }

    for(int i = 0; i < C; i++)
    {
        pthread_join(consumers[i], NULL);
    }

    printf("Total elements consumed: %d\n", total_consumed);
    printf("Sum of elements: %lld\n", sum);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);

    free(arr);
    free(buffer);

    return 0;
}
