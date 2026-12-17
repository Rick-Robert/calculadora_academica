#include "projecao.h"

#include <math.h>
#include <stdlib.h>

#define TOLERANCIA 1e-9 /* evita que 5.9999999999 conte como menor que 6 */
#define USAR_NOTA_INFORMADA (-1.0)

/*
 * Calcula a media final. Se nota_pendente >= 0, ela substitui a nota de todas
 * as avaliacoes pendentes; senao, usa a nota informada em cada uma.
 */
static MediaErro media_final_com(const Categoria categorias[], size_t quantidade,
                                 double nota_pendente, double *media_final)
{
    double *medias, *pesos_finais;
    MediaErro erro = MEDIA_SUCESSO;
    size_t c, i;

    if (categorias == NULL) {
        return MEDIA_ERRO_ARGUMENTO;
    }
    if (quantidade == 0) {
        return MEDIA_ERRO_QUANTIDADE;
    }

    medias = calloc(quantidade, sizeof *medias);
    pesos_finais = calloc(quantidade, sizeof *pesos_finais);
    if (medias == NULL || pesos_finais == NULL) {
        erro = MEDIA_ERRO_CALCULO;
    }

    for (c = 0; erro == MEDIA_SUCESSO && c < quantidade; c++) {
        const Categoria *cat = &categorias[c];
        double *notas, *pesos;

        if (cat->itens == NULL) {
            erro = MEDIA_ERRO_ARGUMENTO;
            break;
        }
        if (cat->quantidade == 0) {
            erro = MEDIA_ERRO_QUANTIDADE;
            break;
        }

        notas = calloc(cat->quantidade, sizeof *notas);
        pesos = calloc(cat->quantidade, sizeof *pesos);
        if (notas == NULL || pesos == NULL) {
            erro = MEDIA_ERRO_CALCULO;
        } else {
            for (i = 0; i < cat->quantidade; i++) {
                const Avaliacao *a = &cat->itens[i];
                int substituir = !a->ja_feita && nota_pendente >= 0.0;

                notas[i] = substituir ? nota_pendente : a->nota;
                pesos[i] = a->peso;
            }
            erro = calcular_media_ponderada(notas, pesos, cat->quantidade,
                                            &medias[c]);
        }
        free(notas);
        free(pesos);

        if (erro == MEDIA_SUCESSO) {
            /* corrige arredondamentos como 10.000000000000002 */
            medias[c] = fmin(medias[c], MEDIA_NOTA_MAXIMA);
            pesos_finais[c] = cat->peso_na_media_final;
        }
    }

    if (erro == MEDIA_SUCESSO) {
        erro = calcular_media_ponderada(medias, pesos_finais, quantidade,
                                        media_final);
    }

    free(medias);
    free(pesos_finais);
    return erro;
}

/* A media final cresce em linha reta com a nota tirada nas pendentes. */
static Meta calcular_meta(double alvo, double media_com_0, double media_com_10)
{
    Meta meta = {META_POSSIVEL, 0.0};

    if (media_com_0 >= alvo - TOLERANCIA) {
        meta.status = META_JA_GARANTIDA;
    } else if (media_com_10 < alvo - TOLERANCIA) {
        meta.status = META_IMPOSSIVEL;
    } else {
        meta.nota_necessaria = MEDIA_NOTA_MAXIMA * (alvo - media_com_0) /
                               (media_com_10 - media_com_0);
    }
    return meta;
}

MediaErro projetar_notas(const Categoria categorias[], size_t quantidade,
                         Meta *para_aprovacao, Meta *para_recuperacao)
{
    double com_0, com_10;
    size_t c, i, pendentes = 0;
    MediaErro erro;

    if (para_aprovacao == NULL || para_recuperacao == NULL) {
        return MEDIA_ERRO_ARGUMENTO;
    }

    erro = media_final_com(categorias, quantidade, MEDIA_NOTA_MINIMA, &com_0);
    if (erro != MEDIA_SUCESSO) {
        return erro;
    }
    erro = media_final_com(categorias, quantidade, MEDIA_NOTA_MAXIMA, &com_10);
    if (erro != MEDIA_SUCESSO) {
        return erro;
    }

    for (c = 0; c < quantidade; c++) {
        for (i = 0; i < categorias[c].quantidade; i++) {
            pendentes += !categorias[c].itens[i].ja_feita;
        }
    }
    if (pendentes == 0) {
        return MEDIA_ERRO_QUANTIDADE; /* nao ha o que projetar */
    }

    *para_aprovacao = calcular_meta(PROJECAO_MEDIA_APROVACAO, com_0, com_10);
    *para_recuperacao = calcular_meta(PROJECAO_MEDIA_RECUPERACAO, com_0, com_10);
    return MEDIA_SUCESSO;
}

MediaErro simular_notas(const Categoria categorias[], size_t quantidade,
                        double *media_final, ResultadoProjetado *resultado)
{
    double media;
    MediaErro erro;

    if (media_final == NULL || resultado == NULL) {
        return MEDIA_ERRO_ARGUMENTO;
    }

    erro = media_final_com(categorias, quantidade, USAR_NOTA_INFORMADA, &media);
    if (erro != MEDIA_SUCESSO) {
        return erro;
    }

    if (media >= PROJECAO_MEDIA_APROVACAO - TOLERANCIA) {
        *resultado = PROJECAO_APROVADO;
    } else if (media >= PROJECAO_MEDIA_RECUPERACAO - TOLERANCIA) {
        *resultado = PROJECAO_RECUPERACAO;
    } else {
        *resultado = PROJECAO_REPROVADO;
    }
    *media_final = media;
    return MEDIA_SUCESSO;
}
