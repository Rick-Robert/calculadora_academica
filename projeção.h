#ifndef PROJECAO_H
#define PROJECAO_H

#include <stddef.h>

#include "media.h" /* MediaErro, limites de nota e calculo de media */

#define PROJECAO_MEDIA_APROVACAO   6.0
#define PROJECAO_MEDIA_RECUPERACAO 5.0
#define PROJECAO_NOTA_PROVA_RECUPERACAO 6.0 /* minimo fixo na prova */

typedef enum {
    META_JA_GARANTIDA, /* atinge mesmo tirando 0 no que falta */
    META_POSSIVEL,     /* precisa de uma nota entre 0 e 10 */
    META_IMPOSSIVEL    /* nao atinge nem tirando 10 no que falta */
} StatusMeta;

typedef struct {
    StatusMeta status;
    double nota_necessaria; /* valida apenas se status == META_POSSIVEL */
} Meta;

typedef enum {
    PROJECAO_APROVADO,    /* media >= 6 */
    PROJECAO_RECUPERACAO, /* 5 <= media < 6 */
    PROJECAO_REPROVADO    /* media < 5 */
} ResultadoProjetado;

/* Uma prova, um trabalho ou uma tarefa. */
typedef struct {
    double peso;  /* peso dentro da categoria (todos 1 = media simples) */
    double nota;  /* real se ja_feita; hipotetica na simulacao */
    int ja_feita; /* 1 = nota real, 0 = ainda falta */
} Avaliacao;

/* Grupo definido pelo usuario: provas, trabalhos, tarefas etc. */
typedef struct {
    double peso_na_media_final; /* ex.: 60 para provas, 30 trabalho, 10 tarefas */
    const Avaliacao *itens;
    size_t quantidade;          /* quantas provas, trabalhos ou tarefas */
} Categoria;

/* Nota necessaria em cada avaliacao pendente para passar direto
 * e para chegar pelo menos a recuperacao. */
MediaErro projetar_notas(const Categoria categorias[], size_t quantidade,
                         Meta *para_aprovacao, Meta *para_recuperacao);

/* Media final usando as notas reais e as hipoteticas das pendentes. */
MediaErro simular_notas(const Categoria categorias[], size_t quantidade,
                        double *media_final, ResultadoProjetado *resultado);

#endif
