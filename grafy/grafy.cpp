#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;
using graph = vector<vector<int>>;

graph generate_predecessors(graph& adjacency_list) {
    int vertices = adjacency_list.size() - 1;
    
    graph predecessors(vertices + 1);

    for (int i = 1; i <= vertices; i++) {
        for (int v : adjacency_list[i]) {
            predecessors[v].push_back(i);
        }
    }
    return predecessors;
}
graph generate_non_incident_list(graph& adjacency_matrix) {
    int vertices = adjacency_matrix.size() - 1;
    graph non_incident(vertices + 1);

    for (int i = 1; i <= vertices; i++) {
        for (int j = 1; j <= vertices; j++) {
            if (i == j) continue;

            if (adjacency_matrix[i][j] == 0 && adjacency_matrix[j][i] == 0) {
                non_incident[i].push_back(j);
            }
        }
    }
    return non_incident;
}

graph generate_adjacency_matrix(graph& adjacency_list) {

    int vertices = adjacency_list.size() - 1;

    graph adj_matrix(vertices + 1, vector<int>(vertices + 1, 0));

    for (int i = 1; i <= vertices; i++) {
        for (int neighbor : adjacency_list[i]) {
            adj_matrix[i][neighbor] = 1;
            adj_matrix[neighbor][i] = -1;
        }
    }
    for (int i = 1; i <= vertices; i++) {
        cout << endl;
        for (int j = 1; j <= vertices; j++) {
            cout << adj_matrix[i][j] << " ";
        }
    }
    cout << endl;
    cout<< "---------------------------------------------" << endl;

    return adj_matrix;
}

graph  generate_graph_matrix(graph& adjacency_list) {
    int vertices = adjacency_list.size() - 1;
    
    graph succesor_list = adjacency_list;
    graph predecessors_list = generate_predecessors(succesor_list);
    graph adjacency_matrix = generate_adjacency_matrix(succesor_list);
    graph non_incident_list = generate_non_incident_list(adjacency_matrix);

    graph graph_matrix(vertices + 5, vector<int>(vertices + 5, 0));
    
    for (int i = 0; i < succesor_list.size(); i++) {
        cout << endl;
        for (int j = 0; j < succesor_list[i].size(); j++) {
            cout << succesor_list[i][j]<< " ";
        }
    }
    

 

    return graph_matrix;
}




graph data_handling(string file_name) {
    ifstream file(file_name);

    if (!file.is_open()) {
        cerr << "Error: The file couldn't be opened " <<
            file_name<<endl;
        return {};
    }
    int V, E;
    if (!(file >> V >> E)) {
        cerr << "Error: The file is empty or has a wrong format" << endl;
        return {};
    }
    graph graph(V + 1);

    int u, v;
    for (int i = 0; i < E; i++) {
        file >> u >> v;
        graph[u].push_back(v);
    }
    file.close();

    cout << "The loaded graph has " << V << "vertices and"
        << E << "edges" << endl;
    cout << "Lista sasiedztwa" << endl;

    for (int i = 1; i <= V; i++) {
        cout << "Vertex " << i << " points to -> ";
        if (graph[i].empty()) {
            cout << "empty";
        }
        else {
            for (size_t j = 0; j < graph[i].size(); j++) {
                int neighbour = graph[i][j];
                cout << neighbour << " ";
            }
        }
        cout << endl;
    }

    return graph;
}

int main()
{
    graph adjancency_list = data_handling("grafy.txt");
    
    generate_graph_matrix(adjancency_list);
}

