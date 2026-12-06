#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>

using namespace std;

// --- Структура для списка смежности (Задание 1.3*) ---
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

// --- Структуры для своей очереди на основе списка (Задание 2*) ---
typedef struct QueueNode {
    int data;
    struct QueueNode* next;
} QueueNode;

typedef struct MyQueue {
    QueueNode* head;
    QueueNode* tail;
} MyQueue;

// Функции для работы со своей очередью
void initQueue(MyQueue* q) {
    q->head = NULL;
    q->tail = NULL;
}

int isEmpty(MyQueue* q) {
    return (q->head == NULL);
}

void pushQueue(MyQueue* q, int value) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->data = value;
    newNode->next = NULL;

    if (q->tail == NULL) {
        q->head = newNode;
        q->tail = newNode;
    }
    else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

int popQueue(MyQueue* q) {
    if (isEmpty(q)) return -1;

    QueueNode* temp = q->head;
    int value = temp->data;
    q->head = q->head->next;

    if (q->head == NULL) {
        q->tail = NULL;
    }

    free(temp);
    return value;
}

// --- Работа с матрицей смежности ---
int** generateMatrix(int n) {
    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)malloc(n * sizeof(int));
    }

    // Неориентированный граф: матрица симметрична, на диагонали нули
    for (int i = 0; i < n; i++) {
        G[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            int edge = rand() % 2;
            G[i][j] = edge;
            G[j][i] = edge;
        }
    }
    return G;
}

void printMatrix(int** G, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", G[i][j]);
        }
        printf("\n");
    }
}

void freeMatrix(int** G, int n) {
    for (int i = 0; i < n; i++) {
        free(G[i]);
    }
    free(G);
}

// --- Работа со списками смежности (Задание 1.3*) ---
Node** matrixToAdjList(int** G, int n) {
    Node** adjList = (Node**)malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++) {
        adjList[i] = NULL;
        // Идем с конца, чтобы при вставке в начало вершины шли по возрастанию
        for (int j = n - 1; j >= 0; j--) {
            if (G[i][j] == 1) {
                Node* newNode = (Node*)malloc(sizeof(Node));
                newNode->vertex = j;
                newNode->next = adjList[i];
                adjList[i] = newNode;
            }
        }
    }
    return adjList;
}

void printAdjList(Node** adjList, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d: ", i + 1);
        Node* curr = adjList[i];
        while (curr != NULL) {
            printf("%d ", curr->vertex + 1);
            curr = curr->next;
        }
        printf("\n");
    }
}

void freeAdjList(Node** adjList, int n) {
    for (int i = 0; i < n; i++) {
        Node* curr = adjList[i];
        while (curr != NULL) {
            Node* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    free(adjList);
}

// --- Задание 1.2: BFS по матрице смежности (стандартная std::queue) ---
void BFS_matrix_std(int** G, int n, int start, int* NUM, int printOutput) {
    queue<int> Q;
    Q.push(start);
    NUM[start] = 1;

    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();

        if (printOutput) {
            printf("%d ", v + 1);
        }

        for (int i = 0; i < n; i++) {
            if (G[v][i] == 1 && NUM[i] == 0) {
                Q.push(i);
                NUM[i] = 1;
            }
        }
    }
}

void run_BFS_matrix_std(int** G, int n, int printOutput) {
    int* NUM = (int*)calloc(n, sizeof(int));

    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            BFS_matrix_std(G, n, v, NUM, printOutput);
        }
    }

    free(NUM);
}

// --- Задание 1.3*: BFS по спискам смежности (std::queue) ---
void BFS_list_std(Node** adjList, int start, int* NUM, int printOutput) {
    queue<int> Q;
    Q.push(start);
    NUM[start] = 1;

    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();

        if (printOutput) {
            printf("%d ", v + 1);
        }

        Node* curr = adjList[v];
        while (curr != NULL) {
            int neighbor = curr->vertex;
            if (NUM[neighbor] == 0) {
                Q.push(neighbor);
                NUM[neighbor] = 1;
            }
            curr = curr->next;
        }
    }
}

void run_BFS_list_std(Node** adjList, int n, int printOutput) {
    int* NUM = (int*)calloc(n, sizeof(int));

    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            BFS_list_std(adjList, v, NUM, printOutput);
        }
    }

    free(NUM);
}

// --- Задание 2.1*: BFS по матрице смежности (своя очередь на списке) ---
void BFS_matrix_custom(int** G, int n, int start, int* NUM, int printOutput) {
    MyQueue Q;
    initQueue(&Q);

    pushQueue(&Q, start);
    NUM[start] = 1;

    while (!isEmpty(&Q)) {
        int v = popQueue(&Q);

        if (printOutput) {
            printf("%d ", v + 1);
        }

        for (int i = 0; i < n; i++) {
            if (G[v][i] == 1 && NUM[i] == 0) {
                pushQueue(&Q, i);
                NUM[i] = 1;
            }
        }
    }
}

void run_BFS_matrix_custom(int** G, int n, int printOutput) {
    int* NUM = (int*)calloc(n, sizeof(int));

    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            BFS_matrix_custom(G, n, v, NUM, printOutput);
        }
    }

    free(NUM);
}

// --- Задание 2.2*: Сравнение времени работы ---
void compareTime() {
    int sizes[] = { 500, 1000, 2000, 3000, 4000 };
    int count = sizeof(sizes) / sizeof(sizes[0]);

    printf("\n=== Задание 2.2*: Сравнение времени работы ===\n");
    printf("Вершин\t| std::queue (сек)\t| Своя очередь (сек)\n");
    printf("-----------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        int n = sizes[i];
        int** G = generateMatrix(n);

        // Замер для std::queue
        clock_t start = clock();
        run_BFS_matrix_std(G, n, 0);
        clock_t end = clock();
        double timeStd = (double)(end - start) / CLOCKS_PER_SEC;

        // Замер для своей очереди
        start = clock();
        run_BFS_matrix_custom(G, n, 0);
        end = clock();
        double timeCustom = (double)(end - start) / CLOCKS_PER_SEC;

        printf("%d\t| %.6f\t\t| %.6f\n", n, timeStd, timeCustom);

        freeMatrix(G, n);
    }
}

int main() {
    setlocale(LC_ALL, "Rus");
    srand((unsigned int)time(NULL));

    int n;
    printf("Введите количество вершин графа: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректный размер графа.\n");
        return 1;
    }

    // Задание 1.1: Генерация и вывод матрицы
    int** G = generateMatrix(n);
    printf("\nМатрица смежности графа G:\n");
    printMatrix(G, n);

    // Задание 1.2: Обход в ширину (матрица + std::queue)
    printf("\nОбход в ширину (матрица, std::queue):\n");
    run_BFS_matrix_std(G, n, 1);
    printf("\n");

    // Задание 1.3*: Списки смежности и обход по ним
    Node** adjList = matrixToAdjList(G, n);
    printf("\nСписки смежности:\n");
    printAdjList(adjList, n);

    printf("\nОбход в ширину (списки смежности):\n");
    run_BFS_list_std(adjList, n, 1);
    printf("\n");

    // Задание 2.1*: Обход в ширину (матрица + своя очередь)
    printf("\nОбход в ширину (матрица, своя очередь):\n");
    run_BFS_matrix_custom(G, n, 1);
    printf("\n");

    freeAdjList(adjList, n);
    freeMatrix(G, n);

    // Задание 2.2*: Сравнение времени на больших графах
    compareTime();

    return 0;
}