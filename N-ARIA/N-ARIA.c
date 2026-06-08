
#include <stdio.h>
#include <stdlib.h>
#include "N-ARIA.h"

// retorna o endereco do NO que contem chave=ch ou NULL caso a chave nao seja encontrada. 
PONT buscarChave(PONT raiz, TIPOCHAVE ch) {
    if (raiz == NULL) return NULL;
    if (raiz->chave == ch) return raiz; 
    PONT aux = buscarChave(raiz->ultimoFilho, ch); 
    if (aux) return aux;
    return buscarChave(raiz->proximoIrmao, ch);
}

// retorna o tamanho (numero de nos da arvore)
int numeroDeNos(PONT raiz) {
    if (!raiz) return 0;
    int res = 1;
    PONT filhos = raiz->ultimoFilho;
    while (filhos != NULL) {
        res += numeroDeNos(filhos);
        filhos = filhos->proximoIrmao;
    }
    return res;
}

// retorna o tamanho (numero de nos da arvore)
int numeroDeNos2(PONT raiz) {
    if (!raiz) return 0;
    return 1 + numeroDeNos2(raiz->ultimoFilho) + numeroDeNos2(raiz->proximoIrmao); 
}

// retorna a altura da arvore
int altura(PONT raiz) {
    if (!raiz) return -1;
    int max = -1;
    int temp;
    PONT filhos = raiz->ultimoFilho;
    while (filhos != NULL) {
        temp = altura(filhos);
        if (temp > max) max = temp;
        filhos = filhos->proximoIrmao;
    }
    return max + 1;
}

PONT criarNovoNo(TIPOCHAVE ch) {
    PONT novoNo = (PONT) malloc(sizeof (NO));
    novoNo->ultimoFilho = NULL; 
    novoNo->proximoIrmao = NULL;
    novoNo->chave = ch;
    return novoNo;
}

bool inserirFilho(PONT raiz, TIPOCHAVE novaChave, TIPOCHAVE chavePai) {
    PONT pai = buscarChave(raiz, chavePai);
    if (!pai) return false;
    
    PONT novo = criarNovoNo(novaChave);
    
    // Se o pai ainda não tem nenhum filho, o novo nó será o primeiro (ultimoFilho)
    if (pai->ultimoFilho == NULL) {
        pai->ultimoFilho = novo;
    } else {
        // Se já existem filhos, navegamos até o último irmão da lista
        PONT atual = pai->ultimoFilho;
        while (atual->proximoIrmao != NULL) {
            atual = atual->proximoIrmao;
        }
        // Conecta o novo nó ao final da lista de irmãos
        atual->proximoIrmao = novo;
    }
    
    return true;
}


void exibirArvore(PONT raiz) {
    if (raiz == NULL) return;
    printf("%d", raiz->chave);
    printf("(");                        // sempre abre parêntese
    PONT filhos = raiz->ultimoFilho;
    while (filhos != NULL) {
        exibirArvore(filhos);
        filhos = filhos->proximoIrmao;
    }
    printf(")");                        // sempre fecha parêntese
}

PONT criarRaiz(TIPOCHAVE novaChave) {
    return criarNovoNo(novaChave);
}




bool removerNo(PONT raiz, TIPOCHAVE ch) {
    if (raiz == NULL) return false;

    PONT anterior = NULL;
    PONT alvo = raiz->ultimoFilho;

    // Passo 1:
    while (alvo != NULL && alvo->chave != ch) {
        anterior = alvo;
        alvo = alvo->proximoIrmao;
    }

    // Passo 2:
    if (alvo != NULL) {

        
        if (anterior == NULL) {
            raiz->ultimoFilho = alvo->proximoIrmao;
        } else {
            anterior->proximoIrmao = alvo->proximoIrmao;
        }
        
        if (alvo->ultimoFilho != NULL) {
            
            PONT ultimoDaLista = alvo->ultimoFilho;
            
            while (ultimoDaLista->proximoIrmao != NULL) {
                ultimoDaLista = ultimoDaLista->proximoIrmao;
            }

            ultimoDaLista->proximoIrmao = raiz->ultimoFilho;
            raiz->ultimoFilho = alvo->ultimoFilho;
        }

        free(alvo);
        return true;
    }

    // Passo 3:
    PONT filho = raiz->ultimoFilho;
    // Navega por cada filho e tenta remover o nó alvo
    while (filho != NULL) {
        if (removerNo(filho, ch)) return true;
        filho = filho->proximoIrmao;
    }

    return false;
}