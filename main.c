#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    int fd[2], fd1[2];
    pid_t pid, pid2;

    pipe(fd);    //prima pipe
    pipe(fd1);   // pipe dove c'è provesso padre

    pid = fork();

//elfo a
    if (pid == 0) {
        close(fd[0]); // utilizzo questa pipe e chiudo la lettura

        close(fd1[0]); //pipe padre non utilizzata in questo processo
        close(fd1[1]);

        srand(time(NULL));

        for (int i = 0; i < 10; i++) {
            int peso = rand() % 20 + 1;
            write(fd[1], &peso, sizeof(int));
            printf("Elfo A ---->invio giocattolo da %d kg\n", peso);
        }

        close(fd[1]); //chiudiamo quando abbiamo finito la scrittura
        exit(0);
    } //processo padre

    // CREO  ELFO B
    pid2 = fork();

    if (pid2 == 0) {
        close(fd[1]); //chiudiamo la scrittura perche dobbiamo leggere il dato dell'altra pipe
        close(fd1[0]); //disattiviamo la lettura perche dobbiamo inserire il dato per il padre

        int peso;
        while (read(fd[0], &peso, sizeof(int)) > 0){ //finche non finisco i dati continua a leggere i dati che si trovano nell pipe precedente e nel caso il peso è minore di 15{
            if (peso <= 15) {                            //inseriamo nella nuova pipe i pesi
                write(fd1[1], &peso, sizeof(int));
                printf("Elfo B: accetto giocattolo da %d kg\n", peso);
            } else {
                printf("Elfo B: scarto giocattolo da %d kg\n", peso);
            }
        }

        close(fd[0]);
        close(fd1[1]);
        exit(0);
    }

    //elfo c processo padre
    close(fd[0]);
    close(fd[1]);
    close(fd1[1]); //abbiamo bisogno solo d ella lettura perche dobbiamo leggere i dati degli altri processi

    int peso;
    int totale = 0;
    int count = 0;

    while (read(fd1[0], &peso, sizeof(int)) > 0) {
        totale += peso;
        count++;
        printf("Elfo C: ricevo giocattolo da %d kg\n", peso);
    }

    close(fd1[0]);

    wait(NULL);//QUESTO SERVE PERCHE ATTENDO CHE I FIGLI FINISCANO DI FARE
    wait(NULL);

    printf("\nPeso totale della slitta: %d kg con %d giocattoli\n",
           totale, count);

    return 0;
}