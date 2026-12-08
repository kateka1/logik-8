#define _CRT_SECURE_NO_WARNINGS 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>  // Стандартная очередь из C++ (по заданию 1.2)
#include <chrono> // Высокоточный таймер для замера времени обхода

using namespace std;

// --- Структура для списка смежности (Задание 1.3*) ---
typedef struct Node {
    int vertex;        // Номер смежной вершины
    struct Node* next; // Указатель на следующего соседа
} Node;

// --- Структуры для своей очереди на основе списка (Задание 2*) ---
typedef struct QueueNode {
    int data;               // Номер вершины в очереди
    struct QueueNode* next; // Указатель на следующий элемент
} QueueNode;

typedef struct MyQueue {
    QueueNode* head; // Голова очереди (отсюда забираем элементы)
    QueueNode* tail; // Хвост очереди (сюда добавляем новые)
} MyQueue;

// Инициализация пустой очереди
void initQueue(MyQueue* q) {
    q->head = NULL;
    q->tail = NULL;
}

// Проверка очереди на пустоту (1 - пуста, 0 - есть элементы)
int isEmpty(MyQueue* q) {
    return (q->head == NULL);
}

// Добавление элемента в конец очереди
void pushQueue(MyQueue* q, int value) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->data = value;
    newNode->next = NULL;

    // Если очередь пуста, новый узел становится и головой, и хвостом
    if (q->tail == NULL) {
        q->head = newNode;
        q->tail = newNode;
    }
    else {
        q->tail->next = newNode; // Цепляем к текущему хвосту
        q->tail = newNode;       // Сдвигаем хвост на новый элемент
    }
}

// Извлечение элемента из начала очереди
int popQueue(MyQueue* q) {
    if (isEmpty(q)) return -1;

    QueueNode* temp = q->head;
    int value = temp->data;
    q->head = q->head->next; // Сдвигаем голову на следующий элемент

    // Если забрали последний элемент, обнуляем и хвост
    if (q->head == NULL) {
        q->tail = NULL;
    }

    free(temp);
    return value;
}

// --- Работа с матрицей смежности ---
int** generateMatrix(int n, double edgeProbPercent) {
    double edgeProb = edgeProbPercent / 100.0;

    // Выделяем память под двумерный массив n x n
    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)malloc(n * sizeof(int));
    }

    // Неориентированный граф: матрица симметрична, на главной диагонали нули (без петель)
    for (int i = 0; i < n; i++) {
        G[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            double r = (double)rand() / ((double)RAND_MAX + 1.0);
            int edge = (r < edgeProb) ? 1 : 0; // 0 - ребра нет, 1 - ребро есть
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
        printf("%d: ", i + 1); // +1 для нумерации вершин с единицы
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
    NUM[start] = 1; // Помечаем стартовую вершину как посещенную

    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();

        // printOutput = 0 при замере времени, чтобы вывод в консоль не тормозил тест
        if (printOutput) {
            printf("%d ", v + 1);
        }

        // Проверяем всю строку матрицы для текущей вершины v
        for (int i = 0; i < n; i++) {
            if (G[v][i] == 1 && NUM[i] == 0) {
                Q.push(i);
                NUM[i] = 1; // Помечаем сразу при добавлении, чтобы не попала в очередь дважды
            }
        }
    }
}

void run_BFS_matrix_std(int** G, int n, int printOutput) {
    // calloc выделяет память и сразу заполняет массив посещений нулями
    int* NUM = (int*)calloc(n, sizeof(int));

    // Внешний цикл нужен на случай, если граф несвязный (состоит из нескольких частей)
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

        // Проходим только по списку реальных соседей вершины v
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

// --- BFS по спискам смежности (своя очередь на списке) ---
void BFS_list_custom(Node** adjList, int start, int* NUM, int printOutput) {
    MyQueue Q;
    initQueue(&Q);

    pushQueue(&Q, start);
    NUM[start] = 1;

    while (!isEmpty(&Q)) {
        int v = popQueue(&Q);

        if (printOutput) {
            printf("%d ", v + 1);
        }

        Node* curr = adjList[v];
        while (curr != NULL) {
            int neighbor = curr->vertex;
            if (NUM[neighbor] == 0) {
                pushQueue(&Q, neighbor);
                NUM[neighbor] = 1;
            }
            curr = curr->next;
        }
    }
}

void run_BFS_list_custom(Node** adjList, int n, int printOutput) {
    int* NUM = (int*)calloc(n, sizeof(int));

    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            BFS_list_custom(adjList, v, NUM, printOutput);
        }
    }

    free(NUM);
}

// --- Задание 2.2*: Сравнение времени работы ---
void compareTime(double edgeProbPercent) {
    int sizes[] = { 500, 1000, 2000, 3000, 4000 };
    int count = sizeof(sizes) / sizeof(sizes[0]);

    printf("\n=== Задание 2.2*: Сравнение времени работы (вероятность ребра = %g%%) ===\n", edgeProbPercent);
    printf("Время указано в секундах (только обход BFS):\n");
    printf("Вершин  | Матрица (queue) | Матрица (своя)  | Списки (queue)  | Списки (своя)\n");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        int n = sizes[i];
        // Один и тот же граф в матричном и списочном представлении для всех 4 алгоритмов
        int** G = generateMatrix(n, edgeProbPercent);
        Node** adjList = matrixToAdjList(G, n);

        // 1. Матрица + std::queue
        auto start = chrono::steady_clock::now();
        run_BFS_matrix_std(G, n, 0);
        auto end = chrono::steady_clock::now();
        double timeMatrixStd = chrono::duration<double>(end - start).count();

        // 2. Матрица + своя очередь
        start = chrono::steady_clock::now();
        run_BFS_matrix_custom(G, n, 0);
        end = chrono::steady_clock::now();
        double timeMatrixCustom = chrono::duration<double>(end - start).count();

        // 3. Списки смежности + std::queue
        start = chrono::steady_clock::now();
        run_BFS_list_std(adjList, n, 0);
        end = chrono::steady_clock::now();
        double timeListStd = chrono::duration<double>(end - start).count();

        // 4. Списки смежности + своя очередь
        start = chrono::steady_clock::now();
        run_BFS_list_custom(adjList, n, 0);
        end = chrono::steady_clock::now();
        double timeListCustom = chrono::duration<double>(end - start).count();

        printf("%-7d | %-15.6f | %-15.6f | %-15.6f | %-15.6f\n",
            n, timeMatrixStd, timeMatrixCustom, timeListStd, timeListCustom);

        freeAdjList(adjList, n);
        freeMatrix(G, n); // Освобождаем память после каждого теста
    }
}

int main() {
    setlocale(LC_ALL, "Rus");        // Подключаем русский язык в консоли
    setlocale(LC_NUMERIC, "C");      // Точка как разделитель дробной части
    srand((unsigned int)time(NULL)); // Инициализируем генератор случайных чисел

    int n;
    printf("Введите количество вершин графа: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некорректный размер графа.\n");
        return 1;
    }

    char probStr[64];
    printf("Введите вероятность появления ребра (от 0 до 100%%): ");
    if (scanf("%63s", probStr) != 1) {
        printf("Некорректная вероятность ребра.\n");
        return 1;
    }
    int len = 0;
    while (probStr[len] != '\0') {
        if (probStr[len] == ',') {
            probStr[len] = '.';
        }
        len++;
    }
    if (len > 0 && probStr[len - 1] == '%') {
        probStr[len - 1] = '\0';
    }
    char* endPtr = NULL;
    double edgeProbPercent = strtod(probStr, &endPtr);
    if (endPtr == probStr || *endPtr != '\0' || edgeProbPercent < 0.0 || edgeProbPercent > 100.0) {
        printf("Некорректная вероятность ребра. Введите число от 0 до 100.\n");
        return 1;
    }

    // Задание 1.1: Генерация и вывод матрицы
    int** G = generateMatrix(n, edgeProbPercent);
    printf("\nМатрица смежности графа G (вероятность ребра = %g%%):\n", edgeProbPercent);
    printMatrix(G, n);

    // Задание 1.2: Обход в ширину (матрица + std::queue)
    printf("\nОбход в ширину (матрица, std::queue):\n");
    run_BFS_matrix_std(G, n, 1);
    printf("\n");

    // Задание 1.3*: Списки смежности и обход по ним
    Node** adjList = matrixToAdjList(G, n);
    printf("\nСписки смежности:\n");
    printAdjList(adjList, n);

    printf("\nОбход в ширину (списки смежности, std::queue):\n");
    run_BFS_list_std(adjList, n, 1);
    printf("\n");

    // Задание 2.1*: Обход в ширину (матрица + своя очередь)
    printf("\nОбход в ширину (матрица, своя очередь):\n");
    run_BFS_matrix_custom(G, n, 1);
    printf("\n");

    // Обход в ширину (списки смежности + своя очередь)
    printf("\nОбход в ширину (списки смежности, своя очередь):\n");
    run_BFS_list_custom(adjList, n, 1);
    printf("\n");

    // Освобождаем память перед тестами производительности
    freeAdjList(adjList, n);
    freeMatrix(G, n);

    // Задание 2.2*: Сравнение времени на больших графах
    compareTime(edgeProbPercent);

    return 0;
}