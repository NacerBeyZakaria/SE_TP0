#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

pthread_t t1,t2,t3;
int NbTours ,i ;
sem_t mutex;
int points1 = 0;
int points2 = 0;

typedef struct {
    int c1;
    int c2;
} Params;

Params p;

void* choiceone(){
    p.c1 = rand() % 3 + 1;
    switch (p.c1){
        case 1 : printf("Player one choose Rock\n"); break;
        case 2 : printf("Player one choose Scissors\n"); break;
        case 3 : printf("Player one choose Paper\n"); break;
    }
    pthread_exit((void*)1);
}

void* choicetwo(){
    p.c2 = rand() % 3 + 1;
    switch (p.c2){
        case 1 : printf("Player two choose Rock\n"); break;
        case 2 : printf("Player two choose Scissors\n"); break;
        case 3 : printf("Player two choose Paper\n"); break;
    }
    pthread_exit((void*)1);
}

void* update(void* args){
    Params* data = (Params*) args;

    int c1 = data->c1;
    int c2 = data->c2;

    if (c1 == c2){
        printf("Its a tie ! . Score is P1:%d , P2:%d \n",points1 ,points2);
    }else if ((c1==1 && c2==2)||(c1==2 && c2==3) || (c1==3 && c2==1)){
        points1++;
        printf("The player one has won ! . Score is P1:%d , P2:%d \n",points1 ,points2);
    }else {
        points2++;
        printf("The player two has won ! . Score is P1:%d , P2:%d \n",points1 ,points2);
    }

    pthread_exit((void*)1);
}

int main(){
    srand(time(NULL));   

    sem_init(&mutex ,0 ,1);

    printf("Enter the number of rounds :");
    scanf("%d" ,&NbTours);

    for(i=0 ; i < NbTours ;i++){
        pthread_create(&t1,NULL ,choiceone,NULL);
        pthread_create(&t2,NULL ,choicetwo,NULL);

        pthread_join(t1 ,NULL);
        pthread_join(t2 ,NULL);

        sem_wait(&mutex);
        pthread_create(&t3 ,NULL ,update ,&p);
        pthread_join(t3 ,NULL);
        sem_post(&mutex);
    }

    sem_destroy(&mutex);

    return 0;
}
