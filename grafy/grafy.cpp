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
            cout << adj_matrix[i][j] << " \t";
        }
    }
    cout << endl;
    cout<< "---------------------------------------------" << endl;

    return adj_matrix;
}

graph generate_cycles_list(graph& adjacency_matrix) {
    int vertices = adjacency_matrix.size() - 1;
    graph cycle_list(vertices + 1);
    

    for (int i = 1; i <= vertices; i++) {
        for (int j = 1; j <= vertices; j++) {
            if (adjacency_matrix[i][j] == 1 && adjacency_matrix[j][i] == 1) {
                cycle_list[i].push_back(j);
            }
        }
    }
    return cycle_list;
}

graph  generate_graph_matrix(graph& adjacency_list) {
    int vertices = adjacency_list.size() - 1;
    
    graph succesor_list = adjacency_list;
    graph predecessors_list = generate_predecessors(succesor_list);
    graph adjacency_matrix = generate_adjacency_matrix(succesor_list);
    graph non_incident_list = generate_non_incident_list(adjacency_matrix);
    graph cycle_list = generate_cycles_list(adjacency_matrix);

    graph graph_matrix(vertices + 1, vector<int>(vertices + 5, 0));
    
    //wypelnianie succesor

    for (int i = 1; i <= vertices; i++) {
        if (succesor_list.empty()) {
            graph_matrix[i][vertices + 1] = 0;
        }
        else {
            graph_matrix[i][vertices + 1] = succesor_list[i][0];
            for (size_t j = 0; j < succesor_list[i].size(); j++) {
                int current = succesor_list[i][j];

                int next_val = (j + 1 < succesor_list[i].size()) ? succesor_list[i][j + 1] : current;
                graph_matrix[i][current] = next_val;
            }
        }
        if (predecessors_list[i].empty()) {
            graph_matrix[i][vertices + 2] = 0;
        }
        else {
            graph_matrix[i][vertices + 2] = predecessors_list[i][0];
            for (size_t k = 0; k < predecessors_list[i].size(); k++) {
                int current = predecessors_list[i][k];
                int next_val = (k + 1 < predecessors_list[i].size()) ? predecessors_list[i][k + 1] : current;

                graph_matrix[i][current] = next_val + vertices;
            }
        }
        if (non_incident_list[i].empty()) {
            graph_matrix[i][vertices + 3] = 0;
        }
        else {
            graph_matrix[i][vertices + 3] = non_incident_list[i][0];
            for (size_t k = 0; k < non_incident_list[i].size(); k++) {
                int current = non_incident_list[i][k];
                int next_val = (k + 1 < non_incident_list[i].size()) ? non_incident_list[i][k + 1] : current;

                graph_matrix[i][current] = -next_val;
            }
        }
        if (cycle_list[i].empty()) {
            graph_matrix[i][vertices + 4] = 0;
        }
        else {
            graph_matrix[i][vertices + 4] = cycle_list[i][0];
            for (size_t k = 0; k < cycle_list[i].size(); k++) {
                int current = cycle_list[i][k];
                int next_val = (k + 1 < cycle_list[i].size()) ? cycle_list[i][k + 1] : current;

                graph_matrix[i][current] = next_val + (2 * vertices);
            }
        }


    }

    for (int i = 1; i <= vertices; i++) {
        cout << endl;
        for (int j = 1; j <= vertices + 4; j++) {
            cout << graph_matrix[i][j] << " \t ";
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

