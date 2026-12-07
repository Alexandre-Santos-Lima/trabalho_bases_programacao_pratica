#include <stdio.h>
#include <stdlib.h>   
#include <string.h>   

#define MAX_NOME        100     /* tamanho maximo do nome            */
#define NUM_PROVAS      3       /* quantidade de provas (tamanho do vetor) */
#define NOTA_MIN        0.0f
#define NOTA_MAX        10.0f
#define MEDIA_APROVACAO 6.0f
#define ANO_MINIMO      1900
#define ANO_ATUAL       2026

/* Descarta o que sobrou na linha digitada (ate o Enter ou fim da entrada) */
void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void verificarFimEntrada(void) {
    if (feof(stdin)) {
        printf("\nEntrada encerrada. Programa finalizado.\n");
        exit(0);
    }
}

/* ---------- Leituras ---------- */

/* Mostra o menu e le a opcao digitada (so aceita numero inteiro) */
int lerOpcao(void) {
    int opcao, lidos;
    char resto;

    printf("\n========== MENU ==========\n");
    printf("1 - Cadastrar aluno\n");
    printf("2 - Cadastrar notas\n");
    printf("3 - Ver resultado\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");

    lidos = scanf("%d%c", &opcao, &resto);
    verificarFimEntrada();

    while (lidos != 2 || resto != '\n') {
        limparEntrada();
        printf("Entrada invalida! Digite apenas o numero da opcao: ");
        lidos = scanf("%d%c", &opcao, &resto);
        verificarFimEntrada();
    }
    return opcao;
}

/* ---------- Funcao principal ---------- */

int main(void) {
    int opcao;

    printf("=== Sistema de Cadastro de Aluno e Notas ===\n");

    do {
        opcao = lerOpcao();

        switch (opcao) {
            case 0:
                printf("Encerrando o programa. Ate logo!\n");
                break;

            default:
                printf("Opcao inexistente! Escolha 0, 1, 2 ou 3.\n");
        }
    } while (opcao != 0);

    return 0;
}
