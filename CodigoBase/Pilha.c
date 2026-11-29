#include <stdio.h>
#include <stdlib.h>

#include "Pilha.h"

/**
 * @brief Estrutura de dados para representar um nó da pilha
 *
 */
typedef struct no {
    Imagem *imagem;
    struct no *proximo;
} No;

/**
 * @brief Estrutura de dados para representar uma pilha
 *
 */
struct pilha {
    No *inicio;
    int n;
};

/**
 * @brief Cria uma nova pilha vazia
 *
 * @return Pilha* Ponteiro para a pilha criada
 */
Pilha *criaPilha() {
    Pilha *p = malloc(sizeof(Pilha));
    p->inicio = NULL;
    p->n = 0;
    return p;
}

/**
 * @brief Libera a memória alocada para uma pilha
 *
 * @param pilha Ponteiro para a pilha a ser liberada
 */
void liberaPilha(Pilha *pilha) {
    //AVISO(Pilha.c : Ainda não implementei a função 'liberaPilha');
    // Com você :)
    if(pilha==NULL)
        return;

    No *aux = pilha->inicio;
    No *atual = pilha->inicio;

    for(int i =0; i< pilha->n; i++){
        pilha->inicio = pilha->inicio->proximo;
        liberaImagem(atual->imagem);
        free(atual);

        atual = pilha->inicio;
    }

    free(pilha);
}

No *criaNoPilha(Imagem *img) {
    No *novoNo = malloc(sizeof(No));
    novoNo->imagem = img;
    novoNo->proximo=NULL;

    return novoNo;
}

/**
 * @brief Adiciona um elemento na pilha
 *
 * AVISO IMPORTANTE: Gestão de Memória
 * Nesta implementação, a Pilha assume a posse (ownership) das imagens que recebe.
 * Isso significa que, ao fazer um pushPilha, a responsabilidade de liberar aquela memória
 * passa a ser da Pilha (via liberaPilha ou popPilha).
 *
 * @param pilha Ponteiro para a pilha
 * @param img Ponteiro para a imagem a ser adicionada
 *
 * Exemplo de uso seguro: pushPilha(pilha, copiaImagem(imagemAtual));
 */
void pushPilha(Pilha *pilha, Imagem *img) {
    //AVISO(Pilha.c : Ainda não implementei a função 'pushPilha');
    // Com você :)
    if(pilha==NULL)
        return;

    if(pilha->n == 0){
        pilha->inicio = criaNoPilha(img);
        pilha->n +=1;
    }else{
        No *aux = pilha->inicio;
        pilha->inicio = criaNoPilha(img);
        pilha->n +=1;
        pilha->inicio->proximo = aux;
    }
}

/**
 * @brief Remove o elemento do topo da pilha
 *
 * @param pilha Ponteiro para a pilha
 */
void popPilha(Pilha *pilha) {
    /* ATENÇÃO: não se esqueça de liberar a imagem alocada */
    //AVISO(Pilha.c : Ainda não implementei a função 'popPilha');
    if(pilhaVazia(pilha)){
        return;
    }
    
    No *aux = pilha->inicio;

    if(pilha->n == 1)
        pilha->inicio = NULL;
    else
        pilha->inicio = aux->proximo;

    pilha->n -=1;
    liberaImagem(aux->imagem);
    free(aux);
}

/**
 * @brief Retorna o elemento do topo da pilha
 *
 * @param pilha Ponteiro para a pilha
 * @return Imagem* Ponteiro para a imagem do topo da pilha
 */
Imagem *topPilha(Pilha *pilha){
    //AVISO(Pilha.c : Ainda não implementei a função 'topPilha');
    // Com você :)
    if(pilha==NULL)
        return NULL;
    else if(pilha->n>0)
        return pilha->inicio->imagem;

    return NULL;
}

/**
 * @brief Verifica se a pilha está vazia
 *
 * @param pilha Ponteiro para a pilha
 * @return true Se a pilha estiver vazia
 * @return false Se a pilha não estiver vazia
 */
bool pilhaVazia(Pilha *pilha) {
    return pilha == NULL || pilha->inicio == NULL;
}

/**
 * @brief Retorna o tamanho da pilha
 *
 * @param pilha Ponteiro para a pilha
 * @return int Tamanho da pilha
 */
int tamanhoPilha(Pilha *pilha) {
    return pilha->n;
}
