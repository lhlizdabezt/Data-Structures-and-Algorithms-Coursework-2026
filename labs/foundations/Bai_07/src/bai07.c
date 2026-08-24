#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
} Stack;

typedef struct {
    Node *front;
    Node *rear;
} Queue;

typedef struct CharNode {
    char data;
    struct CharNode *next;
} CharNode;

typedef struct {
    CharNode *top;
} CharStack;

typedef struct CharQueueNode {
    char data;
    struct CharQueueNode *next;
} CharQueueNode;

typedef struct {
    CharQueueNode *front;
    CharQueueNode *rear;
} CharQueue;

static void ensure_dir(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static Node *new_node(int x) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) {
        return NULL;
    }
    p->data = x;
    p->next = NULL;
    return p;
}

static void InitStack(Stack *s) {
    s->top = NULL;
}

static int EmptyStack(Stack s) {
    return s.top == NULL;
}

static void Push(Stack *s, int x) {
    Node *p = new_node(x);
    if (!p) {
        return;
    }
    p->next = s->top;
    s->top = p;
}

static int Top(Stack s, int *out) {
    if (EmptyStack(s)) {
        return 0;
    }
    *out = s.top->data;
    return 1;
}

static int Pop(Stack *s, int *out) {
    if (EmptyStack(*s)) {
        return 0;
    }
    Node *p = s->top;
    *out = p->data;
    s->top = p->next;
    free(p);
    return 1;
}

static void ClearStack(Stack *s) {
    int x;
    while (Pop(s, &x)) {
    }
}

static void InitQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

static int EmptyQueue(Queue q) {
    return q.front == NULL;
}

static void EnQueue(Queue *q, int x) {
    Node *p = new_node(x);
    if (!p) {
        return;
    }
    if (q->rear == NULL) {
        q->front = p;
        q->rear = p;
    } else {
        q->rear->next = p;
        q->rear = p;
    }
}

static int Front(Queue q, int *out) {
    if (EmptyQueue(q)) {
        return 0;
    }
    *out = q.front->data;
    return 1;
}

static int DeQueue(Queue *q, int *out) {
    if (EmptyQueue(*q)) {
        return 0;
    }
    Node *p = q->front;
    *out = p->data;
    q->front = p->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(p);
    return 1;
}

static void ClearQueue(Queue *q) {
    int x;
    while (DeQueue(q, &x)) {
    }
}

static void CharStackInit(CharStack *s) {
    s->top = NULL;
}

static void CharPush(CharStack *s, char c) {
    CharNode *p = (CharNode *)malloc(sizeof(CharNode));
    if (!p) {
        return;
    }
    p->data = c;
    p->next = s->top;
    s->top = p;
}

static int CharPop(CharStack *s, char *out) {
    if (s->top == NULL) {
        return 0;
    }
    CharNode *p = s->top;
    *out = p->data;
    s->top = p->next;
    free(p);
    return 1;
}

static void CharStackClear(CharStack *s) {
    char c;
    while (CharPop(s, &c)) {
    }
}

static int match_pair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

static int is_balanced_parentheses(const char *s) {
    CharStack st;
    CharStackInit(&st);

    for (int i = 0; s[i] != '\0'; ++i) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            CharPush(&st, c);
        } else if (c == ')' || c == ']' || c == '}') {
            char open;
            if (!CharPop(&st, &open) || !match_pair(open, c)) {
                CharStackClear(&st);
                return 0;
            }
        }
    }

    int ok = st.top == NULL;
    CharStackClear(&st);
    return ok;
}

static void CharQueueInit(CharQueue *q) {
    q->front = NULL;
    q->rear = NULL;
}

static void CharEnQueue(CharQueue *q, char c) {
    CharQueueNode *p = (CharQueueNode *)malloc(sizeof(CharQueueNode));
    if (!p) {
        return;
    }
    p->data = c;
    p->next = NULL;
    if (q->rear == NULL) {
        q->front = p;
        q->rear = p;
    } else {
        q->rear->next = p;
        q->rear = p;
    }
}

static int CharDeQueue(CharQueue *q, char *out) {
    if (q->front == NULL) {
        return 0;
    }
    CharQueueNode *p = q->front;
    *out = p->data;
    q->front = p->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(p);
    return 1;
}

static void CharQueueClear(CharQueue *q) {
    char c;
    while (CharDeQueue(q, &c)) {
    }
}

static int is_palindrome_by_queue(const char *s) {
    char clean[256];
    int n = 0;
    CharQueue q;
    CharQueueInit(&q);

    for (int i = 0; s[i] != '\0' && n < (int)sizeof(clean) - 1; ++i) {
        if (isalnum((unsigned char)s[i])) {
            clean[n] = (char)tolower((unsigned char)s[i]);
            CharEnQueue(&q, clean[n]);
            ++n;
        }
    }
    clean[n] = '\0';

    for (int i = n - 1; i >= 0; --i) {
        char front;
        if (!CharDeQueue(&q, &front) || front != clean[i]) {
            CharQueueClear(&q);
            return 0;
        }
    }
    return 1;
}

static void demo_stack(void) {
    Stack s;
    int x;
    InitStack(&s);
    Push(&s, 10);
    Push(&s, 20);
    Push(&s, 30);
    if (Top(s, &x)) {
        printf("Top stack = %d\n", x);
    }
    printf("Pop stack: ");
    while (Pop(&s, &x)) {
        printf("%d ", x);
    }
    printf("\n");
    ClearStack(&s);
}

static void demo_queue(void) {
    Queue q;
    int x;
    InitQueue(&q);
    EnQueue(&q, 10);
    EnQueue(&q, 20);
    EnQueue(&q, 30);
    if (Front(q, &x)) {
        printf("Front queue = %d\n", x);
    }
    printf("DeQueue: ");
    while (DeQueue(&q, &x)) {
        printf("%d ", x);
    }
    printf("\n");
    ClearQueue(&q);
}

int main(void) {
    ensure_dir("outputs");
    printf("LAB 07 - STACKS AND QUEUES\n\n");

    demo_stack();
    demo_queue();

    const char *expr1 = "{[a + b] * (c + d)}";
    const char *expr2 = "{[(])}";
    printf("\nBalanced-delimiter checks:\n");
    printf("%s => %s\n", expr1, is_balanced_parentheses(expr1) ? "balanced" : "unbalanced");
    printf("%s => %s\n", expr2, is_balanced_parentheses(expr2) ? "balanced" : "unbalanced");

    const char *p1 = "radar";
    const char *p2 = "data";
    const char *p3 = "Madam";
    printf("\nQueue-based palindrome checks:\n");
    printf("%s => %s\n", p1, is_palindrome_by_queue(p1) ? "yes" : "no");
    printf("%s => %s\n", p2, is_palindrome_by_queue(p2) ? "yes" : "no");
    printf("%s => %s\n", p3, is_palindrome_by_queue(p3) ? "yes" : "no");

    return 0;
}
