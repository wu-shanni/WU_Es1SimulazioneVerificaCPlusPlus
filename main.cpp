#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

/*

int main() {
    int fd[2];

    if (pipe(fd) == -1) {
        std :: cout << "Pipe failed. \n";
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        std :: cout << "fork failed. \n";
        return 1;
    }

    if (pid == 0) {         //processo figlio
        close(fd[1]);
        char buffer[50];
        read(fd[0], buffer, strlen(buffer));
        std :: cout << "Figlio ha detto:" << buffer << "\n";

        close(fd[0]);
    } else {                //processo padre
        close(fd[0]);   //scrive e basta

        const char * messaggio = "Ciao dal padre";
        write(fd[1], messaggio, strlen(messaggio) + 1);

        close(fd[1]);
    }

    return 0;
}
*/



int main() {
    int pipe_pd[2];       //padre ---> figlio, manda i dati al figlio
    int pipe_fd[2];       //figlio ---> padre, manda il risultato al padre


    if (pipe(pipe_fd) == -1 || pipe(pipe_pd) == -1) {
        std::cout << "pipe failed.\n";
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        std::cout << "fork failed.\n";
        return 1;
    } else if (pid == 0) {          //Figlio
        close(pipe_pd[1]);              //legge e basta padre ---> figlio
        close(pipe_fd[0]);              //scrive e basta figlio ---> padre

        int a, b;
        char op;

        read(pipe_pd[0], &a, sizeof(a));
        read(pipe_pd[0], &b, sizeof(b));
        read(pipe_pd[0], &op, sizeof(op));

        close(pipe_pd[0]);

        int ris = 0;

        switch (op) {               //fa i calcoli
            case '+': ris = a + b; break;
            case '-': ris = a - b; break;
            case '*': ris = a * b; break;
            case '/':
                if (b == 0) {
                    std::cout << "Errore divisione per 0.\n";
                    ris = 0;
                } else {
                    ris = a / b;
                }
                break;
            case '%':
                if (b == 0) {
                    std::cout << "Errore divisione per 0.\n";
                    ris = 0;
                } else {
                    ris = a % b;
                }
            default:
                std::cout << "Operazione non valida.\n";
        }

        std :: cout << "Il figlio ha calcolato: " << a << " " << op << " " << b << " = " << ris << std::endl;

    write(pipe_fd[1], &ris, sizeof(ris));               //manda il risultato al padre

    close(pipe_fd[1]);
    } else {
        close(pipe_pd[0]);              // scrive padre->figlio
        close(pipe_fd[1]);               // legge figlio->padre

        int a = 15, b = 4;
        char op = '%';


        write(pipe_pd[1], &a, sizeof(a));
        write(pipe_pd[1], &b, sizeof(b));
        write(pipe_pd[1], &op, sizeof(op));

        close(pipe_pd[1]);

        wait(nullptr);


        int risultato;
        read(pipe_fd[0], &risultato, sizeof(risultato));

        std::cout << "Il padre ha ricevuto il risultato: " << risultato << std::endl;

        close(pipe_fd[0]);
    }
    return 0;
}