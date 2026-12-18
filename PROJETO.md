# PROJETO.md — Calculadora Acadêmica (Nota Certa)

Documento de planejamento, requisitos e arquitetura (contexto para as interações com a IA).

## Problema e objetivo
Estudantes precisam saber sua situação (aprovado, recuperação, reprovado) e quanto precisam tirar nas avaliações que faltam, em disciplinas com pesos e categorias diferentes. A aplicação, de terminal e em C, calcula médias, classifica a situação, projeta notas necessárias, simula notas futuras e mantém um histórico da sessão.

## Regras de negócio
- Notas de 0 a 10; pesos maiores que zero.
- Aprovado: média >= 6,0. Recuperação: 5,0 <= média < 6,0. Reprovado: média < 5,0.
- Prova de recuperação: nota mínima fixa de 6,0.
- Histórico em memória: até 100 registros de até 199 caracteres.

## Requisitos funcionais
| ID | Requisito |
|----|-----------|
| RF01 | Exibir o menu (opções 1 a 7 e 0) e voltar a ele após cada operação |
| RF02 | Validar a opção do menu (inteiro de 0 a 7) sem encerrar em caso de erro |
| RF03 | Média simples (opção 1) via `calcular_media_simples` |
| RF04 | Média ponderada (opção 2) via `calcular_media_ponderada` |
| RF05 | Situação acadêmica via `classificar_situacao` |
| RF06 | Validar notas, pesos e quantidades; aceitar vírgula ou ponto |
| RF07 | Nota necessária para aprovação e recuperação (opção 3) |
| RF08 | Regra da prova de recuperação (opção 4) |
| RF09 | Simulação de notas futuras (opção 5) |
| RF10 | Registrar, consultar (6) e limpar (7) o histórico |
| RF11 | Exibir mensagem de erro dos módulos, sem resultado numérico |
| RF12 | Encerrar pela opção 0 ou ao fim da entrada |

## Arquitetura
| Arquivo | Responsável | Função |
|---------|-------------|--------|
| main.c | Pessoa 1 | Menu, leitura/validação de entradas, orquestração |
| media.h / media.c | Pessoa 2 | Médias, validação de notas/pesos, classificação, descrição de erros |
| projecao.h / projecao.c | Pessoa 3 | Nota necessária, simulação, metas impossíveis |
| historico.h / historico.c | Pessoa 4 | Registro, consulta e limpeza do histórico |
| README.md | Pessoa 4 | Instruções de uso |

Regra de projeto: os módulos não leem nem imprimem (exceto o histórico); o `main.c` faz toda a interação e chama os módulos pelos cabeçalhos.

## Compilação
```
gcc -std=c11 -Wall -Wextra -Wpedantic main.c media.c historico.c projecao.c -o nota_certa -lm
./nota_certa
```

## Fora do escopo
Interface gráfica, histórico em arquivo, várias disciplinas salvas, frequência mínima, descarte da menor nota, média mínima configurável.
