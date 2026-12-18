
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <float.h>

#include "media.h"
#include "historico.h"
#include "projecao.h"

#define MAX_AVALIACOES 50
#define TAM_ENTRADA 128
#define TAM_DESCRICAO 200
#define MEDIA_MINIMA_APROVACAO 6.0

/* Estados possíveis da leitura do terminal. */
typedef enum {
    LEITURA_OK,
    LEITURA_EOF,
    LEITURA_ERRO,
    LEITURA_LONGA
} EstadoLeitura;

/* --------------------------------------------------
   LEITURA SEGURA DE LINHAS
   -------------------------------------------------- */

static EstadoLeitura ler_linha(char entrada[], size_t tamanho)
{
    size_t comprimento;
    int caractere;

    if (entrada == NULL || tamanho < 2) {
        return LEITURA_ERRO;
    }

    if (fgets(entrada, (int)tamanho, stdin) == NULL) {
        return ferror(stdin) ? LEITURA_ERRO : LEITURA_EOF;
    }

    comprimento = strlen(entrada);

    if (comprimento > 0 && entrada[comprimento - 1] == '\n') {
        entrada[comprimento - 1] = '\0';
        return LEITURA_OK;
    }

    /*
     * Não encontrou '\n' no buffer.
     * Verifica se a linha terminou exatamente no limite
     * ou se existem caracteres excedentes.
     */
    caractere = getchar();

    if (caractere == '\n' || caractere == EOF) {
        if (caractere == EOF && ferror(stdin)) {
            return LEITURA_ERRO;
        }

        return LEITURA_OK;
    }

    /* Descarta o restante da linha excessivamente longa. */
    while (caractere != '\n' && caractere != EOF) {
        caractere = getchar();
    }

    if (ferror(stdin)) {
        return LEITURA_ERRO;
    }

    return LEITURA_LONGA;
}

/* --------------------------------------------------
   CONVERSAO DE TEXTO PARA DOUBLE
   -------------------------------------------------- */

static int converter_double(const char *entrada, double *valor)
{
    char copia[TAM_ENTRADA];
    char *fim;
    size_t i;
    int virgulas = 0;
    int pontos = 0;

    if (entrada == NULL || valor == NULL) {
        return 0;
    }

    if (strlen(entrada) >= sizeof(copia)) {
        return 0;
    }

    strcpy(copia, entrada);

    /* Aceita vírgula ou ponto como separador decimal. */
    for (i = 0; copia[i] != '\0'; i++) {
        if (copia[i] == ',') {
            virgulas++;
            copia[i] = '.';
        } else if (copia[i] == '.') {
            pontos++;
        }
    }

    if (virgulas > 1 || (virgulas > 0 && pontos > 0)) {
        return 0;
    }

    errno = 0;
    *valor = strtod(copia, &fim);

    if (fim == copia || errno == ERANGE || !isfinite(*valor)) {
        return 0;
    }

    /* Não permite caracteres extras após o número. */
    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    return *fim == '\0';
}

/* --------------------------------------------------
   LEITURA DE NUMEROS REAIS
   -------------------------------------------------- */

/*
 * minimo_exclusivo:
 * 0 = aceita valor igual ao mínimo.
 * 1 = exige valor estritamente maior que o mínimo.
 */
static EstadoLeitura ler_double(
    const char *mensagem,
    double minimo,
    double maximo,
    int minimo_exclusivo,
    double *valor)
{
    char entrada[TAM_ENTRADA];
    double numero;
    EstadoLeitura estado;

    while (1) {
        printf("%s", mensagem);

        estado = ler_linha(entrada, sizeof(entrada));

        if (estado == LEITURA_EOF || estado == LEITURA_ERRO) {
            return estado;
        }

        if (estado == LEITURA_LONGA) {
            printf("Entrada muito longa. Tente novamente.\n");
            continue;
        }

        if (!converter_double(entrada, &numero)) {
            printf("Valor invalido. Digite um numero finito.\n");
            continue;
        }

        if (minimo_exclusivo ? numero <= minimo : numero < minimo) {
            printf("O valor deve ser maior que %.2f.\n", minimo);
            continue;
        }

        if (numero > maximo) {
            printf("O valor deve ser no maximo %.2f.\n", maximo);
            continue;
        }

        *valor = numero;
        return LEITURA_OK;
    }
}

/* --------------------------------------------------
   LEITURA DE NUMEROS INTEIROS
   -------------------------------------------------- */

static EstadoLeitura ler_inteiro(
    const char *mensagem,
    int minimo,
    int maximo,
    int *valor)
{
    char entrada[TAM_ENTRADA];
    char *fim;
    long numero;
    EstadoLeitura estado;

    while (1) {
        printf("%s", mensagem);

        estado = ler_linha(entrada, sizeof(entrada));

        if (estado == LEITURA_EOF || estado == LEITURA_ERRO) {
            return estado;
        }

        if (estado == LEITURA_LONGA) {
            printf("Entrada muito longa. Tente novamente.\n");
            continue;
        }

        errno = 0;
        numero = strtol(entrada, &fim, 10);

        if (fim == entrada || errno == ERANGE) {
            printf("Digite um numero inteiro valido.\n");
            continue;
        }

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (*fim != '\0') {
            printf("Digite somente um numero inteiro.\n");
            continue;
        }

        if (numero < minimo || numero > maximo) {
            printf("Valor fora do intervalo permitido (%d a %d).\n",
                   minimo, maximo);
            continue;
        }

        *valor = (int)numero;
        return LEITURA_OK;
    }
}

/* --------------------------------------------------
   TRATAMENTO DE ENCERRAMENTO DA ENTRADA
   -------------------------------------------------- */

static int verificar_leitura(EstadoLeitura estado)
{
    if (estado == LEITURA_EOF) {
        printf("\nEntrada encerrada. Finalizando programa.\n");
        return 0;
    }

    if (estado == LEITURA_ERRO) {
        fprintf(stderr, "\nErro ao ler a entrada do terminal.\n");
        return 0;
    }

    return 1;
}

/* --------------------------------------------------
   CLASSIFICACAO ACADEMICA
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

/* --------------------------------------------------
   EXIBICAO E REGISTRO DO RESULTADO
   -------------------------------------------------- */

static void exibir_resultado(double media, const char *tipo)
{
    MediaErro erro;
    SituacaoAcademica situacao;
    char descricao[TAM_DESCRICAO];

    printf("\n========== RESULTADO ==========\n");
    printf("Calculo: %s\n", tipo);
    printf("Media: %.2f\n", media);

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

    printf("===============================\n\n");
}

/* --------------------------------------------------
   MEDIA SIMPLES
   -------------------------------------------------- */

static int executar_media_simples(void)
{
    double notas[MAX_AVALIACOES];
    double media;

    int quantidade;
    int i;

    MediaErro erro;
    EstadoLeitura estado;

    printf("\n===== MEDIA SIMPLES =====\n");

    estado = ler_inteiro(
        "Quantidade de avaliacoes (1 a 50): ",
        1,
        MAX_AVALIACOES,
        &quantidade
    );

    if (!verificar_leitura(estado)) {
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

        estado = ler_double(
            mensagem,
            MEDIA_NOTA_MINIMA,
            MEDIA_NOTA_MAXIMA,
            0,
            &notas[i]
        );

        if (!verificar_leitura(estado)) {
            return 0;
        }
    }

    erro = calcular_media_simples(
        notas,
        (size_t)quantidade,
        &media
    );

    if (erro != MEDIA_SUCESSO) {
        printf("Erro no calculo: %s\n",
               media_descrever_erro(erro));
        return 1;
    }

    exibir_resultado(media, "Media simples");

    return 1;
}

/* --------------------------------------------------
   MEDIA PONDERADA
   -------------------------------------------------- */

static int executar_media_ponderada(void)
{
    double notas[MAX_AVALIACOES];
    double pesos[MAX_AVALIACOES];
    double media;

    int quantidade;
    int i;

    MediaErro erro;
    EstadoLeitura estado;

    printf("\n===== MEDIA PONDERADA =====\n");

    estado = ler_inteiro(
        "Quantidade de avaliacoes (1 a 50): ",
        1,
        MAX_AVALIACOES,
        &quantidade
    );

    if (!verificar_leitura(estado)) {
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

        estado = ler_double(
            mensagem,
            MEDIA_NOTA_MINIMA,
            MEDIA_NOTA_MAXIMA,
            0,
            &notas[i]
        );

        if (!verificar_leitura(estado)) {
            return 0;
        }

        snprintf(
            mensagem,
            sizeof(mensagem),
            "Digite o peso da avaliacao %d (maior que zero): ",
            i + 1
        );

        estado = ler_double(
            mensagem,
            0.0,
            DBL_MAX,
            1,
            &pesos[i]
        );

        if (!verificar_leitura(estado)) {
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
        printf("Erro no calculo: %s\n",
               media_descrever_erro(erro));
        return 1;
    }

    exibir_resultado(media, "Media ponderada");

    return 1;
}

/* --------------------------------------------------
   LEITURA DE CATEGORIAS (PARA PROJECAO E SIMULACAO)
   -------------------------------------------------- */

#define MAX_CATEGORIAS 10

static void exibir_meta(const char *titulo, const Meta *meta)
{
    printf("\n%s:\n", titulo);
    switch (meta->status) {
        case META_JA_GARANTIDA:
            printf("  Meta ja garantida (mesmo tirando 0 no que falta)!\n");
            break;
        case META_POSSIVEL:
            printf("  Nota necessaria em cada avaliacao pendente: %.2f\n",
                   meta->nota_necessaria);
            break;
        case META_IMPOSSIVEL:
            printf("  Impossivel atingir (nem tirando 10 no que falta).\n");
            break;
        default:
            printf("  Status desconhecido.\n");
            break;
    }
}

static int ler_categorias(
    Categoria categorias[],
    Avaliacao matriz_itens[][MAX_AVALIACOES],
    int *qtd_categorias,
    int modo_simulacao)
{
    EstadoLeitura estado;
    int c, i;

    estado = ler_inteiro(
        "Quantidade de categorias (ex: provas, trabalhos) (1 a 10): ",
        1,
        MAX_CATEGORIAS,
        qtd_categorias
    );
    if (!verificar_leitura(estado)) {
        return 0;
    }

    for (c = 0; c < *qtd_categorias; c++) {
        char msg[100];
        int qtd_itens;

        printf("\n--- Categoria %d ---\n", c + 1);

        estado = ler_double(
            "Peso desta categoria na media final (maior que zero): ",
            0.0,
            DBL_MAX,
            1,
            &categorias[c].peso_na_media_final
        );
        if (!verificar_leitura(estado)) {
            return 0;
        }

        estado = ler_inteiro(
            "Quantidade de avaliacoes nesta categoria (1 a 50): ",
            1,
            MAX_AVALIACOES,
            &qtd_itens
        );
        if (!verificar_leitura(estado)) {
            return 0;
        }

        categorias[c].quantidade = (size_t)qtd_itens;
        categorias[c].itens = matriz_itens[c];

        for (i = 0; i < qtd_itens; i++) {
            int ja_feita;

            printf("  Avaliacao %d:\n", i + 1);

            estado = ler_double(
                "    Peso dentro da categoria (maior que zero): ",
                0.0,
                DBL_MAX,
                1,
                &matriz_itens[c][i].peso
            );
            if (!verificar_leitura(estado)) {
                return 0;
            }

            estado = ler_inteiro(
                "    Ja foi feita? (1 = Sim, 0 = Nao/Pendente): ",
                0,
                1,
                &ja_feita
            );
            if (!verificar_leitura(estado)) {
                return 0;
            }

            matriz_itens[c][i].ja_feita = ja_feita;

            if (ja_feita) {
                snprintf(msg, sizeof(msg),
                         "    Nota obtida (0 a 10): ");
                estado = ler_double(
                    msg,
                    MEDIA_NOTA_MINIMA,
                    MEDIA_NOTA_MAXIMA,
                    0,
                    &matriz_itens[c][i].nota
                );
                if (!verificar_leitura(estado)) {
                    return 0;
                }
            } else if (modo_simulacao) {
                snprintf(msg, sizeof(msg),
                         "    Nota hipotetica para simulacao (0 a 10): ");
                estado = ler_double(
                    msg,
                    MEDIA_NOTA_MINIMA,
                    MEDIA_NOTA_MAXIMA,
                    0,
                    &matriz_itens[c][i].nota
                );
                if (!verificar_leitura(estado)) {
                    return 0;
                }
            } else {
                matriz_itens[c][i].nota = 0.0;
            }
        }
    }

    return 1;
}

/* --------------------------------------------------
   PROJECAO DE NOTAS (OPCAO 3)
   -------------------------------------------------- */

static int executar_projecao_notas(void)
{
    Categoria categorias[MAX_CATEGORIAS];
    Avaliacao matriz_itens[MAX_CATEGORIAS][MAX_AVALIACOES];
    int qtd_categorias;
    Meta para_aprovacao, para_recuperacao;
    MediaErro erro;
    char descricao[TAM_DESCRICAO];

    printf("\n===== NOTA NECESSARIA PARA APROVACAO =====\n");

    if (!ler_categorias(categorias, matriz_itens, &qtd_categorias, 0)) {
        return 0;
    }

    erro = projetar_notas(
        categorias,
        (size_t)qtd_categorias,
        &para_aprovacao,
        &para_recuperacao
    );

    if (erro != MEDIA_SUCESSO) {
        printf("Erro na projecao: %s\n", media_descrever_erro(erro));
        return 1;
    }

    printf("\n========== RESULTADO DA PROJECAO ==========\n");
    exibir_meta("Para aprovacao direta (media 6.00)", &para_aprovacao);
    exibir_meta("Para chegar a recuperacao (media 5.00)", &para_recuperacao);
    printf("===========================================\n\n");

    snprintf(
        descricao,
        sizeof(descricao),
        "Projecao de notas - Aprovacao: %s",
        para_aprovacao.status == META_JA_GARANTIDA ? "Garantida" :
        para_aprovacao.status == META_IMPOSSIVEL   ? "Impossivel" : "Possivel"
    );
    historico_registrar(descricao);

    return 1;
}

/* --------------------------------------------------
   NOTA NA RECUPERACAO (OPCAO 4)
   -------------------------------------------------- */

static int executar_nota_recuperacao(void)
{
    char descricao[TAM_DESCRICAO];

    printf("\n===== NOTA NECESSARIA NA RECUPERACAO =====\n");
    printf("Conforme a regra definida, a nota minima fixa na prova de recuperacao eh: %.2f\n",
           PROJECAO_NOTA_PROVA_RECUPERACAO);

    snprintf(
        descricao,
        sizeof(descricao),
        "Recuperacao - Nota minima fixa: %.2f",
        PROJECAO_NOTA_PROVA_RECUPERACAO
    );
    historico_registrar(descricao);

    return 1;
}

/* --------------------------------------------------
   SIMULACAO DE NOTAS FUTURAS (OPCAO 5)
   -------------------------------------------------- */

static int executar_simulacao_notas(void)
{
    Categoria categorias[MAX_CATEGORIAS];
    Avaliacao matriz_itens[MAX_CATEGORIAS][MAX_AVALIACOES];
    int qtd_categorias;
    double media_final;
    ResultadoProjetado resultado;
    MediaErro erro;
    char descricao[TAM_DESCRICAO];

    printf("\n===== SIMULAR NOTAS FUTURAS =====\n");

    if (!ler_categorias(categorias, matriz_itens, &qtd_categorias, 1)) {
        return 0;
    }

    erro = simular_notas(
        categorias,
        (size_t)qtd_categorias,
        &media_final,
        &resultado
    );

    if (erro != MEDIA_SUCESSO) {
        printf("Erro na simulacao: %s\n", media_descrever_erro(erro));
        return 1;
    }

    printf("\n========== RESULTADO DA SIMULACAO ==========\n");
    printf("Media final projetada: %.2f\n", media_final);
    switch (resultado) {
        case PROJECAO_APROVADO:
            printf("Resultado: APROVADO!\n");
            break;
        case PROJECAO_RECUPERACAO:
            printf("Resultado: RECUPERACAO.\n");
            break;
        case PROJECAO_REPROVADO:
            printf("Resultado: REPROVADO.\n");
            break;
        default:
            printf("Resultado desconhecido.\n");
            break;
    }
    printf("============================================\n\n");

    snprintf(
        descricao,
        sizeof(descricao),
        "Simulacao de notas - Media: %.2f",
        media_final
    );
    historico_registrar(descricao);

    return 1;
}

/* --------------------------------------------------
   MENU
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
   MAIN
   -------------------------------------------------- */

int main(void)
{
    int opcao;
    int continuar = 1;
    EstadoLeitura estado;

    printf("Bem-vindo a Calculadora Academica!\n");

    while (continuar) {
        exibir_menu();

        estado = ler_inteiro(
            "Digite uma opcao: ",
            0,
            7,
            &opcao
        );

        if (!verificar_leitura(estado)) {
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
                continuar = executar_projecao_notas();
                break;

            case 4:
                continuar = executar_nota_recuperacao();
                break;

            case 5:
                continuar = executar_simulacao_notas();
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
                /* Protecao adicional, embora a entrada ja seja validada. */
                printf("Opcao invalida.\n");
                break;
        }
    }

    return 0;
}
