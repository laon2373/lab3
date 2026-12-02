#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 3
#define PRODUCERS 2
#define CONSUMERS 2
#define ITEMS 5

int buffer[BUFFER_SIZE];
int in = 0, out = 0, count = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;

// 생산자 쓰레드
void *producer(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < ITEMS; i++)
    {
        int item = id * 100 + i + 1;

        pthread_mutex_lock(&mutex);

        // 버퍼가 가득 찬 경우 대기
        while (count == BUFFER_SIZE)
            pthread_cond_wait(&not_full, &mutex);

        // 버퍼에 데이터 삽입
        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        count++;

        printf("Producer %d: Produced %d (Buffer: %d/%d)\n",
               id, item, count, BUFFER_SIZE);

        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);

        usleep(100000);
    }

    return NULL;
}

// 소비자 쓰레드
void *consumer(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < ITEMS; i++)
    {
        pthread_mutex_lock(&mutex);

        // 버퍼가 비어 있는 경우 대기
        while (count == 0)
            pthread_cond_wait(&not_empty, &mutex);

        // 버퍼에서 데이터 추출
        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        count--;

        printf("Consumer %d: Consumed %d (Buffer: %d/%d)\n",
               id, item, count, BUFFER_SIZE);

        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);

        usleep(300000);
    }

    return NULL;
}

int main(void)
{
    pthread_t producers[PRODUCERS];
    pthread_t consumers[CONSUMERS];

    int producer_ids[PRODUCERS] = {1, 2};
    int consumer_ids[CONSUMERS] = {1, 2};

    // 생산자 쓰레드 생성
    for (int i = 0; i < PRODUCERS; i++)
        pthread_create(&producers[i], NULL, producer,
                       &producer_ids[i]);

    // 소비자 쓰레드 생성
    for (int i = 0; i < CONSUMERS; i++)
        pthread_create(&consumers[i], NULL, consumer,
                       &consumer_ids[i]);

    // 모든 쓰레드의 종료 대기
    for (int i = 0; i < PRODUCERS; i++)
        pthread_join(producers[i], NULL);

    for (int i = 0; i < CONSUMERS; i++)
        pthread_join(consumers[i], NULL);

    // 동기화 객체 해제
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);

    printf("\nAll producers and consumers completed.\n");
    printf("Final buffer count: %d\n", count);

    return 0;
}