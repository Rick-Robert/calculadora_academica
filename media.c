#include "media.h"

#include <math.h>

static int nota_valida(double nota)
{
    return isfinite(nota) && nota >= MEDIA_NOTA_MINIMA &&
           nota <= MEDIA_NOTA_MAXIMA;
}

MediaErro calcular_media_simples(const double notas[], size_t quantidade,
                                 double *media)
{
    size_t i;
    double soma = 0.0;

    if (notas == NULL || media == NULL) {
        return MEDIA_ERRO_ARGUMENTO;
    }
    if (quantidade <= 0) {
        return MEDIA_ERRO_QUANTIDADE;
    }

    for (i = 0; i < quantidade; i++) {
        if (!nota_valida(notas[i])) {
            return MEDIA_ERRO_NOTA;
        }
        soma += notas[i];
    }

    *media = soma / (double)quantidade;
    return MEDIA_SUCESSO;
}

MediaErro calcular_media_ponderada(const double notas[], const double pesos[],
                                   size_t quantidade, double *media)
{
    size_t i;
    double maior_peso = 0.0;
    double soma_pesos = 0.0;
    double soma_ponderada = 0.0;
    double resultado;

    if (notas == NULL || pesos == NULL || media == NULL) {
        return MEDIA_ERRO_ARGUMENTO;
    }
    if (quantidade == 0) {
        return MEDIA_ERRO_QUANTIDADE;
    }

    for (i = 0; i < quantidade; i++) {
        if (!nota_valida(notas[i])) {
            return MEDIA_ERRO_NOTA;
        }
        if (!isfinite(pesos[i]) || pesos[i] <= 0.0) {
            return MEDIA_ERRO_PESO;
        }
        if (pesos[i] > maior_peso) {
            maior_peso = pesos[i];
        }
    }

    for (i = 0; i < quantidade; i++) {
        double peso_normalizado = pesos[i] / maior_peso;

        soma_pesos += peso_normalizado;
        soma_ponderada += notas[i] * peso_normalizado;
    }

    if (!isfinite(soma_pesos) || !isfinite(soma_ponderada) ||
        soma_pesos <= 0.0) {
        return MEDIA_ERRO_CALCULO;
    }

    resultado = soma_ponderada / soma_pesos;
    if (!isfinite(resultado)) {
        return MEDIA_ERRO_CALCULO;
    }

    *media = resultado;
    return MEDIA_SUCESSO;
}

MediaErro classificar_situacao(double media, double media_minima,
                               SituacaoAcademica *situacao)
{
    if (situacao == NULL) {
        return MEDIA_ERRO_ARGUMENTO;
    }
    if (!nota_valida(media) || !nota_valida(media_minima)) {
        return MEDIA_ERRO_NOTA;
    }

    if (media >= media_minima) {
        *situacao = SITUACAO_APROVADO;
    } else if (media >= 5.0 && media < 6.0) {
        *situacao = SITUACAO_RECUPERACAO;
    } else {
        *situacao = SITUACAO_REPROVADO;
    }
    return MEDIA_SUCESSO;
}

const char *media_descrever_erro(MediaErro erro)
{
    switch (erro) {
    case MEDIA_SUCESSO:
        return "Operacao realizada com sucesso.";
    case MEDIA_ERRO_ARGUMENTO:
        return "Ponteiro de entrada ou saida invalido.";
    case MEDIA_ERRO_QUANTIDADE:
        return "Informe pelo menos uma avaliacao.";
    case MEDIA_ERRO_NOTA:
        return "As notas devem ser valores finitos entre 0 e 10.";
    case MEDIA_ERRO_PESO:
        return "Os pesos devem ser valores finitos maiores que zero.";
    case MEDIA_ERRO_CALCULO:
        return "Nao foi possivel representar o resultado do calculo.";
    default:
        return "Erro desconhecido.";
    }
}
