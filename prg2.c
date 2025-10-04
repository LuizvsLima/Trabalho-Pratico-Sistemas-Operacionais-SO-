#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMANDO 256

void shell_primitivo() {
    char comando[MAX_COMANDO];

    printf("Shell Primitivo\n");
    printf("Digite o nome de um dos 21 comandos para executar (ou 'sair' para encerrar):\n");

    while (1) {
        // Exibe o prompt
        printf("shell> ");
        fflush(stdout);

        // Lê o comando do usuário
        if (fgets(comando, MAX_COMANDO, stdin) == NULL) {
            perror("Erro ao ler comando");
            break;
        }

        // Remove o caractere de nova linha do comando
        comando[strcspn(comando, "\n")] = '\0';

        // Verifica se o usuário quer sair
        if (strcmp(comando, "sair") == 0) {
            printf("Encerrando o shell.\n");
            break;
        }

        // Cria um processo filho para executar o comando
        pid_t pid = fork();

        if (pid < 0) {
            perror("Erro ao criar processo");
            continue;
        } else if (pid == 0) {
            // Processo filho: executa o comando
            execlp(comando, comando, NULL);
            // Se execlp falhar, exibe erro e encerra o processo filho
            perror("Erro ao executar comando");
            exit(EXIT_FAILURE);
        } else {
            // Processo pai: espera o filho terminar
            int status;
            waitpid(pid, &status, 0);
        }
    }
}

int main() {
    shell_primitivo();
    return 0;
}
