# Árvore AVL — Documentação

## O que é uma Árvore AVL?

Uma **Árvore AVL** (Adelson-Velsky e Landis, 1962) é uma **árvore binária de busca autobalanceada**. Isso significa que, após cada inserção ou remoção, ela se reorganiza automaticamente para garantir que a diferença de altura entre as subárvores esquerda e direita de qualquer nó nunca seja maior que 1.

Sem balanceamento, uma árvore binária de busca pode degenerar em uma lista encadeada no pior caso. A AVL evita isso, mantendo a busca sempre em **O(log n)**.

---

## Estrutura dos Arquivos

```
avl.h      → Interface pública: declarações da struct e protótipos das funções
avl.c      → Implementação completa de todas as funções
main.c     → Programa principal com menu interativo
```

O `main.c` não conhece nenhum detalhe interno da árvore — ele só inclui `avl.h` e chama as funções disponíveis. Essa separação é chamada de **encapsulamento**.

---

## A Estrutura do Nó

```c
typedef struct No {
    int        chave;   // valor armazenado
    struct No *esq;     // ponteiro para o filho esquerdo
    struct No *dir;     // ponteiro para o filho direito
    int        altura;  // altura deste nó na árvore
} No;
```

Cada nó guarda sua própria **altura**, o que permite calcular o fator de balanceamento em O(1) sem percorrer a árvore.

---

## Conceitos Fundamentais

### Altura de um nó

A altura é o número de arestas do caminho mais longo até uma folha. Folhas têm altura 1 e `NULL` tem altura 0.

```
      30          ← altura 3
     /  \
   20    40       ← altura 2
   / \
  10  25          ← altura 1
```

### Fator de Balanceamento (fb)

```
fb = altura(subárvore esquerda) - altura(subárvore direita)
```

A AVL exige que todo nó tenha `fb` entre **-1, 0 ou +1**. Qualquer valor fora desse intervalo indica que a árvore está desbalanceada e precisa de rotação.

| fb | Significado             |
|----|-------------------------|
| +2 ou mais | Subárvore esquerda muito pesada |
| -2 ou menos | Subárvore direita muito pesada |
| -1, 0, +1 | Nó balanceado ✔              |

---

## As Rotações

Rotações são o mecanismo que a AVL usa para restaurar o balanceamento. Existem **2 rotações simples** que combinadas formam **4 casos**.

### Rotação Simples à Direita — caso Esquerda-Esquerda (EE)

Usada quando o nó está pesado à esquerda e o filho esquerdo também está pesado à esquerda (`fb > 1` e `fb(esq) >= 0`).

```
Antes:          Depois:

    y               x
   / \             / \
  x   T3   →    T1    y
 / \                 / \
T1  T2             T2   T3
```

**O que muda:** `x` sobe para a posição de `y`; `y` desce e adota `T2` como filho esquerdo.

### Rotação Simples à Esquerda — caso Direita-Direita (DD)

Usada quando o nó está pesado à direita e o filho direito também está pesado à direita (`fb < -1` e `fb(dir) <= 0`). É o espelho da rotação anterior.

```
Antes:          Depois:

  x                 y
 / \               / \
T1   y     →      x   T3
    / \           / \
   T2  T3        T1  T2
```

### Rotação Dupla Esquerda-Direita (ED)

Usada quando o nó está pesado à esquerda, mas o filho esquerdo está pesado à **direita** (`fb > 1` e `fb(esq) < 0`). Uma rotação simples não resolve — são necessários dois passos.

```
Passo 1: rotação à esquerda no filho esquerdo
Passo 2: rotação à direita na raiz do sub-nó
```

### Rotação Dupla Direita-Esquerda (DE)

Usada quando o nó está pesado à direita, mas o filho direito está pesado à **esquerda** (`fb < -1` e `fb(dir) > 0`). Também dois passos.

```
Passo 1: rotação à direita no filho direito
Passo 2: rotação à esquerda na raiz do sub-nó
```

### Resumo dos 4 casos

| Caso | Condição                          | Solução                    |
|------|-----------------------------------|----------------------------|
| EE   | `fb > 1` e `fb(esq) >= 0`        | Rotação simples à direita  |
| ED   | `fb > 1` e `fb(esq) < 0`         | Rot. esq. no filho + rot. dir. na raiz |
| DD   | `fb < -1` e `fb(dir) <= 0`       | Rotação simples à esquerda |
| DE   | `fb < -1` e `fb(dir) > 0`        | Rot. dir. no filho + rot. esq. na raiz |

---

## As 6 Operações

### 1. Criar — `criarNo(chave)`

Aloca um novo nó na memória com `malloc`, define a chave, aponta os filhos para `NULL` e inicializa a altura como 1. No `main.c`, a opção **Criar** reinicia a árvore inteira: libera toda a memória da árvore anterior e retorna uma raiz `NULL`.

```c
No *criarNo(int chave) {
    No *novo = (No *)malloc(sizeof(No));
    novo->chave  = chave;
    novo->esq    = NULL;
    novo->dir    = NULL;
    novo->altura = 1;
    return novo;
}
```

---

### 2. Inserir — `inserir(raiz, chave)`

A inserção ocorre em duas fases:

**Fase 1 — Descida BST:** percorre a árvore comparando chaves. Se a chave nova é menor, vai para a esquerda; se maior, vai para a direita. Insere o nó quando chega em `NULL`.

**Fase 2 — Subida com rebalanceamento:** à medida que a recursão retorna, cada nó ancestral atualiza sua altura e verifica o fator de balanceamento. Se o fb sair de [-1, +1], aplica a rotação adequada.

```
Inserindo 5 em:          Resultado (após rotação EE em 10):

    10                       5
   /                        / \
  7                        ?   10
 /                             /
5  ← desbalanceia em 10       7
```

**Complexidade:** O(log n)

---

### 3. Remover — `remover(raiz, chave)`

A remoção trata 3 casos distintos:

**Caso 1 — Nó folha (sem filhos):** simplesmente libera o nó com `free()` e retorna `NULL`.

**Caso 2 — Um filho:** o nó é substituído diretamente pelo seu único filho.

**Caso 3 — Dois filhos:** o nó não pode ser simplesmente removido. A solução é encontrar o **sucessor in-order** — o menor valor da subárvore direita — copiar sua chave para o nó atual e remover o sucessor (que sempre tem 0 ou 1 filho).

Após qualquer dos três casos, a recursão sobe rebalanceando com `rebalancear()`.

```c
No *suc     = menorNo(raiz->dir);  // menor da direita
raiz->chave = suc->chave;          // copia a chave
raiz->dir   = remover(raiz->dir, suc->chave); // remove o sucessor
```

**Complexidade:** O(log n)

---

### 4. Consultar — `buscar(raiz, chave)`

Busca binária recursiva clássica. Compara a chave com o nó atual e decide se desce à esquerda, à direita ou retorna o ponteiro encontrado. Retorna `NULL` se a chave não existe.

```c
No *buscar(No *raiz, int chave) {
    if (raiz == NULL)         return NULL;        // não encontrou
    if (chave == raiz->chave) return raiz;         // encontrou
    if (chave < raiz->chave)  return buscar(raiz->esq, chave);
    return                           buscar(raiz->dir, chave);
}
```

O `main.c` exibe a altura do nó, o fator de balanceamento e se possui filhos.

**Complexidade:** O(log n)

---

### 5. Contar — `contarNos(raiz)`

Percurso recursivo simples que soma 1 por nó visitado. Retorna 0 para `NULL`.

```c
int contarNos(No *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}
```

**Complexidade:** O(n) — precisa visitar todos os nós.

---

### 6. Imprimir — percursos e visualização estrutural

Três percursos clássicos são oferecidos:

| Percurso     | Ordem de visita         | Resultado para BST |
|--------------|-------------------------|--------------------|
| **Em-ordem** | esq → raiz → dir        | Saída crescente ✔  |
| **Pré-ordem**| raiz → esq → dir        | Útil para copiar a árvore |
| **Pós-ordem**| esq → dir → raiz        | Útil para liberar memória |

Além dos percursos, a função `imprimirArvore` exibe a estrutura visual rotacionada 90° no terminal:

```
        [ 40 | h=1 | fb=+0]
[ 30 | h=3 | fb=+1]               ← raiz (mais à esquerda)
        [ 25 | h=1 | fb=+0]
    [ 20 | h=2 | fb=+0]
        [ 10 | h=1 | fb=+0]
```

Leitura: da esquerda para a direita = da raiz para as folhas. Cada nó mostra `chave`, `altura` e `fator de balanceamento`.

---

## Liberação de Memória — `liberarArvore(raiz)`

Usa o percurso **pós-ordem** para liberar os filhos antes do pai. Isso garante que nenhum ponteiro seja perdido antes do `free()`.

```c
void liberarArvore(No *raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esq);  // libera esquerda
    liberarArvore(raiz->dir);  // libera direita
    free(raiz);                // libera o nó atual
}
```

---

## Como Compilar e Executar

```bash
gcc -Wall -Wextra -o avl_tree avl.c main.c
./avl_tree
```

---

## Complexidade das Operações

| Operação  | Melhor caso | Caso médio | Pior caso |
|-----------|-------------|------------|-----------|
| Inserir   | O(log n)    | O(log n)   | O(log n)  |
| Remover   | O(log n)    | O(log n)   | O(log n)  |
| Consultar | O(1)        | O(log n)   | O(log n)  |
| Contar    | O(n)        | O(n)       | O(n)      |
| Imprimir  | O(n)        | O(n)       | O(n)      |

A grande vantagem da AVL sobre uma BST comum é que o **pior caso é sempre O(log n)**, graças ao rebalanceamento automático por rotações.