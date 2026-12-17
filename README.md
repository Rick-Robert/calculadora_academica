# calculadora_academica

Calculadora acadêmica para trabalho de Aplicações de IA Generativa


## Objetivo

Auxiliar estudantes no cálculo de médias acadêmicas e no planejamento dos estudos, permitindo descobrir quais notas precisam obter nas próximas avaliações para atingir a média desejada.

## Funcionalidades previstas

- Calcular a média aritmética simples.
- Calcular a média ponderada.
- Identificar a situação de aprovação ou reprovação.
- Calcular a nota ou média necessária nas próximas avaliações.
- Calcular a nota necessária na recuperação, conforme a regra de cálculo informada.
- Simular notas futuras e verificar se a média desejada pode ser atingida.
- Consultar e limpar o histórico de cálculos durante a execução.
- Validar notas, pesos e opções informados pelo usuário.

## Tecnologias

- Linguagem C: implementação das funcionalidades.
- GCC ou Clang: compilação do programa.
- Terminal: interação com o usuário, sem interface gráfica.
- Git e GitHub: controle de versões e colaboração entre os integrantes.
- Visual Studio Code: edição do código-fonte.
- IA generativa: apoio ao planejamento, à implementação, à revisão e aos testes do software.

## Estrutura prevista do projeto

```
calculadora_academica/
├── main.c          # Menu principal e fluxo do programa
├── media.c         # Cálculos de médias
├── media.h         # Declarações das funções de médias
├── projecao.c      # Projeção de notas e recuperação
├── projecao.h      # Declarações das funções de projeção
├── historico.c     # Registro, consulta e limpeza do histórico
├── historico.h     # Declarações das funções de histórico
├── PROJETO.md      # Planejamento, requisitos e arquitetura
└── README.md       # Descrição e instruções de execução
```


## Como utilizar

O menu previsto para o programa é:

```
========= NOTA CERTA =========

1 - Calcular média simples
2 - Calcular média ponderada
3 - Calcular nota necessária para aprovação
4 - Calcular nota necessária na recuperação
5 - Simular notas futuras
6 - Consultar histórico de cálculos
7 - Limpar histórico
0 - Sair

Digite uma opção:
```

O usuário deverá escolher uma opção e informar as notas, os pesos e a média desejada quando solicitados. As notas estarão na escala de 0 a 10 e os pesos deverão ser positivos.

### Exemplo de utilização

Considere uma disciplina com três avaliações de pesos iguais, média necessária de 6,0 e notas 7,0 e 5,0 nas duas primeiras avaliações.

Ao selecionar a opção 3 e informar esses valores, o resultado esperado é uma nota necessária de 6,0 na terceira avaliação, pois:

```
(7 + 5 + 6) / 3 = 6
```

Esse exemplo representa um resultado esperado, não um teste de execução já realizado.

## Histórico de cálculos

O módulo de histórico permite armazenar e consultar os resultados dos cálculos realizados durante a execução do programa.

O armazenamento é realizado por meio de uma matriz de caracteres, com capacidade máxima de 100 registros. Cada registro pode conter até 199 caracteres.

O usuário poderá consultar os cálculos anteriores ou limpar o histórico por meio das opções 6 e 7 do menu, respectivamente.

Os registros são temporários e não permanecem armazenados após o encerramento do programa.


### Testes gerais

Após a integração dos módulos, serão verificados:

- Cálculos de médias simples e ponderadas.
- Classificação de aprovação e reprovação.
- Projeções de notas necessárias para aprovação.
- Cálculos de notas necessárias na recuperação.
- Simulação de notas futuras.
- Validação de notas, pesos e opções do menu.
- Situações de aprovação matematicamente impossível.
- Integração das funcionalidades com o histórico de cálculos.

Os resultados observados e as eventuais correções serão registrados durante o desenvolvimento.


## Limitações previstas

- O programa funciona pelo terminal, sem interface gráfica.
- O histórico é mantido apenas durante a execução, sem armazenamento permanente.
- O histórico possui capacidade máxima de 100 registros.
- Cada descrição de cálculo pode conter até 199 caracteres.
- O cálculo considera as regras de notas informadas pelo usuário e não substitui os critérios oficiais de aprovação da instituição, como frequência mínima.






