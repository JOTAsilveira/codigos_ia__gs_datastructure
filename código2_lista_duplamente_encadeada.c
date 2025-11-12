#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    size_t size;
} List;

// --- utilitários ---
static Node* criar_no(int valor) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (!n) {
        fprintf(stderr, "Erro de alocacao de memoria\n");
        exit(EXIT_FAILURE);
    }
    n->valor = valor;
    n->prev = n->next = NULL;
    return n;
}

void init_list(List *l) {
    l->head = l->tail = NULL;
    l->size = 0;
}

int vazia(const List *l) {
    return l->size == 0;
}

// --- inserções ---
void push_front(List *l, int valor) {
    Node *n = criar_no(valor);
    n->next = l->head;
    if (l->head) l->head->prev = n;
    l->head = n;
    if (!l->tail) l->tail = n;   // se estava vazia
    l->size++;
}

void push_back(List *l, int valor) {
    Node *n = criar_no(valor);
    n->prev = l->tail;
    if (l->tail) l->tail->next = n;
    l->tail = n;
    if (!l->head) l->head = n;   // se estava vazia
    l->size++;
}

// --- remoções (retornam 1 se removeram e gravam em *out) ---
int pop_front(List *l, int *out) {
    if (vazia(l)) return 0;
    Node *n = l->head;
    if (out) *out = n->valor;
    l->head = n->next;
    if (l->head) l->head->prev = NULL;
    else l->tail = NULL;         // ficou vazia
    free(n);
    l->size--;
    return 1;
}

int pop_back(List *l, int *out) {
    if (vazia(l)) return 0;
    Node *n = l->tail;
    if (out) *out = n->valor;
    l->tail = n->prev;
    if (l->tail) l->tail->next = NULL;
    else l->head = NULL;         // ficou vazia
    free(n);
    l->size--;
    return 1;
}

// --- percursos ---
void print_forward(const List *l) {
    const Node *p = l->head;
    printf("head -> ");
    while (p) {
        printf("%d ", p->valor);
        p = p->next;
    }
    printf("<- tail  (size=%zu)\n", l->size);
}

void print_backward(const List *l) {
    const Node *p = l->tail;
    printf("tail -> ");
    while (p) {
        printf("%d ", p->valor);
        p = p->prev;
    }
    printf("<- head  (size=%zu)\n", l->size);
}

// --- liberar memória ---
void free_list(List *l) {
    Node *p = l->head;
    while (p) {
        Node *nx = p->next;
        free(p);
        p = nx;
    }
    l->head = l->tail = NULL;
    l->size = 0;
}

// --- exemplo de uso ---
int main(void) {
    List lista;
    init_list(&lista);

    // Inserções
    push_front(&lista, 20);
    push_front(&lista, 10);
    push_back(&lista, 30);
    push_back(&lista, 40);

    print_forward(&lista);   // head -> 10 20 30 40
    print_backward(&lista);  // tail -> 40 30 20 10

    // Remoções
    int x;
    if (pop_front(&lista, &x)) printf("Removido do inicio: %d\n", x);
    if (pop_back(&lista, &x))  printf("Removido do final: %d\n", x);

    print_forward(&lista);   // head -> 20 30
    print_backward(&lista);  // tail -> 30 20

    free_list(&lista);
    return 0;
}
