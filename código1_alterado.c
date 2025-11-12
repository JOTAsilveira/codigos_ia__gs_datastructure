#include <stdio.h>
#include <stdlib.h>

// Estrutura de nó da lista
typedef struct Node {
    int valor;
    struct Node *prox;
} Node;

// Função para criar um novo nó
Node* criarNo(int valor) {
    Node* novo = (Node*)malloc(sizeof(Node));
    if (novo == NULL) {
        printf("Erro de alocação de memória!\n");
        exit(1);
    }
    novo->valor = valor;
    novo->prox = NULL;
    return novo;
}

// Inserir em ordem crescente
void inserirOrdenado(Node **inicio, int valor) {
    Node *novo = criarNo(valor);
    Node *atual = *inicio;
    Node *anterior = NULL;

    // Encontrar a posição correta
    while (atual != NULL && atual->valor < valor) {
        anterior = atual;
        atual = atual->prox;
    }

    // Inserir no início
    if (anterior == NULL) {
        novo->prox = *inicio;
        *inicio = novo;
    }
    // Inserir no meio ou fim
    else {
        anterior->prox = novo;
        novo->prox = atual;
    }
}

// Remover um elemento dado um valor
void removerValor(Node **inicio, int valor) {
    Node *atual = *inicio;
    Node *anterior = NULL;

    while (atual != NULL && atual->valor != valor) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        printf("Valor %d não encontrado.\n", valor);
        return;
    }

    // Remoção no início
    if (anterior == NULL)
        *inicio = atual->prox;
    else
        anterior->prox = atual->prox;

    free(atual);
    printf("Valor %d removido com sucesso.\n", valor);
}

// Buscar um valor e retornar o ponteiro para o nó (ou NULL)
Node* buscar(Node *inicio, int valor) {
    Node *atual = inicio;
    while (atual != NULL) {
        if (atual->valor == valor)
            return atual;
        atual = atual->prox;
    }
    return NULL;
}

// Exibir lista
void exibirLista(Node *inicio) {
    Node *atual = inicio;
    printf("Lista: ");
    while (atual != NULL) {
        printf("%d ", atual->valor);
        atual = atual->prox;
    }
    printf("\n");
}

// Função para liberar toda a memória da lista
void liberarLista(Node **inicio) {
    Node *atual = *inicio;
    Node *proxNo;
    while (atual != NULL) {
        proxNo = atual->prox;
        free(atual);
        atual = proxNo;
    }
    *inicio = NULL; // evita ponteiro pendente
    printf("Memória liberada com sucesso.\n");
}

// Função principal (exemplo de uso)
int main() {
    Node *lista = NULL;

    inserirOrdenado(&lista, 5);
    inserirOrdenado(&lista, 2);
    inserirOrdenado(&lista, 8);
    inserirOrdenado(&lista, 3);

    exibirLista(lista);

    Node *encontrado = buscar(lista, 3);
    if (encontrado)
        printf("Valor %d encontrado no endereço %p.\n", encontrado->valor, (void*)encontrado);
    else
        printf("Valor não encontrado.\n");

    removerValor(&lista, 5);
    exibirLista(lista);

    removerValor(&lista, 10); // exemplo de valor inexistente

    // Libera memória antes de encerrar
    liberarLista(&lista);

    return 0;
}
