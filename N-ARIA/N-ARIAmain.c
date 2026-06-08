#include<stdio.h>
#include<stdlib.h>
#include "N-ARIA.h"

int main(int argc, char** argv) {


    PONT r;
    PONT raiz = NULL;

    int v,p,b, n,h,rem;
    int continuar = 1;

    do {

        printf("\n\tMenu de Opção\n\n");
        printf("1. Inicializa a arvore \n");
        printf("2. Insere na árvore\n");
        printf("3. Buscar um valor na árvore\n");
        printf("4. Conta o número de nós da árvore\n");
        printf("5. Imprime a árvore\n");
        printf("6. Imprime a altura da árvore\n");
        printf("7. Remove um nó da árvore\n");
        printf("0.  Sair\n");

        scanf("%d", &continuar);
        system("cls || clear");

        switch (continuar) {
            case 1:
                printf("Digite o nó raiz da árvore:");
                scanf("%d", &v);
                raiz = criarRaiz(v);
                printf("Árvore criada com sucesso!");
                break;

            case 2:
                printf("Digite um número para inserir na arvore:");
                scanf("%d", &v);
                printf("Digite o nó pai:");
                scanf("%d", &p);
                if (inserirFilho(raiz, v, p)) {
                    printf("No inserido com sucesso!\n");
                } else {
                    printf("Erro: No pai nao encontrado.\n");
                }
                break;
                
            case 3:
                printf("Digite um valor para pesquisar na árvores!!");
                scanf("%d", &b);
                r = buscarChave(raiz, b);
                if (r == NULL)
                    printf("O valor %d, não foi localizado", b);
                else
                    printf("O valor %d foi localizado na árvore", b);
                break;
                
            case 4:
                n=numeroDeNos2(raiz);
                printf("A arvore tem %d elementos",n);
                break;
                
           case 5:
               
                exibirArvore(raiz);
                printf("\n");
                break;
           
            case 6:
                h=altura(raiz);
                printf("A altura da árvore é %d",h);
                
                break;

            case 7: 
                printf("Digite o valor do nó a remover: ");
                scanf("%d", &rem);
                if (raiz != NULL && raiz->chave == rem) {
                    printf("Não é permitido remover a raiz.\n");
                } else if (removerNo(raiz, rem)) {
                    printf("Nó %d removido com sucesso!\n", rem);
                } else {
                    printf("Valor %d não encontrado na árvore.\n", rem);
                }
                break;

            case 0:
                break;
            default:
                printf("Digite uma opção valida\n");
        }
    } while (continuar);


}