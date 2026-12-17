 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#include "media.h"
#include "historico.h"

#define MAX_AVALIACOES 50
#define TAM_ENTRADA 128
#define TAM_DESCRICAO 200

#define MEDIA_MINIMA_APROVACAO 6.0

/* --------------------------------------------------
   LEITURA E VALIDACAO DE ENTRADAS
   -------------------------------------------------- */

/*
 * Lê uma linha do teclado.
 * Retorna 1 em caso de sucesso e 0 em caso de EOF.
 * Descarta entradas maiores que o buffer.
 */
static int ler_linha(char entrada[], size_t tamanho)
{
    size_t comprimento;

    if (fgets(entrada, (int)tamanho, stdin) == NULL) {
        return 0;
    }

    comprimento = strlen(entrada);

    if (comprimento > 0 &&
        entrada[comprimento - 1] == '\n') {
        entrada[comprimento - 1] = '\0';
    } else if (!feof(stdin)) {
        int caractere;

        while ((caractere = getchar()) != '\n' &&
               caractere != EOF) {
            /* Descarta o restante da linha. */
        }

        printf("Entrada muito longa. Tente novamente.\n");
        return -1;
    }

    return 1;
}

/*
 * Converte uma entrada em double.
 * Aceita ponto ou vírgula como separador decimal.
 */
static int converter_double(const char *entrada, double *valor)
{
    char copia[TAM_ENTRADA];
    char *fim;
    size_t i;
    int encontrou_virgula = 0;
    int encontrou_ponto = 0;

    if (entrada == NULL || valor == NULL) {
        return 0;
    }

    if (strlen(entrada) >= sizeof(copia)) {
        return 0;
    }

    strcpy(copia, entrada);

    for (i = 0; copia[i] != '\0'; i++) {
        if (copia[i] == ',') {
            encontrou_virgula++;
            copia[i] = '.';
        } else if (copia[i] == '.') {
            encontrou_ponto++;
        }
    }

    if (encontrou_virgula > 1 ||
        (encontrou_virgula > 0 && encontrou_ponto > 0)) {
        return 0;
    }

    errno = 0;
    *valor = strtod(copia, &fim);

    if (copia == fim || errno == ERANGE ||
        !isfinite(*valor)) {
        return 0;
    }

    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    return *fim == '\0';
}

/*
 * Solicita um número dentro de um intervalo.
 * Retorna 0 se ocorrer EOF.
 */
static int ler_double(const char *mensagem,
                      double minimo,
                      double maximo,
                      double *valor)
{
    char entrada[TAM_ENTRADA];
    double numero;
    int resultado;

    while (1) {
        printf("%s", mensagem);

        resultado = ler_linha(entrada, sizeof(entrada));

        if (resultado == 0) {
            return 0;
        }

        if (resultado == -1) {
            continue;
        }

        if (!converter_double(entrada, &numero)) {
            printf("Valor invalido. Digite um numero valido.\n");
            continue;
        }

        if (numero < minimo || numero > maximo) {
            printf("Valor fora do intervalo permitido.\n");
            continue;
        }

        *valor = numero;
        return 1;
    }
}

/*
 * Lê um número inteiro dentro de um intervalo.
 */
static int ler_inteiro(const char *mensagem,
                       int minimo,
                       int maximo,
                       int *valor)
{
    char entrada[TAM_ENTRADA];
    char *fim;
    long numero;
    int resultado;

    while (1) {
        printf("%s", mensagem);

        resultado = ler_linha(entrada, sizeof(entrada));

        if (resultado == 0) {
            return 0;
        }

        if (resultado == -1) {
            continue;
        }

        errno = 0;
        numero = strtol(entrada, &fim, 10);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (entrada == fim || *fim != '\0' ||
            errno == ERANGE) {
            printf("Digite um numero inteiro valido.\n");
            continue;
        }

        if (numero < minimo || numero > maximo) {
            printf("Opcao ou quantidade fora do intervalo.\n");
            continue;
        }

        *valor = (int)numero;
        return 1;
    }
}

/* --------------------------------------------------
   EXIBICAO DE RESULTADOS
   -------------------------------------------------- */

static void exibir_situacao(SituacaoAcademica situacao)
{
    switch (situacao) {
        case SITUACAO_APROVADO:
            printf("Situacao: APROVADO!\n");
            break;

        case SITUACAO_RECUPERACAO:
            printf("Situacao: RECUPERACAO.\n");
            break;

        case SITUACAO_REPROVADO:
            printf("Situacao: REPROVADO.\n");
            break;

        default:
            printf("Situacao academica desconhecida.\n");
            break;
    }
}

/*
 * Apresenta a media, classifica a situacao
 * e registra o resultado no historico.
 */
static void exibir_resultado(double media,
                             const char *tipo)
{
    MediaErro erro;
    SituacaoAcademica situacao;
    char descricao[TAM_DESCRICAO];

    printf("\n===== RESULTADO =====\n");
    printf("Tipo de calculo: %s\n", tipo);
    printf("Media calculada: %.2f\n", media);

    erro = classificar_situacao(
        media,
        MEDIA_MINIMA_APROVACAO,
        &situacao
    );

    if (erro != MEDIA_SUCESSO) {
        printf("Erro na classificacao: %s\n",
               media_descrever_erro(erro));
        return;
    }

    exibir_situacao(situacao);

    snprintf(
        descricao,
        sizeof(descricao),
        "%s - Media: %.2f",
        tipo,
        media
    );

    historico_registrar(descricao);

    printf("=====================\n\n");
}

/* --------------------------------------------------
   CALCULO DE MEDIA SIMPLES
   -------------------------------------------------- */

static int executar_media_simples(void)
{
    double notas[MAX_AVALIACOES];
    double media;

    int quantidade;
    int i;

    MediaErro erro;

    printf("\n===== MEDIA SIMPLES =====\n");

    if (!ler_inteiro(
            "Quantidade de avaliacoes: ",
            1,
            MAX_AVALIACOES,
            &quantidade)) {
        return 0;
    }

    for (i = 0; i < quantidade; i++) {
        char mensagem[80];

        snprintf(
            mensagem,
            sizeof(mensagem),
            "Digite a nota %d (0 a 10): ",
            i + 1
        );

        if (!ler_double(
                mensagem,
                MEDIA_NOTA_MINIMA,
                MEDIA_NOTA_MAXIMA,
                &notas[i])) {
            return 0;
        }
    }

    erro = calcular_media_simples(
        notas,
        (size_t)quantidade,
        &media
    );

    if (erro != MEDIA_SUCESSO) {
        printf("Erro: %s\n",
               media_descrever_erro(erro));
        return 1;
    }

    exibir_resultado(media, "Media simples");

    return 1;
}

/* --------------------------------------------------
   CALCULO DE MEDIA PONDERADA
   -------------------------------------------------- */

static int executar_media_ponderada(void)
{
    double notas[MAX_AVALIACOES];
    double pesos[MAX_AVALIACOES];
    double media;

    int quantidade;
    int i;

    MediaErro erro;

    printf("\n===== MEDIA PONDERADA =====\n");

    if (!ler_inteiro(
            "Quantidade de avaliacoes: ",
            1,
            MAX_AVALIACOES,
            &quantidade)) {
        return 0;
    }

    for (i = 0; i < quantidade; i++) {
        char mensagem[80];

        snprintf(
            mensagem,
            sizeof(mensagem),
            "Digite a nota %d (0 a 10): ",
            i + 1
        );

        if (!ler_double(
                mensagem,
                MEDIA_NOTA_MINIMA,
                MEDIA_NOTA_MAXIMA,
                &notas[i])) {
            return 0;
        }

        snprintf(
            mensagem,
            sizeof(mensagem),
            "Digite o peso da avaliacao %d: ",
            i + 1
        );

        if (!ler_double(
                mensagem,
                0.0000000001,
                HUGE_VAL,
                &pesos[i])) {
            return 0;
        }
    }

    erro = calcular_media_ponderada(
        notas,
        pesos,
        (size_t)quantidade,
        &media
    );

    if (erro != MEDIA_SUCESSO) {
        printf("Erro: %s\n",
               media_descrever_erro(erro));
        return 1;
    }

    exibir_resultado(media, "Media ponderada");

    return 1;
}

/* --------------------------------------------------
   MENU PRINCIPAL
   -------------------------------------------------- */

static void exibir_menu(void)
{
    printf("\n");
    printf("========= NOTA CERTA =========\n\n");

    printf("1 - Calcular media simples\n");
    printf("2 - Calcular media ponderada\n");
    printf("3 - Calcular nota necessaria para aprovacao\n");
    printf("4 - Calcular nota necessaria na recuperacao\n");
    printf("5 - Simular notas futuras\n");
    printf("6 - Consultar historico de calculos\n");
    printf("7 - Limpar historico\n");
    printf("0 - Sair\n\n");
}

/* --------------------------------------------------
   FUNCAO PRINCIPAL
   -------------------------------------------------- */

int main(void)
{
    int opcao;
    int continuar = 1;

    printf("Bem-vindo a Calculadora Academica!\n");

    while (continuar) {

        exibir_menu();

        if (!ler_inteiro(
                "Digite uma opcao: ",
                0,
                7,
                &opcao)) {
            printf("\nEntrada encerrada. Finalizando programa.\n");
            break;
        }

        switch (opcao) {

            case 1:
                continuar = executar_media_simples();
                break;

            case 2:
                continuar = executar_media_ponderada();
                break;

            case 3:
                printf("\nFuncionalidade ainda nao integrada.\n");
                break;

            case 4:
                printf("\nFuncionalidade ainda nao integrada.\n");
                break;

            case 5:
                printf("\nFuncionalidade ainda nao integrada.\n");
                break;

            case 6:
                historico_consultar();
                break;

            case 7:
                historico_limpar();
                break;

            case 0:
                printf("\nEncerrando a Calculadora Academica.\n");
                continuar = 0;
                break;

            default:
                /* Protecao adicional do fluxo do menu. */
                printf("Opcao invalida.\n");
                break;
        }
    }

    return 0;
}
