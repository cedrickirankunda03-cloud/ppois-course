#include "sorting/SelectionSort.hpp"
#include "sorting/BucketSort.hpp"
#include "graph/UndirectedGraph.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

struct Student {
    std::string name;
    double score = 0.0;
};

template <typename Exception, typename Function>
void expectThrows(Function function) {
    bool thrown = false;

    try {
        function();
    } catch (const Exception&) {
        thrown = true;
    }

    assert(thrown);
}

void testSelectionSort() {
    std::vector<int> values{64, 25, 12, 22, 11};
    selectionSort(values.begin(), values.end());
    assert((values == std::vector<int>{11, 12, 22, 25, 64}));

    std::vector<int> empty;
    selectionSort(empty.begin(), empty.end());
    assert(empty.empty());

    std::vector<int> single{5};
    selectionSort(single.begin(), single.end());
    assert(single[0] == 5);

    std::vector<int> descending{5, 4, 3, 2, 1};
    selectionSort(descending.begin(), descending.end(),
                  std::greater<int>());
    assert(std::is_sorted(descending.begin(), descending.end(),
                          std::greater<int>()));
}

void testBucketSort() {
    std::vector<int> values{42, -5, 17, 0, 9, 42};
    bucketSort(values.begin(), values.end());
    assert((values == std::vector<int>{-5, 0, 9, 17, 42, 42}));

    std::vector<double> decimals{4.5, 1.2, 3.8, 0.5, 2.1};
    bucketSort(decimals.begin(), decimals.end());
    assert(std::is_sorted(decimals.begin(), decimals.end()));

    std::vector<int> empty;
    bucketSort(empty.begin(), empty.end());
    assert(empty.empty());

    std::vector<int> equal{7, 7, 7, 7};
    bucketSort(equal.begin(), equal.end());
    assert((equal == std::vector<int>{7, 7, 7, 7}));

    std::vector<int> one{10};
    bucketSort(one.begin(), one.end());
    assert(one[0] == 10);

    std::vector<Student> students{
        {"Alice", 85.5},
        {"Bob", 72.0},
        {"Charlie", 91.0}
    };

    bucketSort(students.begin(), students.end(), 5,
        [](const Student& student) {
            return student.score;
        });

    assert(students[0].name == "Bob");
    assert(students[1].name == "Alice");
    assert(students[2].name == "Charlie");

    std::vector<int> invalidBucket{3, 1, 2};
    expectThrows<std::invalid_argument>([&]() {
        bucketSort(invalidBucket.begin(), invalidBucket.end(), 0);
    });

    std::vector<double> nonFinite{
        1.0, std::numeric_limits<double>::infinity()
    };

    expectThrows<std::invalid_argument>([&]() {
        bucketSort(nonFinite.begin(), nonFinite.end());
    });
}

void testGraphConstructionAndBasicOperations() {
    UndirectedGraph<std::string> graph;

    assert(graph.empty());
    assert(graph.vertexCount() == 0);
    assert(graph.edgeCount() == 0);

    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addVertex("A");

    assert(!graph.empty());
    assert(graph.vertexCount() == 3);
    assert(graph.containsVertex("A"));
    assert(!graph.containsVertex("Z"));

    graph.addEdge("A", "B");
    graph.addEdge("A", "C");
    graph.addEdge("A", "B");

    assert(graph.edgeCount() == 2);
    assert(graph.hasEdge("A", "B"));
    assert(graph.hasEdge("B", "A"));
    assert(!graph.hasEdge("B", "C"));

    assert(graph.degree("A") == 2);
    assert(graph.degree("B") == 1);
    assert(graph.degree(UndirectedGraph<std::string>::Edge{"A", "B"}) == 2);

    expectThrows<std::invalid_argument>([&]() {
        graph.degree("Z");
    });

    expectThrows<std::invalid_argument>([&]() {
        graph.degree(std::make_pair(std::string("A"), std::string("Z")));
    });

    expectThrows<std::invalid_argument>([&]() {
        graph.addEdge("A", "Z");
    });

    expectThrows<std::invalid_argument>([&]() {
        graph.removeEdge("A", "Z");
    });

    expectThrows<std::invalid_argument>([&]() {
        graph.removeVertex("Z");
    });

    expectThrows<std::invalid_argument>([&]() {
        graph.adjacentVertices("Z");
    });
}

void testGraphCollectionsAndFormatting() {
    UndirectedGraph<std::string> graph;

    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B");
    graph.addEdge("A", "C");

    const auto neighbors = graph.adjacentVertices("A");
    assert(neighbors.size() == 2);
    assert(neighbors[0] == "B");
    assert(neighbors[1] == "C");

    const auto incident = graph.incidentEdges("A");
    assert(incident.size() == 2);
    assert(incident[0] == std::make_pair(std::string("A"), std::string("B")));

    const auto allEdges = graph.edges();
    assert(allEdges.size() == 2);

    assert(graph.toString() ==
           "A: B, C\n"
           "B: A\n"
           "C: A\n");

    graph.removeEdgeAt(0);
    assert(graph.edgeCount() == 1);

    expectThrows<std::out_of_range>([&]() {
        graph.removeEdgeAt(10);
    });
}

void testVertexIterators() {
    UndirectedGraph<std::string> graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");

    auto it = graph.begin();
    assert(*it == "A");

    auto old = it++;
    assert(*old == "A");
    assert(*it == "B");

    --it;
    assert(*it == "A");

    auto post = it++;
    assert(*post == "A");
    assert(*it == "B");

    auto last = graph.end();
    --last;
    assert(*last == "C");

    std::vector<std::string> forward;
    for (auto vertex = graph.begin(); vertex != graph.end(); ++vertex) {
        forward.push_back(*vertex);
    }
    assert((forward == std::vector<std::string>{"A", "B", "C"}));

    std::vector<std::string> reverse;
    for (auto vertex = graph.rbegin(); vertex != graph.rend(); ++vertex) {
        reverse.push_back(*vertex);
    }
    assert((reverse == std::vector<std::string>{"C", "B", "A"}));

    const auto& readOnly = graph;

    auto constIt = readOnly.cbegin();
    assert(*constIt == "A");
    assert(constIt == graph.begin());

    std::vector<std::string> constForward;
    for (auto vertex = readOnly.cbegin();
         vertex != readOnly.cend(); ++vertex) {
        constForward.push_back(*vertex);
    }
    assert((constForward == std::vector<std::string>{"A", "B", "C"}));

    std::vector<std::string> constReverse;
    for (auto vertex = readOnly.crbegin();
         vertex != readOnly.crend(); ++vertex) {
        constReverse.push_back(*vertex);
    }
    assert((constReverse == std::vector<std::string>{"C", "B", "A"}));

    std::vector<std::string> constReverseAlias;
    for (auto vertex = readOnly.rbegin();
         vertex != readOnly.rend(); ++vertex) {
        constReverseAlias.push_back(*vertex);
    }
    assert((constReverseAlias == std::vector<std::string>{"C", "B", "A"}));
}

void testGraphRemovalAndCopy() {
    UndirectedGraph<std::string> graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B");
    graph.addEdge("B", "C");

    UndirectedGraph<std::string> copied(graph);
    assert(copied == graph);

    UndirectedGraph<std::string> assigned;
    assigned = graph;
    assert(assigned == graph);

    graph.removeEdge("A", "B");
    assert(!graph.hasEdge("A", "B"));
    assert(graph.edgeCount() == 1);

    auto position = graph.begin();
    ++position;
    auto next = graph.removeVertex(position);

    assert(graph.vertexCount() == 2);
    assert(!graph.containsVertex("B"));
    assert(next != graph.end());
    assert(*next == "C");

    auto invalid = graph.end();
    expectThrows<std::invalid_argument>([&]() {
        graph.removeVertex(invalid);
    });

    graph.clear();
    assert(graph.empty());
    assert(graph.vertexCount() == 0);
    assert(graph.edgeCount() == 0);
}

void testGraphComparisons() {
    UndirectedGraph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);

    UndirectedGraph<int> same;
    same.addVertex(1);
    same.addVertex(2);
    same.addEdge(1, 2);

    UndirectedGraph<int> different;
    different.addVertex(1);
    different.addVertex(3);

    assert(first == same);
    assert(!(first != same));
    assert(first != different);

    assert(first < different || different < first);
    assert((first <= same));
    assert((first >= same));

    if (first < different) {
        assert(first <= different);
        assert(different > first);
        assert(different >= first);
    } else {
        assert(different <= first);
        assert(first > different);
        assert(first >= different);
    }
}

void testGraphCollectionIterators() {
    UndirectedGraph<std::string> graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B");
    graph.addEdge("A", "C");
    graph.addEdge("B", "C");

    std::cerr << "CHECK: Edge iterators" << std::endl;
    // Edge iterators
    std::vector<UndirectedGraph<std::string>::Edge> edges;
    for (auto it = graph.edgesBegin(); it != graph.edgesEnd(); ++it) {
        edges.push_back(*it);
    }
    assert(edges.size() == 3);

    auto lastEdge = graph.edgesEnd();
    --lastEdge;
    assert(lastEdge->first == "B");

    std::vector<UndirectedGraph<std::string>::Edge> reverseEdges;
    for (auto it = graph.edgesRBegin(); it != graph.edgesREnd(); ++it) {
        reverseEdges.push_back(*it);
    }
    assert(reverseEdges.size() == 3);
    assert(reverseEdges.front().first == "B");

    const auto& readOnly = graph;
    auto constEdge = readOnly.cEdgesBegin();
    assert(constEdge != readOnly.cEdgesEnd());

    std::cerr << "CHECK: Adjacent vertex iterators" << std::endl;
    // Adjacent vertex iterators
    std::vector<std::string> adjacent;
    for (auto it = graph.adjacentBegin("A");
         it != graph.adjacentEnd("A"); ++it) {
        adjacent.push_back(*it);
    }
    assert((adjacent == std::vector<std::string>{"B", "C"}));

    std::vector<std::string> reverseAdjacent;
    for (auto it = graph.adjacentRBegin("A");
         it != graph.adjacentREnd("A"); ++it) {
        reverseAdjacent.push_back(*it);
    }
    assert((reverseAdjacent == std::vector<std::string>{"C", "B"}));

    auto constAdjacent = readOnly.cAdjacentBegin("A");
    assert(*constAdjacent == "B");

    std::cerr << "CHECK: Incident edge iterators" << std::endl;
    // Incident edge iterators
    std::vector<UndirectedGraph<std::string>::Edge> incident;
    for (auto it = graph.incidentBegin("A");
         it != graph.incidentEnd("A"); ++it) {
        incident.push_back(*it);
    }
    assert(incident.size() == 2);

    std::vector<UndirectedGraph<std::string>::Edge> reverseIncident;
    for (auto it = graph.incidentRBegin("A");
         it != graph.incidentREnd("A"); ++it) {
        reverseIncident.push_back(*it);
    }
    assert(reverseIncident.size() == 2);
    assert(reverseIncident.front().second == "C");

    auto constIncident = readOnly.cIncidentBegin("A");
    assert(constIncident != readOnly.cIncidentEnd("A"));

    std::cerr << "CHECK: Remove an edge using its iterator" << std::endl;
    // Remove an edge using its iterator
    auto edgeToRemove = graph.edgesBegin();
    graph.removeEdge(edgeToRemove);
    assert(graph.edgeCount() == 2);

    std::cerr << "CHECK: Reject an iterator belonging to another graph" << std::endl;
    // Reject an iterator belonging to another graph
    UndirectedGraph<std::string> other;
    other.addVertex("X");
    other.addVertex("Y");
    other.addEdge("X", "Y");

    expectThrows<std::invalid_argument>(
        [&]() {
            graph.removeEdge(other.edgesBegin());
        }
    );
}
int main() {
    // cppcheck-suppress throwInEntryPoint
    std::cerr << "RUNNING: testSelectionSort" << std::endl;
    testSelectionSort();
    std::cerr << "RUNNING: testBucketSort" << std::endl;
    testBucketSort();
    std::cerr << "RUNNING: testGraphConstructionAndBasicOperations" << std::endl;
    testGraphConstructionAndBasicOperations();
    std::cerr << "RUNNING: testGraphCollectionsAndFormatting" << std::endl;
    testGraphCollectionsAndFormatting();
    std::cerr << "RUNNING: testVertexIterators" << std::endl;
    testVertexIterators();
    std::cerr << "RUNNING: testGraphCollectionIterators" << std::endl;
    testGraphCollectionIterators();
    std::cerr << "RUNNING: testGraphRemovalAndCopy" << std::endl;
    testGraphRemovalAndCopy();
    std::cerr << "RUNNING: testGraphComparisons" << std::endl;
    testGraphComparisons();

    std::cout << "All Lab 4 tests passed successfully!\n";
    return 0;
}









