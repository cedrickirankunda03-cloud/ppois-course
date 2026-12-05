
#include "sorting/SelectionSort.hpp"
#include "sorting/BucketSort.hpp"
#include "graph/UndirectedGraph.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <exception>
#include <fstream>
#include <sstream>
#include <cstdlib>

void demonstrateSelectionSort() {
    int count;

    std::cout << "How many numbers? ";
    std::cin >> count;

    if (!std::cin || count <= 0) {
        std::cout << "Invalid number of elements.\n";
        return;
    }

    std::vector<int> values(count);

    std::cout << "Enter " << count << " integers:\n";

    for (int& value : values) {
        std::cin >> value;
    }

    if (!std::cin) {
        std::cout << "Invalid input.\n";
        return;
    }

    selectionSort(values.begin(), values.end());

    std::cout << "Sorted result: ";

    for (int value : values) {
        std::cout << value << " ";
    }

    std::cout << '\n';
}

void demonstrateBucketSort() {
    int count;

    std::cout << "How many numbers? ";
    std::cin >> count;

    if (!std::cin || count <= 0) {
        std::cout << "Invalid number of elements.\n";
        return;
    }

    std::vector<double> values(count);

    std::cout << "Enter " << count << " decimal numbers:\n";

    for (double& value : values) {
        std::cin >> value;
    }

    if (!std::cin) {
        std::cout << "Invalid input.\n";
        return;
    }

    bucketSort(values.begin(), values.end());

    std::cout << "Sorted result: ";

    for (double value : values) {
        std::cout << value << " ";
    }

    std::cout << '\n';
}

void demonstrateGraph(UndirectedGraph<std::string>& graph) {
    int vertexCount;
    int edgeCount;

    std::cout << "Number of vertices: ";
    std::cin >> vertexCount;

    if (!std::cin || vertexCount <= 0) {
        std::cout << "Invalid vertex count.\n";
        return;
    }

    for (int i = 0; i < vertexCount; ++i) {
        std::string vertex;

        std::cout << "Enter vertex " << i + 1 << ": ";
        std::cin >> vertex;

        graph.addVertex(vertex);
    }

    std::cout << "Number of edges: ";
    std::cin >> edgeCount;

    if (!std::cin || edgeCount < 0) {
        std::cout << "Invalid edge count.\n";
        return;
    }

    for (int i = 0; i < edgeCount; ++i) {
        std::string first;
        std::string second;

        std::cout << "Enter edge " << i + 1
                  << " (two vertices): ";

        std::cin >> first >> second;

        try {
            graph.addEdge(first, second);
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }

    std::cout << "Graph created successfully.\n";
}

// Remove spaces around a vertex name.
std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";

    const std::size_t first =
        value.find_first_not_of(whitespace);

    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last =
        value.find_last_not_of(whitespace);

    return value.substr(first, last - first + 1);
}

// Write a safely quoted Graphviz label.
void writeQuoted(std::ofstream& file, const std::string& value) {
    file << '"';

    for (char character : value) {
        if (character == '"' || character == '\\') {
            file << '\\';
        }

        file << character;
    }

    file << '"';
}

// Generate and open the graph image.
bool generateGraphImage(
    const UndirectedGraph<std::string>& graph) {

    std::ofstream file("lab4_graph.dot");

    if (!file) {
        std::cout << "Could not create Graphviz file.\n";
        return false;
    }

    file << "graph G {\n";
    file << "  graph [overlap=false, splines=true];\n";
    file << "  node [shape=circle, style=filled, "
            "fillcolor=lightblue];\n";
    file << "  edge [color=darkgreen, penwidth=2];\n";

    std::istringstream input(graph.toString());
    std::string line;

    while (std::getline(input, line)) {
        const std::size_t colon = line.find(':');

        if (colon == std::string::npos) {
            continue;
        }

        std::string vertex = trim(line.substr(0, colon));

        if (vertex.empty()) {
            continue;
        }

        // Include every vertex, even isolated vertices.
        file << "  ";
        writeQuoted(file, vertex);
        file << ";\n";

        std::string neighborsText = line.substr(colon + 1);
        std::istringstream neighbors(neighborsText);
        std::string neighbor;

        while (std::getline(neighbors, neighbor, ',')) {
            neighbor = trim(neighbor);

            // Add each undirected edge only once.
            if (!neighbor.empty() && vertex < neighbor) {
                file << "  ";
                writeQuoted(file, vertex);
                file << " -- ";
                writeQuoted(file, neighbor);
                file << ";\n";
            }
        }
    }

    file << "}\n";
    file.close();

    const std::string command =
        "\"C:\\Program Files\\Graphviz\\bin\\dot.exe\" "
        "-Tpng lab4_graph.dot -o lab4_graph.png";

    if (std::system(command.c_str()) != 0) {
        std::cout << "Graphviz could not generate the image.\n";
        return false;
    }

    std::cout << "Graph image created: lab4_graph.png\n";

    // Open the PNG image in Windows.
    if (std::system("start \"\" \"lab4_graph.png\"") != 0) {
        std::cout << "Image created, but could not open automatically.\n";
    }

    return true;
}

int main() {
    UndirectedGraph<std::string> graph;
    int choice = -1;

    do {
        std::cout << "\n===== LAB 4: GENERIC PROGRAMMING =====\n";
        std::cout << "1. Selection Sort\n";
        std::cout << "2. Bucket Sort\n";
        std::cout << "3. Create Graph\n";
        std::cout << "4. Display Graph\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose an option: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Invalid input.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1:
                    demonstrateSelectionSort();
                    break;

                case 2:
                    demonstrateBucketSort();
                    break;

                case 3:
                    graph.clear();
                    demonstrateGraph(graph);
                    break;

                case 4:
                    if (graph.empty()) {
                        std::cout << "The graph is empty.\n";
                    } else {
                        std::cout << "\nGraph:\n";
                        std::cout << graph.toString();

                        std::cout << "Vertices: "
                                  << graph.vertexCount() << '\n';

                        std::cout << "Edges: "
                                  << graph.edgeCount() << '\n';

                        generateGraphImage(graph);
                    }
                    break;

                case 0:
                    std::cout << "Exiting Lab 4.\n";
                    break;

                default:
                    std::cout << "Invalid choice.\n";
                    break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }

    } while (choice != 0);

    return 0;
}
