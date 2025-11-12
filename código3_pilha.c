#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== Pilha (stack) baseada em lista encadeada ===== */

typedef struct Node {
    char value;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
    size_t size;
} Stack;

/* Inicializa pilha */
void stack_init(Stack *s) {
    s->top = NULL;
    s->size = 0;
}

/* Retorna 1 se vazia, 0 caso contrário */
int isEmpty(const Stack *s) {
    return s->top == NULL;
}

/* Empilha (push) */
void push(Stack *s, char v) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (!n) {
        fprintf(stderr, "Erro de alocacao de memoria\n");
        exit(EXIT_FAILURE);
    }
    n->value = v;
    n->next  = s->top;
    s->top   = n;
    s->size++;
}

/* Desempilha (pop). Retorna 1 se ok e escreve em *out; 0 se pilha vazia */
int pop(Stack *s, char *out) {
    if (isEmpty(s)) return 0;
    Node *n = s->top;
    if (out) *out = n->value;
    s->top = n->next;
    free(n);
    s->size--;
    return 1;
}

/* Retorna o topo sem remover. 1 se ok e escreve em *out; 0 se vazia */
int top(const Stack *s, char *out) {
    if (isEmpty(s)) return 0;
    if (out) *out = s->top->value;
    return 1;
}

/* Libera toda a memória da pilha */
void free_stack(Stack *s) {
    Node *p = s->top;
    while (p) {
        Node *nx = p->next;
        free(p);
        p = nx;
    }
    s->top = NULL;
    s->size = 0;
}

/* ===== Verificação de parênteses/colchetes/chaves balanceados ===== */

static int is_open(char c) {
    return c=='(' || c=='[' || c=='{';
}

static int is_close(char c) {
    return c==')' || c==']' || c=='}';
}

static int matches(char open, char close) {
    return (open=='(' && close==')') ||
           (open=='[' && close==']') ||
           (open=='{' && close=='}');
}

/* Percorre a string e verifica balanceamento */
int isBalanced(const char *expr) {
    Stack s; stack_init(&s);

    for (const char *p = expr; *p; ++p) {
        char c = *p;
        if (is_open(c)) {
            push(&s, c);
        } else if (is_close(c)) {
            char topc;
            if (!pop(&s, &topc) || !matches(topc, c)) {
                free_stack(&s);
                return 0; // encontrou fechamento sem correspondente
            }
        }
        // demais caracteres são ignorados
    }

    int balanced = isEmpty(&s);
    free_stack(&s);
    return balanced;
}

/* ===== Exemplo de uso ===== */
int main(void) {
    // Exemplos rápidos
    const char *tests[] = {
        "([{}])",        // ok
        "([]{})",        // ok
        "([)]",          // erro
        "(((())))[]{}",  // ok
        "({[}])",        // erro
        "func(x[2*y]{z})", // ok
        NULL
    };

    printf("Testes predefinidos:\n");
    for (int i = 0; tests[i]; ++i) {
        printf("  %-20s -> %s\n", tests[i],
               isBalanced(tests[i]) ? "BALANCEADA" : "NAO BALANCEADA");
    }

    // Leitura de uma expressão do usuário (até 1023 chars)
    char buf[1024];
    printf("\nDigite uma expressao para checar (Enter para pular): ");
    if (fgets(buf, sizeof(buf), stdin)) {
        // remove \n
        buf[strcspn(buf, "\n")] = '\0';
        if (buf[0] != '\0') {
            printf("Sua expressao -> %s\n",
                   isBalanced(buf) ? "BALANCEADA" : "NAO BALANCEADA");
        }
    }

    // Demonstração simples das operações da pilha
    Stack demo; stack_init(&demo);
    push(&demo, 'A');
    push(&demo, 'B');
    push(&demo, 'C');

    char t;
    if (top(&demo, &t)) printf("\nTopo atual: %c\n", t); // C
    while (pop(&demo, &t)) printf("pop: %c\n", t);       // C B A
    printf("Pilha vazia? %s\n", isEmpty(&demo) ? "sim" : "nao");
    free_stack(&demo);

    return 0;
}
