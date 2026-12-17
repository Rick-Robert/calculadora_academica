#include <stdio.h>
#include <string.h>
#include "historico.h"

#define MAX_REGISTROS 100
#define TAM_DESCRICAO 200

static char historico[MAX_REGISTROS][TAM_DESCRICAO];
static int quantidade = 0;

void historico_registrar(const char *descricao) {
    if (quantidade < MAX_REGISTROS) {
        if (descricao != NULL &&
            strlen(descricao) < TAM_DESCRICAO) {
            strcpy(historico[quantidade], descricao);
            quantidade++;
        }
    } else {
        printf("Historico cheio.\n");
    }
}

void historico_consultar(void) {
    if (quantidade == 0) {
        printf("Historico vazio.\n");
        return;
    }

    printf("\n===== HISTORICO DE CALCULOS =====\n");

    for (int i = 0; i < quantidade; i++) {
        printf("%d - %s\n", i + 1, historico[i]);
    }
}

void historico_limpar(void) {
    quantidade = 0;
    printf("Historico limpo.\n");
}