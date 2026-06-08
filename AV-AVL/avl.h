#ifndef AVL_H
#define AVL_H

/* ============================================================
   avl.h — Interface pública da Árvore AVL
   ============================================================ */

/* ----------------------------------------------------------
   Estrutura do nó
   ---------------------------------------------------------- */
typedef struct No {
    int        chave;
    struct No *esq;
    struct No *dir;
    int        altura;
} No;

/* ----------------------------------------------------------
   Funções auxiliares internas (expostas para debug)
   ---------------------------------------------------------- */
int  altura            (No *n);
int  fatorBalanceamento(No *n);

/* ----------------------------------------------------------
   Rotações
   ---------------------------------------------------------- */
No *rotacaoDireita  (No *y);
No *rotacaoEsquerda (No *x);

/* ----------------------------------------------------------
   Operações principais
   ---------------------------------------------------------- */

/* Cria e retorna um novo nó isolado com a chave informada */
No *criarNo   (int chave);

/* Insere a chave na árvore e retorna a nova raiz (rebalanceada) */
No *inserir   (No *raiz, int chave);

/* Remove a chave da árvore e retorna a nova raiz (rebalanceada) */
No *remover   (No *raiz, int chave);

/* Retorna o ponteiro para o nó com a chave, ou NULL se não existir */
No *buscar    (No *raiz, int chave);

/* Retorna a quantidade total de nós na árvore */
int contarNos (No *raiz);

/* ----------------------------------------------------------
   Impressão
   ---------------------------------------------------------- */
void imprimirEmOrdem  (No *raiz);
void imprimirPreOrdem (No *raiz);
void imprimirPosOrdem (No *raiz);

/* Impressão visual da estrutura da árvore (90° — raiz à esq.) */
void imprimirArvore   (No *raiz, int nivel);

/* ----------------------------------------------------------
   Memória
   ---------------------------------------------------------- */

/* Libera todos os nós da árvore */
void liberarArvore (No *raiz);

#endif /* AVL_H */
