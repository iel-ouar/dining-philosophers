# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>

void    *print_2(void *arg)
{
    (void)arg;
    for (int i = 0; i < 100; i++)
        printf("2");
    pthread_exit(NULL);
}

int main(void)
{
    pthread_t t1;

    pthread_create(&t1, NULL, print_2, NULL);
    pthread_join(t1, NULL);
    for(int i = 0; i < 100; i++)
        printf("1");
}