# Graph Algorithms Library(C++)
A modular C++ graph algorithms library supporting undirected, directed, weighted undirected and weighted directed graphs.
The library provides a reusable implementation of common graph operations and algorithms, with an emphasis on Object-Oriented Design, and efficient graph processing.

## Features
- Four graph representations:
    - Unweighted Undirected graph
    - Unweighted Directed graph
    - Weighted Undirected Graph
    - Weighted Directed Graph
- Dynamic Vertex and edge insertion.
- Degree tracking for undirected and directed graphs.
- Breadth-First Search (BFS).
- Depth-First Search (DFS).
- Connected Components.
- Bipartite Graph Detection.
- Topological Sorting using Kahn's Algorithm.
- `Dijkstra`'s Shortest Path Algorithm.
- Bellman-Ford Shortest Path Algorithm.
- Minimum Spanning Tree using Prim's Algorithm.
- Input Validation and exception handling.
- CMake-based build system and automated tests.

## Class Architecture
The library follows an object-oriented design with a common base and four specialized graph classes.
```mermaid
classDiagram
    graphBase <|-- graph
    graphBase <|-- directedGraph
    graphBase <|-- weightedGraph
    graphBase <|-- WeightedDirected
```
Each specialized class inherits common graph functionality from `graphBase` while implementing its own edge insertion logic and degree tracking.
### Graph Classes

| Class | Description |
| :--- | :--- |
| `graphBase` | Provides common graph operations and algorithm implementations. |
| `graph` | Represents an undirected, unweighted graph. |
| `directedGraph` | Represents a directed, unweighted graph. |
| `weightedGraph` | Represents an undirected, weighted graph. |
| `WeightedDirected` | Represents a directed, weighted graph. |

## Project Structure
```text
graph-library/
|
|--include/         # Public Header Files
|--src/             # Library Implementation files
|--tests/           # Algorithms and graph Operation tests
|--examples/        # Usage examples
|--CmakeLists.txt   # Build Configuration
|--README.md        # Project Documentation
```
## Build Instructions
#### Prerequisites
- C++17 compatible Compiler (GCC, Clang or MSVC)
- CMake 3.16 or later

#### Clone the Repository
```text
    git clone https://github.com/ritheshbommireddy/graph-library.git
    cd graph-library
```

#### Configure the Project
```text
    cmake -S . -B build
```

#### Build
```text
    cmake --build build
```

#### Run Tests
```text
    ctest --test-dir build --output-on-failure
```

## Usage Example
The following example demonstrates creating an undirected graph and performing BFS and DFS traversals

```text
    #include "graph.h"
    #include <iostream>
    #include <vector>

    int main(){
        graph g;
        int v1 = g.addVertex();
        int v2 = g.addVertex();
        int v3 = g.addVertex();

        g.addEdge(v1,v2);
        g.addEdge(v1,v3);

        BFSResult bfsOrder = g.BFS(1);
        std::vector<int> dfsOrder = g.DFS(1);

        std::cout << "BFS: ";
        for(int v : bfsOrder.order)
            std::cout<<v<<" ";

        std::cout<<"\nDFS: ";
        for(int v : dfsOrder)
            std::cout<<v << " ";
    }
```

## Design Decisions and Constraints
- **Vertex Numbering:** Vertices are assigned integer IDs starting from 1. Vertex IDs are generated automatically when addVertex() is called.
- **Explicit Vertex Creation:** Both endpoints of an edge must already exist. Adding an edge does not implicitly create vertices.
- **Self-Loops:** Self-loops are not allowed.
- **Duplicate Edges:** Duplicate edges are not allowed. For undirected graphs, inserting an edge in reverse order is also treated as a duplicate. For directed graphs, reverse-direction edges are treated as distinct edges.
- **Edge Weights:** Weighted graphs support positive, zero, and negative edge weights. Use Bellman-Ford when negative edge weights are present; it also detects reachable negative-weight cycles.
- **Minimum Spanning Tree:** Prim's algorithm is available for weighted undirected graphs and requires the graph to be connected.
- **Topological Sorting:** Topological sorting is available for directed graphs. It throws an exception if the graph contains a cycle. 

### Dijkstra's Shortest Path Algorithm
- Computes the shortest-path distance from a specified source vertex to all other vertices.
- Uses an adjacency list and a max-heap implementation with negated distances for efficient vertex selection.
- Supports both weighted and unweighted graphs (unweighted edges are treated as having weight 1).
- Requires all edge weights to be non-negative. Throws `std::invalid_argument` if the graph contains negative edge weights.
- Supports disconnected graphs. Unreachable vertices retain LLONG_MAX as their distance.
- Returns a `std::vector<long long>` containing the shortest-path distances. Index 0 is unused due to 1-based indexing.
- Throws `std::invalid_argument` if the source vertex is invalid.
- Throws `std::overflow_error` if a candidate path distance exceeds the `long long` range.
- Does not modify the original graph.

### Bellman-Ford Shortest Path Algorithm
- Computes the shortest-path distances from a specified source vertex to all other vertices.
- Supports positive, zero, and negative edge weights.
- Uses an adjacency list to relax all edges for at most (`V - 1`) iterations.
- Implements early termination when no distance is updated during an iteration.
- Detects reachable negative-weight cycles and throws `std::invalid_argument`.
- Supports disconnected graphs. Unreachable vertices retain `LLONG_MAX` as their distance.
- Includes overflow and underflow protection for distance calculations.
- Returns a `std::vector<long long>` containing the shortest-path distances. Index 0 is unused due to 1-based indexing.
- Throws `std::invalid_argument` if the source vertex is invalid.
- Does not modify the original graph.

## Error Handling
The library uses standard C++ exceptions to handle invalid inputs and unsupported operations.

| Exception | Condition |
| :--- | :--- |
| `std::out_of_range` | An invalid vertex ID is supplied to BFS, DFS, or edge insertion operations. |
| `std::invalid_argument` | Invalid source vertices in shortest-path algorithms, self-loops, duplicate edges, negative edge weights in Dijkstra, unsupported operations, disconnected graphs in Prim's algorithm, or reachable negative-weight cycles in Bellman-Ford. |
| `std::overflow_error` | A candidate path distance in Dijkstra's algorithm exceeds the `long long` range. |

## Algorithm Complexity
Let
- `V` = Number of Vertices
- `E` = Number of edges

| Algorithm | Time Complexity |
| :--- | :--- |
| `BFS` | $O(V + E)$ |
| `DFS` | $O(V + E)$ |
| `Connected Components` | $O(V + E)$ |
| `Bipartite Detection` | $O(V + E)$ |
| `Topological Sort(Kahn's)` | $O((V + E)\ `logV`)$ |
| `Dijkstra's Algorithm`    | $O((V + E)\ `logV`)$ |
| `Bellman-Ford Algorithm`   | $O(VE)$   |
| `Prim's Algorithm`   | $O(E\ `logE`)$   |

## Author

**Rithesh Reddy Bommireddy**  
B.Tech, Electronics and Electrical Communication Engineering  
Indian Institute of Technology Kharagpur