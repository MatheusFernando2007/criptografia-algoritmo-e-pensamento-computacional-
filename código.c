/*
 * Atividade 2 - Criptografia Simples (Cifra de César + Sequência Numérica)
 * Disciplina: Algoritmo e Pensamento Computacional - UNICID
 *
 * Aluno: Matheus Fernando Garcia de Oliveira - RGM 46864075
 *
 * O que o programa faz:
 *   1) Pede uma palavra (até 15 letras, sem acento, sem espaço, sem número)
 *   2) Pede o valor do SHIFT (de 1 a 25)
 *   3) Camada 1: Cifra de César normal -> cada letra anda SHIFT posições
 *   4) Camada 2: soma a sequência de Fibonacci ao deslocamento de cada letra
 *                -> deslocamento da letra i = SHIFT + fibonacci[i]
 *   5) Grava o resultado e os parâmetros no arquivo resultado_criptografia.txt
 *
 * Para compilar:  gcc criptografia.c -o criptografia
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LETRAS 15          /* tamanho máximo da palavra */
#define TAM_LINHA 256          /* tamanho do buffer de leitura */
#define NOME_ARQUIVO "resultado_criptografia.txt"


/* Lê uma linha do teclado e tira o \n do final.
   Retorna 1 se leu e 0 se acabou a entrada. */
int lerLinha(char texto[], int tamanho) {
    int c;

    if (fgets(texto, tamanho, stdin) == NULL) {
        return 0;
    }

    if (strchr(texto, '\n') == NULL) {
        /* a pessoa digitou mais do que cabia, joga o resto fora */
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    } else {
        texto[strcspn(texto, "\n")] = '\0';
    }
    return 1;
}


/* Pede a palavra até a pessoa digitar uma válida.
   Já deixa tudo em minúsculo (normalização). */
void lerPalavra(char palavra[]) {
    char linha[TAM_LINHA];
    int valida, i, tamanho;
    char c;

    do {
        valida = 1;
        printf("Digite a palavra (ate %d letras, sem acentos, espacos ou numeros): ", MAX_LETRAS);

        if (!lerLinha(linha, TAM_LINHA)) {
            printf("\nEntrada encerrada.\n");
            exit(0);
        }

        tamanho = strlen(linha);

        if (tamanho == 0) {
            printf("Erro: voce nao digitou nada.\n");
            valida = 0;
        } else if (tamanho > MAX_LETRAS) {
            printf("Erro: a palavra tem %d letras e o maximo e %d.\n", tamanho, MAX_LETRAS);
            valida = 0;
        } else {
            /* confere letra por letra se está entre A-Z ou a-z */
            for (i = 0; i < tamanho; i++) {
                c = linha[i];
                if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
                    printf("Erro: so pode ter letras de A a Z (sem acento, espaco ou numero).\n");
                    valida = 0;
                    break;
                }
            }
        }
    } while (!valida);

    /* passa pra minúsculo e guarda */
    for (i = 0; i < tamanho; i++) {
        palavra[i] = tolower(linha[i]);
    }
    palavra[tamanho] = '\0';
}


/* Pede o SHIFT até ser um número inteiro de 1 a 25 */
int lerShift() {
    char linha[TAM_LINHA];
    int shift = 0;
    int ok;

    do {
        ok = 1;
        printf("Digite o valor do SHIFT (de 1 a 25): ");

        if (!lerLinha(linha, TAM_LINHA)) {
            printf("\nEntrada encerrada.\n");
            exit(0);
        }

        if (sscanf(linha, "%d", &shift) != 1) {
            printf("Erro: isso nao e um numero inteiro.\n");
            ok = 0;
        } else if (shift < 1 || shift > 25) {
            printf("Erro: o SHIFT tem que ficar entre 1 e 25.\n");
            ok = 0;
        }
    } while (!ok);

    return shift;
}


/* Gera os n primeiros números de Fibonacci: 1, 1, 2, 3, 5, 8, 13... */
void gerarFibonacci(int fib[], int n) {
    int i;

    fib[0] = 1;
    fib[1] = 1;
    for (i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }
}


/* CAMADA 1 - Cifra de César
   Todas as letras andam o mesmo tanto (SHIFT).
   O % 26 faz a volta no alfabeto (depois do z volta pro a). */
void cifraCesar(char original[], char resultado[], int shift) {
    int i;
    int posicao;   /* a = 0, b = 1, ... z = 25 */

    for (i = 0; original[i] != '\0'; i++) {
        posicao = original[i] - 'a';
        posicao = (posicao + shift) % 26;
        resultado[i] = 'a' + posicao;
    }
    resultado[i] = '\0';
}


/* CAMADA 2 - Sequência numérica
   Cada letra anda um tanto diferente: SHIFT + sequencia[i] */
void cifraComSequencia(char original[], char resultado[], int shift, int sequencia[]) {
    int i;
    int posicao;
    int deslocamento;

    for (i = 0; original[i] != '\0'; i++) {
        posicao = original[i] - 'a';
        deslocamento = shift + sequencia[i];
        posicao = (posicao + deslocamento) % 26;
        resultado[i] = 'a' + posicao;
    }
    resultado[i] = '\0';
}


/* Mostra na tela como cada letra foi calculada (ajuda a conferir a conta) */
void mostrarPassoAPasso(char original[], char final[], int shift, int sequencia[]) {
    int i;

    printf("\nPasso a passo da camada 2:\n");
    printf("Letra | Fibonacci | Deslocamento (SHIFT + Fib) | Resultado\n");
    printf("------+-----------+----------------------------+----------\n");
    for (i = 0; original[i] != '\0'; i++) {
        printf("  %c   |   %5d   |           %5d            |    %c\n",
               original[i], sequencia[i], shift + sequencia[i], final[i]);
    }
}


/* Grava o resultado no arquivo de log.
   Abre com "a" (append) para não apagar as execuções anteriores. */
void gravarLog(char codificada[], int shift, int quantidade) {
    FILE *arquivo;
    time_t agora;
    struct tm *dataHora;
    char texto[40];

    arquivo = fopen(NOME_ARQUIVO, "a");
    if (arquivo == NULL) {
        printf("Erro: nao consegui abrir o arquivo %s para gravar.\n", NOME_ARQUIVO);
        return;
    }

    agora = time(NULL);
    dataHora = localtime(&agora);
    strftime(texto, sizeof(texto), "%d/%m/%Y %H:%M:%S", dataHora);

    fprintf(arquivo, "===== Execucao em %s =====\n", texto);
    fprintf(arquivo, "Palavra codificada: %s\n", codificada);
    fprintf(arquivo, "SHIFT: %d\n", shift);
    fprintf(arquivo, "Sequencia: Fibonacci\n");
    fprintf(arquivo, "Quantidade de letras: %d\n", quantidade);
    fprintf(arquivo, "\n");

    fclose(arquivo);
    printf("\nResultado gravado no arquivo %s\n", NOME_ARQUIVO);
}


int main() {
    char palavra[MAX_LETRAS + 1];
    char camada1[MAX_LETRAS + 1];
    char camada2[MAX_LETRAS + 1];
    char resposta[TAM_LINHA];
    int fibonacci[MAX_LETRAS];
    int shift, quantidade;
    int repetir;

    /* gera a sequência uma vez só, serve pra todas as execuções */
    gerarFibonacci(fibonacci, MAX_LETRAS);

    printf("=== Criptografia Simples: Cifra de Cesar + Fibonacci ===\n\n");

    do {
        /* 1) entradas */
        lerPalavra(palavra);
        shift = lerShift();
        quantidade = strlen(palavra);

        printf("Sequencia usada: Fibonacci\n");

        /* 2) camadas */
        cifraCesar(palavra, camada1, shift);
        cifraComSequencia(palavra, camada2, shift, fibonacci);

        /* 3) resultados na tela */
        printf("\nPalavra original (normalizada): %s\n", palavra);
        printf("Camada 1 (Cesar, SHIFT %d): %s\n", shift, camada1);
        printf("Camada 2 (Cesar + Fibonacci): %s\n", camada2);
        mostrarPassoAPasso(palavra, camada2, shift, fibonacci);

        /* 4) log em arquivo */
        gravarLog(camada2, shift, quantidade);

        /* 5) quer fazer outra? */
        printf("\nQuer codificar outra palavra? (s/n): ");
        repetir = 0;
        if (lerLinha(resposta, TAM_LINHA)) {
            if (resposta[0] == 's' || resposta[0] == 'S') {
                repetir = 1;
                printf("\n");
            }
        }
    } while (repetir);

    printf("\nFim do programa.\n");
    return 0;
}
