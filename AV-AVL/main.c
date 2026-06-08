#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

/* ============================================================
   main.c — Programa principal da Arvore AVL
   Operacoes: criar, inserir, remover, consultar, contar, imprimir
   ============================================================ */

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void exibirMenu(void) {
    printf("\n====================================\n");
    printf("         ARVORE AVL\n");
    printf("====================================\n");
    printf(" [1] Criar nova arvore\n");
    printf(" [2] Inserir no\n");
    printf(" [3] Remover no\n");
    printf(" [4] Consultar no\n");
    printf(" [5] Contar nos\n");
    printf(" [6] Imprimir arvore\n");
    printf(" [0] Sair\n");
    printf("====================================\n");
    printf(" Opcao: ");
}

/* ----------------------------------------------------------
   1. CRIAR — reinicia a arvore (libera a anterior se existir)
   ---------------------------------------------------------- */
static No *opCriar(No *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz);
        printf(" Arvore anterior removida da memoria.\n");
    }
    printf(" Nova arvore criada (vazia).\n");
    return NULL;
}

/* ----------------------------------------------------------
   2. INSERIR
   ---------------------------------------------------------- */
static No *opInserir(No *raiz) {
    int chave;
    printf(" Chave a inserir: ");
    if (scanf("%d", &chave) != 1) { limparBuffer(); return raiz; }
    limparBuffer();

    raiz = inserir(raiz, chave);
    printf(" No %d inserido. Total de nos: %d\n", chave, contarNos(raiz));
    return raiz;
}

/* ----------------------------------------------------------
   3. REMOVER
   ---------------------------------------------------------- */
static No *opRemover(No *raiz) { 
    if (raiz == NULL) {
        printf(" Arvore vazia. Nada a remover.\n");
        return NULL;
    }
    int chave;
    printf(" Chave a remover: ");
    if (scanf("%d", &chave) != 1) { limparBuffer(); return raiz; }
    limparBuffer();

    raiz = remover(raiz, chave);
    printf(" Total de nos apos remocao: %d\n", contarNos(raiz));
    return raiz;
}

/* ----------------------------------------------------------
   4. CONSULTAR
   ---------------------------------------------------------- */
static void opConsultar(No *raiz) {
    if (raiz == NULL) {
        printf(" Arvore vazia.\n");
        return;
    }
    int chave;
    printf(" Chave a consultar: ");
    if (scanf("%d", &chave) != 1) { limparBuffer(); return; }
    limparBuffer();

    No *res = buscar(raiz, chave);
    if (res) {
        printf(" Chave %d ENCONTRADA\n", res->chave);
        printf("   Altura do no      : %d\n",  res->altura);
        printf("   Fator balanceamento: %+d\n", fatorBalanceamento(res));
        printf("   Filho esquerdo     : %s\n",  res->esq ? "sim" : "nulo");
        printf("   Filho direito      : %s\n",  res->dir ? "sim" : "nulo");
    } else {
        printf(" Chave %d NAO encontrada.\n", chave);
    }
}

/* ----------------------------------------------------------
   5. CONTAR
   ---------------------------------------------------------- */
static void opContar(No *raiz) {
    printf(" Total de nos na arvore : %d\n", contarNos(raiz));
    if (raiz)
        printf(" Altura atual da raiz   : %d\n", raiz->altura);
}

/* ----------------------------------------------------------
   6. IMPRIMIR — exibe estrutura visual + os 3 percursos
   ---------------------------------------------------------- */
static void opImprimir(No *raiz) {
    if (raiz == NULL) {
        printf(" Arvore vazia.\n");
        return;
    }

    /* Estrutura visual (arvore rotacionada 90 graus) */
    printf("\n Estrutura [chave | h=altura | fb=fat.balanceamento]\n");
    printf(" (esquerda = raiz, direita = folhas)\n");
    printf(" -------------------------------------------\n");
    imprimirArvore(raiz, 0);
    printf(" -------------------------------------------\n");
    printf(" Raiz: %d | Altura: %d | Nos: %d\n\n",
           raiz->chave, raiz->altura, contarNos(raiz));

    /* Percursos */
    printf(" Em-ordem  (crescente) : ");
    imprimirEmOrdem(raiz);
    printf("\n");

    printf(" Pre-ordem             : ");
    imprimirPreOrdem(raiz);
    printf("\n");

    printf(" Pos-ordem             : ");
    imprimirPosOrdem(raiz);
    printf("\n");
}

/* ----------------------------------------------------------
   main
   ---------------------------------------------------------- */
int main(void) {
    No  *raiz  = NULL;
    int  opcao = -1;

    printf("\n Arvore iniciada vazia. Use [1] Criar para comecar.\n");

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            opcao = -1;
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:  raiz = opCriar(raiz);    break;
            case 2:  raiz = opInserir(raiz);  break;
            case 3:  raiz = opRemover(raiz);  break;
            case 4:  opConsultar(raiz);        break;
            case 5:  opContar(raiz);           break;
            case 6:  opImprimir(raiz);         break;
            case 0:
                printf("\n Encerrando. Liberando memoria...\n");
                liberarArvore(raiz);
                raiz = NULL;
                printf(" Ate logo!\n\n");
                break;
            default:
                printf(" Opcao invalida. Tente novamente.\n");
        }

    } while (opcao != 0);

    return EXIT_SUCCESS;
}
