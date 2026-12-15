# 🧩 Maze Path Finding System

A console-based Maze Path Finding System developed using **C Programming Language** and **Data Structures and Algorithms (DSA)**.

This project demonstrates Graph, Breadth-First Search (BFS), Depth-First Search (DFS), and Queue through a practical maze-solving application.

## 📌 Project Overview

The Maze Path Finding System is designed to find a path between a starting point and a destination inside a maze.

The maze is represented as a graph, where each accessible cell represents a vertex and connections between neighboring cells represent edges.

The project implements two graph traversal algorithms:

- **BFS:** Finds the shortest path.
- **DFS:** Explores possible paths using depth-first traversal.

The application runs entirely in the terminal without any graphical interface.

## 🎯 Project Objectives

- Understand graph representation and traversal.
- Implement BFS using a manually implemented queue.
- Implement DFS using recursion.
- Understand the FIFO principle of queues.
- Compare BFS and DFS.
- Apply DSA concepts to a real-world pathfinding problem.

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Development |
| GCC | Compilation |
| VS Code | Code Editor |
| Arrays | Maze and queue representation |
| Structures | Graph and queue implementation |
| Recursion | DFS implementation |

## 🧠 DSA Concepts Used

### 1. Graph

The maze is represented as an adjacency-list graph. Each accessible cell represents a vertex, and valid neighboring cells are connected through edges.

### 2. Breadth-First Search (BFS)

BFS explores neighboring cells level by level. It uses a queue and guarantees the shortest path in an unweighted graph.

### 3. Depth-First Search (DFS)

DFS explores one direction as deeply as possible before backtracking. It uses recursion and finds a valid path if one exists.

### 4. Queue

A queue follows the FIFO (First In, First Out) principle. It is implemented manually using an array and is used in BFS.

## ✨ Features

- Console-based maze representation.
- Two predefined maze options.
- Custom maze input.
- Graph construction.
- BFS shortest-path finding.
- DFS pathfinding.
- Manual queue implementation.
- Final path display using `*`.
- Visited-cell counting.
- Path-length calculation.
- BFS and DFS comparison.
- Invalid input handling.
- Unreachable destination handling.

## 🔣 Maze Symbols

| Symbol | Meaning |
|---|---|
| S | Starting Point |
| E | Destination |
| # | Wall |
| . | Empty Path |
| * | Final Discovered Path |

## 📂 Project Structure

```text
Maze-Path-Finding-System/
│
├── main.c
├── README.md
└── .gitignore
```

## 💻 Requirements

- GCC Compiler
- Visual Studio Code (recommended)
- Windows / Linux / macOS

## 🚀 How to Run

### Step 1: Clone Repository

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
```

### Step 2: Open Project Folder

```bash
cd Maze-Path-Finding-System
```

### Step 3: Compile the Program

```bash
gcc main.c -o maze
```

### Step 4: Run the Program

Windows:

```bash
.\maze.exe
```

Linux/macOS:

```bash
./maze
```

## 📋 Main Menu

```text
========================================
        MAZE PATH FINDING SYSTEM
========================================
1. Display Maze
2. Find Shortest Path using BFS
3. Find Path using DFS
4. Compare BFS and DFS
5. Load Predefined / Custom Maze
6. Exit
========================================
```

## 📊 Algorithm Complexity

Let V represent accessible cells and E represent valid connections.

| Algorithm | Time Complexity | Space Complexity |
|---|---|---|
| BFS | O(V + E) | O(V) |
| DFS | O(V + E) | O(V) |

## 🔍 BFS vs DFS

| BFS | DFS |
|---|---|
| Uses Queue | Uses Recursion |
| Explores level by level | Explores deeply |
| Finds shortest path in an unweighted graph | Does not guarantee shortest path |
| Follows FIFO | Uses function call stack |

## ⚠️ Limitations

- Maximum maze dimensions are 20 × 20.
- Only four-directional movement is supported.
- Diagonal movement is not supported.
- The application uses a console interface.
- DFS uses recursion.

## 🔮 Future Enhancements

- Implement Dijkstra's algorithm.
- Implement A* pathfinding.
- Add automatic maze generation.
- Support larger maze dimensions.
- Add diagonal movement.

## 👨‍💻 Author

**Name:** Your Name

**Course:** B.Tech

**Branch:** Your Branch

**College:** Your College Name

## 📜 License

This project is developed for educational and academic purposes.
