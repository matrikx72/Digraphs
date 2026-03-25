#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>

struct Graph {
    int num_vertices;
    std::vector<std::vector<int>> adj_matrix;
};

Graph read_graph_from_file(const std::string& filename) {
    Graph graph;
    std::ifstream infile(filename);

    if (!infile.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return graph;
    }

    infile >> graph.num_vertices;

    graph.adj_matrix.resize(graph.num_vertices, std::vector<int>(graph.num_vertices));
    for (int i = 0; i < graph.num_vertices; ++i) {
        for (int j = 0; j < graph.num_vertices; ++j) {
            infile >> graph.adj_matrix[i][j];
        }
    }

    infile.close();
    return graph;
}

void print_graph(const Graph& graph) {
    if (graph.num_vertices == 0) {
        std::cout << "Graph is empty." << std::endl;
        return;
    }

    std::cout << "Directed graph representation:" << std::endl;
    for (int i = 0; i < graph.num_vertices; ++i) {
        std::cout << "Vertex " << (i + 1) << ": ";

        std::vector<int> neighbors;
        for (int j = 0; j < graph.num_vertices; ++j) {
            if (graph.adj_matrix[i][j] == 1) {
                neighbors.push_back(j + 1);
            }
        }

        if (neighbors.empty()) {
            std::cout << "no" << std::endl;
        }
        else {
            for (size_t k = 0; k < neighbors.size(); ++k) {
                std::cout << neighbors[k] << (k == neighbors.size() - 1 ? "" : " ");
            }
            std::cout << std::endl;
        }
    }
}

int main() {
    std::string filename = "input.txt";

    Graph graph = read_graph_from_file(filename);

    if (graph.num_vertices > 0) {
        print_graph(graph);
    }
    else {
        std::cerr << "Failed to read graph from file or graph is empty." << std::endl;
        return 1;
    }

    return 0;
}