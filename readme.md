# Trabalho Prático — Estruturas de Dados com Árvores em C

**Disciplina:** Estrutura de Dados II 
**Curso:** Análise e Desenvolvimento de Sistemas (ADS)  
**Professor:** Manoel Messias 
**Linguagem:** C  

---

## Visão Geral

Este trabalho implementa três tipos diferentes de **árvores** como estruturas de dados em linguagem C. Cada árvore é um projeto independente, com seus próprios arquivos `.h` (interface), `.c` (implementação) e `main.c` (programa principal com menu interativo).

As três árvores implementadas são:

| Projeto       | Arquivos principais         | Descrição                          |
|---------------|-----------------------------|------------------------------------|
| **ABP**       | `ABP.h`, `ABP.c`, `ABPmain.c`       | Árvore Binária de Pesquisa         |
| **AVL**       | `avl.h`, `avl.c`, `main.c`          | Árvore AVL (auto-balanceada)       |
| **N-ÁRIA**    | `N-ARIA.h`, `N-ARIA.c`, `N-ARIAmain.c` | Árvore N-ária (múltiplos filhos)   |

---

## O que são Árvores?

Uma **árvore** é uma estrutura de dados hierárquica formada por **nós** conectados por arestas. Todo nó (exceto a raiz) possui exatamente um nó pai e pode ter zero ou mais filhos.

```
         [ 30 ]          ← raiz
        /       \
     [ 20 ]   [ 40 ]     ← filhos
     /    \
  [ 10 ] [ 25 ]          ← folhas
```

Conceitos básicos:

- **Raiz:** o nó do topo, sem pai
- **Folha:** nó sem filhos
- **Altura:** número de níveis da árvore
- **Subárvore:** qualquer nó e todos os seus descendentes

---

## Projeto 1 — Árvore Binária de Pesquisa (ABP)

### O que é

A **ABP** (também chamada de BST — *Binary Search Tree*) é uma árvore onde cada nó tem no máximo **dois filhos**, respeitando a seguinte propriedade:

> Todos os valores à **esquerda** de um nó são **menores** que ele.  
> Todos os valores à **direita** são **maiores**.

Essa propriedade permite buscas eficientes, pois a cada comparação descarta-se metade da árvore.

```
Inserindo: 30, 20, 40, 10, 25

        30
       /  \
      20   40
     /  \
    10   25
```

### Operações implementadas (`ABPmain.c`)

| Opção | Operação      | Descrição                                             |
|-------|---------------|-------------------------------------------------------|
| 1     | Inicializar   | Cria uma árvore vazia (`inicializa()`)                |
| 2     | Inserir       | Cria um novo nó e insere respeitando a ordem BST      |
| 3     | Buscar        | Pesquisa um valor; informa se encontrou e a quantidade|
| 4     | Contar        | Retorna o número total de nós da árvore               |
| 5     | Imprimir      | Exibe a árvore na tela                                |
| 6     | Remover       | Remove um nó da árvore                                |

### Como funciona a busca

A função `contem(valor, raiz)` percorre a árvore comparando o valor buscado com cada nó:
- Se igual → encontrou, retorna o ponteiro do nó
- Se menor → desce para a esquerda
- Se maior → desce para a direita
- Se chegar em `NULL` → não existe na árvore

### Limitação da ABP

Se os valores forem inseridos em ordem crescente ou decrescente, a árvore **degenera** em uma lista encadeada, perdendo a eficiência:

```
Inserindo 10, 20, 30, 40 em ordem:

10
  \
   20
     \
      30
        \
         40   ← virou uma lista! Busca = O(n)
```

Foi justamente para resolver essa limitação que a Árvore AVL foi criada.

---

## Projeto 2 — Árvore AVL (Auto-balanceada)

### O que é

A **Árvore AVL** (Adelson-Velsky e Landis, 1962) é uma **ABP com balanceamento automático**. Após cada inserção ou remoção, ela verifica se a árvore ficou desbalanceada e, se necessário, aplica **rotações** para corrigi-la.

A regra de balanceamento é: para qualquer nó, a diferença de altura entre a subárvore esquerda e a direita deve ser no máximo 1.

```
Fator de Balanceamento (fb) = altura(esq) - altura(dir)
Válido: fb ∈ { -1, 0, +1 }
```

### As Rotações

Quando o `fb` sai do intervalo permitido, uma das 4 rotações é aplicada automaticamente:

| Caso | Situação                          | Correção                            |
|------|-----------------------------------|-------------------------------------|
| EE   | Peso na esquerda da esquerda      | Rotação simples à direita           |
| ED   | Peso na direita do filho esquerdo | Rotação dupla (esq → dir)           |
| DD   | Peso na direita da direita        | Rotação simples à esquerda          |
| DE   | Peso na esquerda do filho direito | Rotação dupla (dir → esq)           |

### Exemplo de rotação (caso EE)

```
Antes (desbalanceado):    Depois (rotação à direita):

      30  fb=+2               20
     /                       /  \
    20   fb=+1              10   30
   /
  10
```

### Operações implementadas (`main.c`)

| Opção | Operação  | Descrição                                                    |
|-------|-----------|--------------------------------------------------------------|
| 1     | Criar     | Reinicia a árvore, liberando a memória anterior              |
| 2     | Inserir   | Insere e rebalanceia automaticamente com rotações            |
| 3     | Remover   | Remove (3 casos) e rebalanceia                               |
| 4     | Consultar | Busca e exibe altura do nó, fator de balanceamento e filhos  |
| 5     | Contar    | Exibe total de nós e altura da raiz                          |
| 6     | Imprimir  | Estrutura visual + percursos em-ordem, pré e pós-ordem       |

### Vantagem sobre a ABP

A AVL **garante** que a busca, inserção e remoção sejam sempre **O(log n)** — mesmo no pior caso — porque a altura da árvore nunca cresce de forma descontrolada.

---

## Projeto 3 — Árvore N-ária

### O que é

A **Árvore N-ária** é uma generalização da árvore binária: cada nó pode ter **qualquer número de filhos** (não apenas dois). Isso a torna útil para representar hierarquias como sistemas de arquivos, menus, organogramas e estruturas XML/HTML.

```
           [ 10 ]               ← raiz
          /   |   \
       [20] [30]  [40]          ← filhos da raiz
       / \         |
     [5] [8]      [50]          ← netos
```

### Diferença para as outras árvores

| Característica    | ABP       | AVL       | N-ária    |
|-------------------|-----------|-----------|-----------|
| Filhos por nó     | Máx. 2    | Máx. 2    | Ilimitado |
| Balanceamento     | Não       | Automático| Não       |
| Ordem dos filhos  | Sim (BST) | Sim (BST) | Livre     |
| Para inserir      | Só a chave| Só a chave| Chave + pai |

### Operações implementadas (`N-ARIAmain.c`)

| Opção | Operação        | Descrição                                          |
|-------|-----------------|----------------------------------------------------|
| 1     | Inicializar     | Cria a raiz da árvore com um valor informado       |
| 2     | Inserir         | Insere um nó filho a partir de um nó pai informado |
| 3     | Buscar          | Pesquisa um valor em toda a árvore                 |
| 4     | Contar          | Conta o número total de nós                        |
| 5     | Imprimir        | Exibe a hierarquia da árvore na tela               |
| 6     | Altura          | Calcula e exibe a altura total da árvore           |
| 7     | Remover         | Remove um nó (a raiz não pode ser removida)        |

### Detalhe importante da inserção

Na N-ária, ao inserir um novo nó é preciso informar **qual é o nó pai**. A função `inserirFilho(raiz, valor, pai)` percorre toda a árvore até encontrar o nó pai e então adiciona o novo nó como filho dele.

---

## Organização dos Arquivos

```
ABP/
├── ABP.h          → Definições de tipo (PONT, struct) e protótipos
├── ABP.c          → Implementação: inicializa, adiciona, contem,
│                    numeroNos, exibirArvore, removeNo
└── ABPmain.c      → Menu interativo

AVL/
├── avl.h          → Definições de tipo (No) e protótipos
├── avl.c          → Implementação: criarNo, inserir, remover, buscar,
│                    contarNos, rotações, imprimir, liberarArvore
└── main.c         → Menu interativo

N-ARIA/
├── N-ARIA.h       → Definições de tipo (PONT, struct) e protótipos
├── N-ARIA.c       → Implementação: criarRaiz, inserirFilho, buscarChave,
│                    numeroDeNos2, exibirArvore, altura, removerNo
└── N-ARIAmain.c   → Menu interativo
```

---

## Como Compilar cada Projeto

### ABP
```bash
gcc -Wall -o abp ABP.c ABPmain.c
./abp
```

### AVL
```bash
gcc -Wall -o avl avl.c main.c
./avl
```

### N-ária
```bash
gcc -Wall -o naria N-ARIA.c N-ARIAmain.c
./naria
```

---

## Comparativo Geral

| Característica       | ABP          | AVL              | N-ária          |
|----------------------|--------------|------------------|-----------------|
| Tipo                 | Binária      | Binária balanceada | Múltiplos filhos|
| Busca (melhor caso)  | O(log n)     | O(log n)         | O(n)            |
| Busca (pior caso)    | O(n)         | O(log n) ✔       | O(n)            |
| Inserção             | O(log n)     | O(log n)         | O(n)            |
| Balanceamento        | Não          | Automático       | Não             |
| Inserção requer pai? | Não          | Não              | Sim             |
| Uso típico           | Índices, mapas | Bancos de dados, sistemas de arquivos | Hierarquias, menus, árvores de diretórios |

---

## Conceitos de Estrutura de Dados Aplicados

- **Alocação dinâmica de memória** com `malloc` e `free`
- **Ponteiros e recursão** como base de todas as operações
- **Encapsulamento** via separação em `.h` / `.c` / `main.c`
- **Percursos em árvores**: em-ordem, pré-ordem e pós-ordem
- **Complexidade de algoritmos**: análise de O(n) vs O(log n)
- **Rotações AVL**: manutenção do invariante de balanceamento