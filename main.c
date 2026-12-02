
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20
#define MAX_CELLS (MAX * MAX)

// ---------------- STRUCTURES ----------------

// Graph representation
typedef struct {
    int adj[MAX_CELLS][4];
    int degree[MAX_CELLS];
} Graph;

// Queue representation
typedef struct {
    int data[MAX_CELLS];
    int front;
    int rear;
} Queue;

// ---------------- GLOBAL VARIABLES ----------------

char maze[MAX][MAX + 1];

int rows = 5;
int cols = 7;

// Movement: Up, Down, Left, Right
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

// ---------------- FUNCTION DECLARATIONS ----------------

int readNumber(char message[], int min, int max);

void displayMaze(void);
void loadMaze(int choice);
void enterCustomMaze(void);
int validateMaze(void);
void findStartEnd(int *start, int *end);

void createGraph(Graph *g);
void initializeQueue(Queue *q);
int isQueueEmpty(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);

void clearParent(int parent[]);

int BFS(Graph *g, int start, int end,
        int parent[], int *visitedCount);

int DFS(Graph *g, int current, int end,
        int visited[], int parent[], int *visitedCount);

void displayResult(char algorithm[], int found,
                   int parent[], int start, int end,
                   int visitedCount);

void runBFS(void);
void runDFS(void);
void compareAlgorithms(void);

// ==================================================
// INPUT FUNCTION
// ==================================================

int readNumber(char message[], int min, int max) {

    char input[100];
    char *end;
    long value;

    printf("%s", message);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return -1;

    value = strtol(input, &end, 10);

    while (*end == ' ' || *end == '\t' ||
           *end == '\n' || *end == '\r') {
        end++;
    }

    if (end == input || *end != '\0' ||
        value < min || value > max) {
        return -1;
    }

    return (int)value;
}

// ==================================================
// DISPLAY MAZE
// ==================================================

void displayMaze(void) {

    printf("\n========== CURRENT MAZE ==========\n\n");

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {
            printf("%c ", maze[i][j]);
        }

        printf("\n");
    }

    printf("\nS = Start");
    printf("\nE = Destination");
    printf("\n# = Wall");
    printf("\n. = Empty Path");
    printf("\n* = Final Path\n");
}

// ==================================================
// LOAD PREDEFINED MAZE
// ==================================================

void loadMaze(int choice) {

    const char *maze1[] = {
        "S..#...",
        ".#.#.#.",
        "...#...",
        ".###.#.",
        "......E"
    };

    const char *maze2[] = {
        "S.#....",
        "..#.#..",
        "###.#.#",
        "...#...",
        ".#####.",
        "......E"
    };

    const char **selected;

    if (choice == 1) {
        selected = maze1;
        rows = 5;
        cols = 7;
    }
    else {
        selected = maze2;
        rows = 6;
        cols = 7;
    }

    for (int i = 0; i < rows; i++) {
        strcpy(maze[i], selected[i]);
    }

    printf("\nPredefined Maze %d loaded successfully!\n", choice);
}

// ==================================================
// VALIDATE MAZE
// ==================================================

int validateMaze(void) {

    int startCount = 0;
    int endCount = 0;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            char ch = maze[i][j];

            if (ch == 'S')
                startCount++;

            else if (ch == 'E')
                endCount++;

            else if (ch != '.' && ch != '#')
                return 0;
        }
    }

    return (startCount == 1 && endCount == 1);
}

// ==================================================
// CUSTOM MAZE INPUT
// ==================================================

void enterCustomMaze(void) {

    char temp[MAX][MAX + 1];
    char line[100];

    int r, c;
    int startCount = 0;
    int endCount = 0;

    r = readNumber("\nEnter number of rows (1-20): ", 1, MAX);

    if (r == -1) {
        printf("Invalid row count!\n");
        return;
    }

    c = readNumber("Enter number of columns (1-20): ", 1, MAX);

    if (c == -1) {
        printf("Invalid column count!\n");
        return;
    }

    printf("\nEnter each row using S, E, # and .\n");
    printf("Each row must contain exactly %d characters.\n\n", c);

    for (int i = 0; i < r; i++) {

        printf("Enter row %d: ", i + 1);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("Input error! Maze not changed.\n");
            return;
        }

        line[strcspn(line, "\r\n")] = '\0';

        if ((int)strlen(line) != c) {
            printf("Incorrect row length! Maze not changed.\n");
            return;
        }

        for (int j = 0; j < c; j++) {

            char ch = line[j];

            if (ch != 'S' && ch != 'E' &&
                ch != '#' && ch != '.') {

                printf("Invalid character! Maze not changed.\n");
                return;
            }

            if (ch == 'S')
                startCount++;

            if (ch == 'E')
                endCount++;

            temp[i][j] = ch;
        }

        temp[i][c] = '\0';
    }

    if (startCount != 1 || endCount != 1) {

        printf("\nInvalid maze!\n");
        printf("Maze must contain exactly one S and one E.\n");
        printf("Previous maze is unchanged.\n");

        return;
    }

    // Copy only after successful validation
    rows = r;
    cols = c;

    for (int i = 0; i < rows; i++) {
        strcpy(maze[i], temp[i]);
    }

    printf("\nCustom maze loaded successfully!\n");
}

// ==================================================
// FIND START AND DESTINATION
// ==================================================

void findStartEnd(int *start, int *end) {

    *start = -1;
    *end = -1;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            int id = i * cols + j;

            if (maze[i][j] == 'S')
                *start = id;

            if (maze[i][j] == 'E')
                *end = id;
        }
    }
}

// ==================================================
// CREATE GRAPH
// ==================================================

void createGraph(Graph *g) {

    for (int i = 0; i < MAX_CELLS; i++) {
        g->degree[i] = 0;
    }

    for (int r = 0; r < rows; r++) {

        for (int c = 0; c < cols; c++) {

            // Ignore walls
            if (maze[r][c] == '#')
                continue;

            int current = r * cols + c;

            // Check four neighboring cells
            for (int d = 0; d < 4; d++) {

                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < rows &&
                    nc >= 0 && nc < cols &&
                    maze[nr][nc] != '#') {

                    int neighbor = nr * cols + nc;

                    g->adj[current][g->degree[current]] = neighbor;

                    g->degree[current]++;
                }
            }
        }
    }
}

// ==================================================
// QUEUE FUNCTIONS
// ==================================================

void initializeQueue(Queue *q) {

    q->front = 0;
    q->rear = -1;
}

int isQueueEmpty(Queue *q) {

    return q->front > q->rear;
}

void enqueue(Queue *q, int value) {

    if (q->rear < MAX_CELLS - 1) {

        q->rear++;
        q->data[q->rear] = value;
    }
}

int dequeue(Queue *q) {

    if (isQueueEmpty(q))
        return -1;

    int value = q->data[q->front];

    q->front++;

    return value;
}

// ==================================================
// INITIALIZE PARENT ARRAY
// ==================================================

void clearParent(int parent[]) {

    for (int i = 0; i < MAX_CELLS; i++) {
        parent[i] = -1;
    }
}

// ==================================================
// BREADTH FIRST SEARCH (BFS)
// ==================================================

int BFS(Graph *g, int start, int end,
        int parent[], int *visitedCount) {

    int visited[MAX_CELLS] = {0};

    Queue q;

    initializeQueue(&q);
    clearParent(parent);

    // Insert starting point
    enqueue(&q, start);

    visited[start] = 1;
    *visitedCount = 1;

    while (!isQueueEmpty(&q)) {

        int current = dequeue(&q);

        // Destination reached
        if (current == end)
            return 1;

        // Explore neighboring cells
        for (int i = 0; i < g->degree[current]; i++) {

            int neighbor = g->adj[current][i];

            if (!visited[neighbor]) {

                visited[neighbor] = 1;

                (*visitedCount)++;

                parent[neighbor] = current;

                enqueue(&q, neighbor);
            }
        }
    }

    return 0;
}

// ==================================================
// DEPTH FIRST SEARCH (DFS)
// ==================================================

int DFS(Graph *g, int current, int end,
        int visited[], int parent[], int *visitedCount) {

    visited[current] = 1;

    (*visitedCount)++;

    // Destination reached
    if (current == end)
        return 1;

    // Explore neighboring cells
    for (int i = 0; i < g->degree[current]; i++) {

        int neighbor = g->adj[current][i];

        if (!visited[neighbor]) {

            parent[neighbor] = current;

            if (DFS(g, neighbor, end,
                   visited, parent, visitedCount)) {

                return 1;
            }
        }
    }

    return 0;
}

// ==================================================
// DISPLAY ALGORITHM RESULT
// ==================================================

void displayResult(char algorithm[], int found,
                   int parent[], int start, int end,
                   int visitedCount) {

    char result[MAX][MAX + 1];

    printf("\n========== %s RESULT ==========\n", algorithm);

    if (!found) {

        printf("\nSorry! No path exists between S and E.\n");

        printf("Number of visited cells: %d\n", visitedCount);

        return;
    }

    // Copy original maze
    for (int i = 0; i < rows; i++) {
        strcpy(result[i], maze[i]);
    }

    int current = end;
    int pathLength = 0;

    // Trace path backwards
    while (current != start && current != -1) {

        int r = current / cols;
        int c = current % cols;

        // Preserve destination E
        if (current != end) {
            result[r][c] = '*';
        }

        current = parent[current];

        pathLength++;
    }

    printf("\nPath found successfully!\n");

    printf("\nFinal Maze:\n\n");

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {
            printf("%c ", result[i][j]);
        }

        printf("\n");
    }

    printf("\nNumber of visited cells: %d\n", visitedCount);

    printf("Path length (number of moves): %d\n", pathLength);
}

// ==================================================
// RUN BFS
// ==================================================

void runBFS(void) {

    Graph g;

    int start, end;
    int parent[MAX_CELLS];
    int visitedCount = 0;

    if (!validateMaze()) {

        printf("\nPlease load a valid maze first!\n");
        return;
    }

    createGraph(&g);
    findStartEnd(&start, &end);

    printf("\nRunning Breadth-First Search...\n");

    int found = BFS(&g, start, end,
                    parent, &visitedCount);

    displayResult("BFS", found, parent,
                  start, end, visitedCount);
}

// ==================================================
// RUN DFS
// ==================================================

void runDFS(void) {

    Graph g;

    int start, end;

    int visited[MAX_CELLS] = {0};
    int parent[MAX_CELLS];

    int visitedCount = 0;

    if (!validateMaze()) {

        printf("\nPlease load a valid maze first!\n");
        return;
    }

    createGraph(&g);
    findStartEnd(&start, &end);

    clearParent(parent);

    printf("\nRunning Depth-First Search...\n");

    int found = DFS(&g, start, end,
                    visited, parent, &visitedCount);

    displayResult("DFS", found, parent,
                  start, end, visitedCount);
}

// ==================================================
// COMPARE BFS AND DFS
// ==================================================

void compareAlgorithms(void) {

    Graph g;

    int start, end;

    int bfsParent[MAX_CELLS];
    int dfsParent[MAX_CELLS];

    int bfsVisited = 0;
    int dfsVisited = 0;

    int dfsMarked[MAX_CELLS] = {0};

    if (!validateMaze()) {

        printf("\nPlease load a valid maze first!\n");
        return;
    }

    createGraph(&g);
    findStartEnd(&start, &end);

    printf("\nRunning BFS and DFS...\n");

    int bfsFound = BFS(&g, start, end,
                       bfsParent, &bfsVisited);

    int dfsFound = DFS(&g, start, end,
                       dfsMarked, dfsParent, &dfsVisited);

    displayResult("BFS", bfsFound, bfsParent,
                  start, end, bfsVisited);

    displayResult("DFS", dfsFound, dfsParent,
                  start, end, dfsVisited);

    printf("\n========== COMPARISON ==========\n");

    printf("\nBFS Path Found: %s",
           bfsFound ? "Yes" : "No");

    printf("\nDFS Path Found: %s",
           dfsFound ? "Yes" : "No");

    printf("\nBFS Visited Cells: %d", bfsVisited);

    printf("\nDFS Visited Cells: %d", dfsVisited);

    if (bfsFound) {

        int length = 0;
        int current = end;

        while (current != start && current != -1) {

            current = bfsParent[current];
            length++;
        }

        printf("\nBFS Path Length: %d", length);
    }

    if (dfsFound) {

        int length = 0;
        int current = end;

        while (current != start && current != -1) {

            current = dfsParent[current];
            length++;
        }

        printf("\nDFS Path Length: %d", length);
    }

    printf("\n\nBFS guarantees the shortest path.");

    printf("\nDFS finds a valid path but does not guarantee the shortest path.\n");
}

// ==================================================
// MAIN FUNCTION
// ==================================================

int main(void) {

    int choice;

    // Load default maze
    loadMaze(1);

    while (1) {

        printf("\n\n");
        printf("========================================\n");
        printf("        MAZE PATH FINDING SYSTEM\n");
        printf("========================================\n");

        printf("1. Display Maze\n");
        printf("2. Find Shortest Path using BFS\n");
        printf("3. Find Path using DFS\n");
        printf("4. Compare BFS and DFS\n");
        printf("5. Load Predefined / Custom Maze\n");
        printf("6. Exit\n");

        printf("========================================\n");

        choice = readNumber("Enter your choice (1-6): ", 1, 6);

        if (choice == -1) {

            printf("\nInvalid input! Please enter a number from 1 to 6.\n");

            continue;
        }

        switch (choice) {

            case 1:

                displayMaze();
                break;

            case 2:

                runBFS();
                break;

            case 3:

                runDFS();
                break;

            case 4:

                compareAlgorithms();
                break;

            case 5: {

                int loadChoice;

                printf("\n========== LOAD MAZE ==========\n");

                printf("1. Predefined Maze 1\n");
                printf("2. Predefined Maze 2\n");
                printf("3. Enter Custom Maze\n");

                loadChoice = readNumber(
                    "Enter your choice (1-3): ", 1, 3
                );

                if (loadChoice == -1) {

                    printf("\nInvalid choice!\n");
                }
                else if (loadChoice == 1 || loadChoice == 2) {

                    loadMaze(loadChoice);
                }
                else {

                    enterCustomMaze();
                }

                break;
            }

            case 6:

                printf("\nThank you for using Maze Path Finding System!\n");

                printf("Program terminated successfully.\n");

                return 0;
        }
    }

    return 0;
}
