cmake_minimum_required(VERSION 3.16)

project(GraphAlgorithmsLibrary
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compile the files below
add_library(GraphLibrary
    src/graphBase.cpp
    src/graph.cpp
    src/directedGraph.cpp
    src/weightedDirectedGraph.cpp
    src/weightedGraph.cpp
)

target_include_directories(GraphLibrary
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

enable_testing()

set(TEST_NAMES
    bfs
    dfs
    bipartite 
    bellman_ford
    prim 
    topological_sort
    graph 
    directedGraph 
    weightedGraph
    weightedDirected 
    graph_degree
    directed_degree
    connected_components
    dijkstra
)

foreach(name IN LISTS TEST_NAMES)
    add_executable(test_${name} tests/test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE GraphLibrary)
    add_test(NAME ${name}_Test COMMAND test_${name})
endforeach()

add_executable(basic_graph examples/basic_graph.cpp )
target_link_libraries(basic_graph PRIVATE GraphLibrary)

add_executable(directed_graph examples/directed_graph.cpp)
target_link_libraries(directed_graph PRIVATE GraphLibrary)

add_executable(weighted_graph examples/weighted_graph.cpp)
target_link_libraries(weighted_graph PRIVATE GraphLibrary)