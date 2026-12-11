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

/* Retorna 1 se o nome tem pelo menos uma letra e nenhum numero; 0 caso contrario */
int nomeValido(char nome[]) {
    int temLetra = 0;

    for (int i = 0; nome[i] != '\0'; i++) {
        char c = nome[i];

        if (c >= '0' && c <= '9') {
            return 0;                       /* encontrou numero: invalido */
        }
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            temLetra = 1;                   /* encontrou pelo menos uma letra */
        }
    }
    return temLetra;
}

/* Retorna quantos dias tem o mes informado, considerando ano bissexto */
int diasNoMes(int mes, int ano) {
    int bissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);

    switch (mes) {
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        case 2:
            if (bissexto) {
                return 29;
            } else {
                return 28;
            }
        default:
            return 31;
    }
}

/* Retorna 1 se a data existe e esta dentro do intervalo aceito; 0 caso contrario */
int dataValida(int dia, int mes, int ano) {
    if (ano < ANO_MINIMO || ano > ANO_ATUAL) {
        return 0;
    }
    if (mes < 1 || mes > 12) {
        return 0;
    }
    if (dia < 1 || dia > diasNoMes(mes, ano)) {
        return 0;
    }
    return 1;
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

/* Le o nome do aluno ate que seja valido */
void lerNome(char nome[]) {
    int tam, valido;

    do {
        printf("Digite o nome completo: ");
        fgets(nome, MAX_NOME, stdin);
        verificarFimEntrada();

        valido = 1;
        tam = strlen(nome);

        if (tam > 0 && nome[tam - 1] == '\n') {
            nome[tam - 1] = '\0';           /* remove o Enter do final */
        } else {
            limparEntrada();                /* nome maior que o vetor */
            printf("Nome muito longo! Use ate %d caracteres.\n", MAX_NOME - 2);
            valido = 0;
        }

        if (valido && !nomeValido(nome)) {
            printf("Nome invalido! Nao pode ser vazio nem conter numeros.\n");
            valido = 0;
        }
    } while (!valido);
}

/* Le a data de nascimento e guarda no vetor: data[0]=dia, data[1]=mes, data[2]=ano */
void lerData(int data[]) {
    int dia, mes, ano, lidos, valida;
    char resto;

    do {
        printf("Digite a data de nascimento (dd/mm/aaaa): ");
        lidos = scanf("%d/%d/%d%c", &dia, &mes, &ano, &resto);
        verificarFimEntrada();

        if (lidos != 4 || resto != '\n') {
            limparEntrada();
            printf("Formato invalido! Use dd/mm/aaaa.\n");
            valida = 0;
        } else if (!dataValida(dia, mes, ano)) {
            printf("Data inexistente ou fora do intervalo (%d a %d).\n",
                   ANO_MINIMO, ANO_ATUAL);
            valida = 0;
        } else {
            valida = 1;
        }
    } while (!valida);

    data[0] = dia;
    data[1] = mes;
    data[2] = ano;
}

/* Le a nota de uma prova e so retorna quando ela for valida */
float lerNota(int numeroProva) {
    float nota;
    int lidos, valida = 0;
    char resto;

    while (!valida) {
        printf("Digite a nota da prova %d (%.0f a %.0f): ",
               numeroProva, NOTA_MIN, NOTA_MAX);
        lidos = scanf("%f%c", &nota, &resto);
        verificarFimEntrada();

        if (lidos != 2 || resto != '\n') {
            limparEntrada();
            printf("Entrada invalida! Digite um numero (use ponto, ex.: 7.5).\n");
        } else if (!(nota >= NOTA_MIN && nota <= NOTA_MAX)) {
            printf("Nota invalida! A nota deve estar entre %.0f e %.0f.\n",
                   NOTA_MIN, NOTA_MAX);
        } else {
            valida = 1;
        }
    }
    return nota;
}

/* ---------- Processamento do vetor de notas ---------- */

float calcularMedia(float notas[], int n) {
    float soma = 0.0f;

    for (int i = 0; i < n; i++) {
        soma += notas[i];
    }
    return soma / n;
}

float maiorNota(float notas[], int n) {
    float maior = notas[0];

    for (int i = 1; i < n; i++) {
        if (notas[i] > maior) {
            maior = notas[i];
        }
    }
    return maior;
}

float menorNota(float notas[], int n) {
    float menor = notas[0];

    for (int i = 1; i < n; i++) {
        if (notas[i] < menor) {
            menor = notas[i];
        }
    }
    return menor;
}

/* ---------- Exibicao ---------- */

void exibirResultado(char nome[], int data[], float notas[], int n) {
    float media = calcularMedia(notas, n);

    printf("\n========= RESULTADO =========\n");
    printf("Aluno: %s\n", nome);
    printf("Nascimento: %02d/%02d/%04d\n", data[0], data[1], data[2]);

    for (int i = 0; i < n; i++) {
        printf("Prova %d: %5.2f\n", i + 1, notas[i]);
    }

    printf("Maior nota: %5.2f\n", maiorNota(notas, n));
    printf("Menor nota: %5.2f\n", menorNota(notas, n));
    printf("Media:      %5.2f\n", media);

    if (media >= MEDIA_APROVACAO) {
        printf("Situacao:   Aprovado(a)\n");
    } else {
        printf("Situacao:   Reprovado(a)\n");
    }
}

/* ---------- Funcao principal ---------- */

int main(void) {
    char nome[MAX_NOME];
    int data[3];                    /* dia, mes e ano */
    float notas[NUM_PROVAS];
    int alunoCadastrado = 0;        /* 0 = nao, 1 = sim */
    int notasCadastradas = 0;
    int opcao;

    printf("=== Sistema de Cadastro de Aluno e Notas ===\n");

    do {
        opcao = lerOpcao();

        switch (opcao) {
            case 1:
                lerNome(nome);
                lerData(data);
                printf("\nAluno %s cadastrado(a) com sucesso!\n", nome);

                if (notasCadastradas) {
                    printf("Aviso: as notas anteriores foram apagadas.\n");
                }
                alunoCadastrado = 1;
                notasCadastradas = 0;   /* novo aluno comeca sem notas */
                break;

            case 2:
                if (!alunoCadastrado) {
                    printf("Cadastre o aluno primeiro (opcao 1).\n");
                } else {
                    for (int i = 0; i < NUM_PROVAS; i++) {
                        notas[i] = lerNota(i + 1);
                    }
                    notasCadastradas = 1;
                    printf("Notas cadastradas com sucesso!\n");
                }
                break;

            case 3:
                if (!alunoCadastrado || !notasCadastradas) {
                    printf("Cadastre o aluno e as notas antes de ver o resultado.\n");
                } else {
                    exibirResultado(nome, data, notas, NUM_PROVAS);
                }
                break;

            case 0:
                printf("Encerrando o programa. Ate logo!\n");
                break;

            default:
                printf("Opcao inexistente! Escolha 0, 1, 2 ou 3.\n");
        }
    } while (opcao != 0);

    return 0;
}