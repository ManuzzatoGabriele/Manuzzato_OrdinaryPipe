#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main(void) {
    int fd[2];


    if (pipe(fd) == -1)
        exit(-1);

    pid_t pid = fork();

    if (pid == -1)
        exit(-1);

    if (pid == 0) {
        int n;
        printf("Enter the number of processes:\n");
        scanf("%d", &n);
        write(fd[1], &n, sizeof(int));
    }

    if (pid != 0) {
        int n;
        int somma = 0;
        srand(time(NULL));
        read(fd[0], &n, sizeof(int));
        int numbers[n];
        for (int i = 0; i < n; i++) {
            numbers[i] = rand() % 101;
            somma += numbers[i];
        }

        int media = somma / n;

        write(fd[1], &media, sizeof(int));
        write(fd[1], &somma, sizeof(int));
    }

    if (pid == 0) {
        read()
    }

    return 0;
}