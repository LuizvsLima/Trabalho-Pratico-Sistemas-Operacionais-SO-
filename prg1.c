#include <stdio.h>
#include <stdlib.h>

void imprimir_versao_sistema() {
    printf("Versão do Sistema Operacional\n");
    system("cat /etc/os-release");//esse comando 
    printf("\n");
}

void imprimir_arquivo_txt(const char *LUIZVICTOR) {
    FILE *file = fopen(LUIZVICTOR, "r");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo");
        return;
    }

    printf("=== Conteúdo do arquivo %s ===\n", LUIZVICTOR);
    char linha[256];
    while (fgets(linha, sizeof(linha), file)) {
        printf("%s", linha);
    }
    fclose(file);
    printf("\n");
}

void executar_comandos_processos() {
    printf("=== Comandos relacionados a processos ===\n");

    printf("\n1. Listando processos (ps):\n");
    system("ps");

    printf("\n2. Exibindo visão geral dos processos (top -b -n 1):\n");
    system("top -b -n 1");

    printf("\n3. Encontrando processos do bash (pgrep bash):\n");
    system("pgrep bash");

    printf("\n4. Encontrando PID do systemd (pidof systemd):\n");
    system("pidof systemd");

    printf("\n5. Listando sinais disponíveis (kill -l):\n");
    system("kill -l");

    printf("\n6. Tempo de atividade do sistema (uptime):\n");
    system("uptime");

    printf("\n7. Processos em segundo plano (jobs):\n");
    system("jobs");
    printf("\n");
}

int main() {
    // Imprime a versão do sistema operacional
    imprimir_versao_sistema();

    // Imprime o conteúdo do arquivo info.txt
    imprimir_arquivo_txt("LUIZVICTOR.TXT");

    // Executa os comandos relacionados a processos
    executar_comandos_processos();

    return 0;
}
