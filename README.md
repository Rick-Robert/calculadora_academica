# Calculadora Acadêmica (Nota Certa)

Programa de terminal escrito em C que ajuda estudantes a acompanhar suas notas: calcula médias, informa se o aluno está aprovado, em recuperação ou reprovado, e mostra quanto ele precisa tirar nas avaliações que ainda faltam.

Trabalho T3 da disciplina Aplicações de IA Generativa (1004767), UFSCar, 2026/2. O programa foi desenvolvido com apoio de ferramentas de IA generativa, conforme documentado no relatório do processo.

## Funcionalidades

- Média simples e média ponderada (até 50 avaliações).
- Situação acadêmica: **aprovado** (média ≥ 6,0), **recuperação** (5,0 ≤ média < 6,0) ou **reprovado** (média < 5,0).
- Nota necessária em cada avaliação pendente para aprovação direta e para chegar à recuperação, com categorias (provas, trabalhos etc.) de pesos personalizados. O programa avisa quando a meta já está garantida ou é impossível.
- Regra da prova de recuperação: nota mínima fixa de 6,0.
- Simulação de notas futuras.
- Histórico dos cálculos da sessão (consulta e limpeza).
- Validação das entradas: notas de 0 a 10, pesos maiores que zero, aceita vírgula ou ponto como separador decimal; texto, entrada vazia e linhas muito longas são rejeitados sem encerrar o programa.

## Como compilar e executar

**Requisitos:** Git e um compilador C compatível com C11 (GCC ou Clang). Funciona em Linux, macOS e Windows (por exemplo, com MinGW ou WSL).

```bash
git clone https://github.com/Rick-Robert/calculadora_academica.git
cd calculadora_academica
gcc -std=c11 -Wall -Wextra -Wpedantic main.c media.c historico.c projecao.c -o nota_certa -lm
./nota_certa
```

No Windows, execute `nota_certa.exe` (ou `.\nota_certa.exe` no PowerShell) em vez de `./nota_certa`.

A compilação deve terminar sem erros e sem avisos. Não há dependências externas, apenas a biblioteca padrão de C. O programa não lê nem grava arquivos.

## Como usar

Ao iniciar, o programa exibe o menu. Digite o número da opção e pressione Enter:

```
========= NOTA CERTA =========

1 - Calcular media simples
2 - Calcular media ponderada
3 - Calcular nota necessaria para aprovacao
4 - Calcular nota necessaria na recuperacao
5 - Simular notas futuras
6 - Consultar historico de calculos
7 - Limpar historico
0 - Sair
```

### Exemplo 1: média simples

Digite `1`, informe `3` avaliações e as notas `7`, `5` e `6`. O programa mostra:

```
Calculo: Media simples
Media: 6.00
Situacao: APROVADO!
```

### Exemplo 2: nota necessária (opção 3)

Disciplina com três avaliações de pesos iguais, em que o aluno já tirou 7 e 5. Digite `3` e responda:

| Pergunta | Resposta |
|---|---|
| Quantidade de categorias | `1` |
| Peso da categoria na média final | `1` |
| Quantidade de avaliações | `3` |
| Avaliação 1: peso, já feita?, nota | `1`, `1`, `7` |
| Avaliação 2: peso, já feita?, nota | `1`, `1`, `5` |
| Avaliação 3: peso, já feita? | `1`, `0` (pendente) |

Resultado: é preciso tirar **6,00** na avaliação pendente para ser aprovado, pois (7 + 5 + 6) / 3 = 6, e **3,00** para chegar à recuperação.

### Outras opções

- **4:** informa a regra da prova de recuperação (nota mínima fixa de 6,00).
- **5:** igual à opção 3, mas o usuário informa notas hipotéticas para as avaliações pendentes e o programa mostra a média final projetada.
- **6 e 7:** consultam e limpam o histórico dos cálculos feitos na sessão.
- **0:** encerra o programa.

## Estrutura do projeto

```
calculadora_academica/
├── main.c          # Menu, leitura e validação das entradas, fluxo do programa
├── media.c / .h    # Médias, validação de notas e pesos, classificação e mensagens de erro
├── projecao.c / .h # Nota necessária, simulação e metas impossíveis
├── historico.c / .h# Registro, consulta e limpeza do histórico
├── calculadora.pdf # Planejamento inicial da equipe
└── README.md
```

O `main.c` cuida de toda a interação com o usuário; os demais módulos fazem apenas os cálculos e o armazenamento, e são chamados pelos arquivos de cabeçalho (`.h`).

## Histórico de cálculos

Os registros ficam em memória (matriz de caracteres): até 100 registros de até 199 caracteres cada. Eles são temporários e desaparecem quando o programa é encerrado. Com o histórico cheio, os cálculos continuam funcionando, mas novos registros não são salvos e o programa avisa.

## Testes

Os testes foram manuais, pelo terminal, e estão descritos no relatório do processo: médias e valores de fronteira (5,0 e 6,0), entradas inválidas, projeção de notas, histórico e encerramento. Para repetir um teste sem digitar, use redirecionamento:

```bash
printf '1\n3\n7\n5\n6\n0\n' | ./nota_certa
```

## Limitações

- Funciona apenas no terminal, sem interface gráfica.
- O histórico é mantido só durante a execução e tem capacidade de 100 registros.
- Os limites de 50 avaliações por categoria e 10 categorias são fixos no código.
- As médias de 6,0 (aprovação) e 5,0 (recuperação) são fixas e não podem ser alteradas pelo usuário.
- A média é exibida com duas casas decimais; por isso, uma média de 4,995 aparece como `5.00`, mas é classificada como reprovado.
- O cálculo não substitui os critérios oficiais da instituição, como frequência mínima.

## Equipe

Ellis Morenna Viana Silva, Rick Robert Tomaz Rezende, Anny Santie Aguiar Uno e Carolina Mesquita Lacerda.
