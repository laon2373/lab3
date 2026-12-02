#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define REPEAT 5

int flag = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// 자식 쓰레드 실행 함수
void *child(void *arg)
{
    (void)arg;

    for (int i = 0; i < REPEAT; i++)
    {
        pthread_mutex_lock(&mutex);

        // 자식 쓰레드의 실행 순서가 될 때까지 대기
        while (flag != 0)
            pthread_cond_wait(&cond, &mutex);

        printf("hello child\n");
        sleep(1);

        // 부모 쓰레드로 실행 순서 변경
        flag = 1;
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(void)
{
    pthread_t tid;

    // 자식 쓰레드 생성
    if (pthread_create(&tid, NULL, child, NULL) != 0)
    {
        fprintf(stderr, "Thread creation failed\n");
        return 1;
    }

    // 부모 쓰레드 실행
    for (int i = 0; i < REPEAT; i++)
    {
        pthread_mutex_lock(&mutex);

        // 부모 쓰레드의 실행 순서가 될 때까지 대기
        while (flag != 1)
            pthread_cond_wait(&cond, &mutex);

        printf("hello parent\n");
        sleep(1);

        // 자식 쓰레드로 실행 순서 변경
        flag = 0;
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    // 자식 쓰레드 종료 대기
    pthread_join(tid, NULL);

    // 동기화 객체 해제
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}