#include "graph/UndirectedGraph.hpp"
#include <iostream>
#include <string>

int main() {
    UndirectedGraph<std::string> graph;

    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");

    std::cout << "Forward: ";
    for (auto it = graph.begin(); it != graph.end(); ++it)
        std::cout << *it << " ";

    std::cout << "\nReverse: ";
    for (auto it = graph.rbegin(); it != graph.rend(); ++it)
        std::cout << *it << " ";

    const auto& readOnlyGraph = graph;
    std::cout << "\nConst: ";
    for (auto it = readOnlyGraph.cbegin();
         it != readOnlyGraph.cend(); ++it)
        std::cout << *it << " ";

    std::cout << '\n';
}
