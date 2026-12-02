#include <stdio.h>
#include <pthread.h>

// 쓰레드 실행 함수
void *thread_func(void *arg)
{
    int num = *(int *)arg;

    printf("Thread %d: Running\n", num);

    // 쓰레드 종료 및 반환값 전달
    pthread_exit(arg);
}

int main(void)
{
    pthread_t tid[2];
    int num[2] = {1, 2};
    void *result;

    // 쓰레드 생성
    for (int i = 0; i < 2; i++)
    {
        if (pthread_create(&tid[i], NULL, thread_func, &num[i]) != 0)
        {
            fprintf(stderr, "Thread creation failed\n");
            return 1;
        }
    }

    // 쓰레드 종료 대기 및 반환값 확인
    for (int i = 0; i < 2; i++)
    {
        pthread_join(tid[i], &result);
        printf("Thread %d: Joined\n", *(int *)result);
    }

    printf("All threads completed.\n");

    return 0;
}