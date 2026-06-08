#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

/* ============================================================
   avl.c — Implementação da Árvore AVL
   ============================================================ */

/* ----------------------------------------------------------
   Funções auxiliares
   ---------------------------------------------------------- */

int altura(No *n) {
    return (n == NULL) ? 0 : n->altura;
}

static int maximo(int a, int b) {
    return (a > b) ? a : b;
}

int fatorBalanceamento(No *n) {
    if (n == NULL) return 0;
    return altura(n->esq) - altura(n->dir);
}

static void atualizarAltura(No *n) {
    if (n != NULL)
        n->altura = 1 + maximo(altura(n->esq), altura(n->dir));
}

/* ----------------------------------------------------------
   Rotações
   ---------------------------------------------------------- */

/*
 * Rotação Simples à Direita (caso Esquerda-Esquerda)
 *
 *       y                  x
 *      / \                / \
 *     x   T3   ---->    T1   y
 *    / \                    / \
 *   T1  T2                T2  T3
 */
No *rotacaoDireita(No *y) {
    No *x  = y->esq;
    No *T2 = x->dir;

    /* realiza a rotação */
    x->dir = y;
    y->esq = T2;

    /* atualiza alturas (y primeiro, pois agora é filho de x) */
    atualizarAltura(y);
    atualizarAltura(x);

    return x; /* x é a nova raiz do sub-nó */
}

/*
 * Rotação Simples à Esquerda (caso Direita-Direita)
 *
 *     x                    y
 *    / \                  / \
 *   T1   y   ---->       x   T3
 *       / \             / \
 *      T2  T3          T1  T2
 */
No *rotacaoEsquerda(No *x) {
    No *y  = x->dir;
    No *T2 = y->esq;

    /* realiza a rotação */
    y->esq = x;
    x->dir = T2;

    /* atualiza alturas (x primeiro, pois agora é filho de y) */
    atualizarAltura(x);
    atualizarAltura(y);

    return y; /* y é a nova raiz do sub-nó */
}

/* ----------------------------------------------------------
   Rebalanceamento (chamado após toda inserção/remoção)
   ---------------------------------------------------------- */

static No *rebalancear(No *n) {
    if (n == NULL) return NULL;

    atualizarAltura(n);
    int fb = fatorBalanceamento(n);

    /* ── Caso Esquerda-Esquerda ─────────────────────────── */
    if (fb > 1 && fatorBalanceamento(n->esq) >= 0)
        return rotacaoDireita(n);

    /* ── Caso Esquerda-Direita ──────────────────────────── */
    if (fb > 1 && fatorBalanceamento(n->esq) < 0) {
        n->esq = rotacaoEsquerda(n->esq);   /* rotação parcial */
        return rotacaoDireita(n);
    }

    /* ── Caso Direita-Direita ───────────────────────────── */
    if (fb < -1 && fatorBalanceamento(n->dir) <= 0)
        return rotacaoEsquerda(n);

    /* ── Caso Direita-Esquerda ──────────────────────────── */
    if (fb < -1 && fatorBalanceamento(n->dir) > 0) {
        n->dir = rotacaoDireita(n->dir);    /* rotação parcial */
        return rotacaoEsquerda(n);
    }

    return n; /* já balanceado */
}

/* ----------------------------------------------------------
   criarNo
   ---------------------------------------------------------- */

No *criarNo(int chave) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "Erro: falha na alocação de memória.\n");
        exit(EXIT_FAILURE);
    }
    novo->chave  = chave;
    novo->esq    = NULL;
    novo->dir    = NULL;
    novo->altura = 1;
    return novo;
}

/* ----------------------------------------------------------
   inserir
   ---------------------------------------------------------- */

No *inserir(No *raiz, int chave) {
    /* 1. Descida BST */
    if (raiz == NULL)
        return criarNo(chave);

    if (chave < raiz->chave)
        raiz->esq = inserir(raiz->esq, chave);
    else if (chave > raiz->chave)
        raiz->dir = inserir(raiz->dir, chave);
    else {
        printf("  [AVL] Aviso: chave %d já existe. Operação ignorada.\n", chave);
        return raiz;
    }

    /* 2. Sobe rebalanceando */
    return rebalancear(raiz);
}

/* ----------------------------------------------------------
   menorNo — nó com menor chave (auxiliar da remoção)
   ---------------------------------------------------------- */

static No *menorNo(No *n) {
    No *atual = n;
    while (atual->esq != NULL)
        atual = atual->esq;
    return atual;
}

/* ----------------------------------------------------------
   remover
   ---------------------------------------------------------- */

No *remover(No *raiz, int chave) {
    if (raiz == NULL) {
        printf("  [AVL] Aviso: chave %d não encontrada.\n", chave);
        return NULL;
    }

    if (chave < raiz->chave) {
        raiz->esq = remover(raiz->esq, chave);

    } else if (chave > raiz->chave) {
        raiz->dir = remover(raiz->dir, chave);

    } else {
        /* ── Nó encontrado ─────────────────────────────── */

        if (raiz->esq == NULL || raiz->dir == NULL) {
            /* Caso 1 ou 2: sem filho ou um filho */
            No *temp = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return rebalancear(temp);

        } else {
            /* Caso 3: dois filhos
               Substitui pelo sucessor in-order (menor da sub-dir) */
            No *suc    = menorNo(raiz->dir);
            raiz->chave = suc->chave;
            raiz->dir   = remover(raiz->dir, suc->chave);
        }
    }

    return rebalancear(raiz);
}

/* ----------------------------------------------------------
   buscar
   ---------------------------------------------------------- */

No *buscar(No *raiz, int chave) {
    if (raiz == NULL)          return NULL;
    if (chave == raiz->chave)  return raiz;
    if (chave < raiz->chave)   return buscar(raiz->esq, chave);
    return                            buscar(raiz->dir, chave);
}

/* ----------------------------------------------------------
   contarNos
   ---------------------------------------------------------- */

int contarNos(No *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

/* ----------------------------------------------------------
   Impressão — três percursos clássicos
   ---------------------------------------------------------- */

void imprimirEmOrdem(No *raiz) {
    if (raiz == NULL) return;
    imprimirEmOrdem(raiz->esq);
    printf("%d ", raiz->chave);
    imprimirEmOrdem(raiz->dir);
}

void imprimirPreOrdem(No *raiz) {
    if (raiz == NULL) return;
    printf("%d ", raiz->chave);
    imprimirPreOrdem(raiz->esq);
    imprimirPreOrdem(raiz->dir);
}

void imprimirPosOrdem(No *raiz) {
    if (raiz == NULL) return;
    imprimirPosOrdem(raiz->esq);
    imprimirPosOrdem(raiz->dir);
    printf("%d ", raiz->chave);
}

/* ----------------------------------------------------------
   imprimirArvore — visualização estrutural (90° horário)
   Leitura: esquerda = raiz, direita = folhas
   Formato por nó: [chave | h=altura | fb=fatorBalanc.]
   ---------------------------------------------------------- */

void imprimirArvore(No *raiz, int nivel) {
    if (raiz == NULL) return;

    imprimirArvore(raiz->dir, nivel + 1);

    for (int i = 0; i < nivel; i++)
        printf("        ");           /* 8 espaços por nível */

    printf("[%3d | h=%d | fb=%+d]\n",
           raiz->chave,
           raiz->altura,
           fatorBalanceamento(raiz));

    imprimirArvore(raiz->esq, nivel + 1);
}

/* ----------------------------------------------------------
   liberarArvore
   ---------------------------------------------------------- */

void liberarArvore(No *raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esq);
    liberarArvore(raiz->dir);
    free(raiz);
}
