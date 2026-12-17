#ifndef MEDIA_H
#define MEDIA_H

#include <stddef.h>

#define MEDIA_NOTA_MINIMA 0.0
#define MEDIA_NOTA_MAXIMA 10.0

typedef enum {
    MEDIA_SUCESSO = 0,
    MEDIA_ERRO_ARGUMENTO,
    MEDIA_ERRO_QUANTIDADE,
    MEDIA_ERRO_NOTA,
    MEDIA_ERRO_PESO,
    MEDIA_ERRO_CALCULO
} MediaErro;

typedef enum {
    SITUACAO_REPROVADO = 0,
    SITUACAO_APROVADO,
    SITUACAO_RECUPERACAO
} SituacaoAcademica;

MediaErro calcular_media_simples(const double notas[], size_t quantidade,
                                 double *media);

MediaErro calcular_media_ponderada(const double notas[], const double pesos[],
                                   size_t quantidade, double *media);

MediaErro classificar_situacao(double media, double media_minima,
                               SituacaoAcademica *situacao);

const char *media_descrever_erro(MediaErro erro);

#endif
