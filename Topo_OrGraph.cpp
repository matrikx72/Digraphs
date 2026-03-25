#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <queue>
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

void topological_sort(const Graph& graph) {
    if (graph.num_vertices == 0) {
        std::cout << "Graph is empty." << std::endl;
        return;
    }

    std::vector<int> in_degree(graph.num_vertices, 0);
    for (int i = 0; i < graph.num_vertices; ++i) {
        for (int j = 0; j < graph.num_vertices; ++j) {
            if (graph.adj_matrix[i][j] == 1) {
                in_degree[j]++;
            }
        }
    }

    std::queue<int> q;
    for (int i = 0; i < graph.num_vertices; ++i) {
        if (in_degree[i] == 0) {
            q.push(i);
        }
    }

    std::vector<int> result;
    int count = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        result.push_back(u + 1);
        count++;

        for (int v = 0; v < graph.num_vertices; ++v) {
            if (graph.adj_matrix[u][v] == 1) {
                in_degree[v]--;
                if (in_degree[v] == 0) {
                    q.push(v);
                }
            }
        }
    }

    if (count != graph.num_vertices) {
        std::cerr << "Error: Graph contains a cycle. Topological sort is not possible." << std::endl;
    }
    else {
        std::cout << "Topological sort order:" << std::endl;
        for (size_t i = 0; i < result.size(); ++i) {
            std::cout << result[i] << (i == result.size() - 1 ? "" : " ");
        }
        std::cout << std::endl;
    }
}

int main() {
    std::string filename = "input.txt";

    Graph graph = read_graph_from_file(filename);

    if (graph.num_vertices > 0) {
        topological_sort(graph);
    }
    else {
        std::cerr << "Failed to read graph from file or graph is empty." << std::endl;
        return 1;
    }

    return 0;
}