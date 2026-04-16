#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <queue>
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
        if (succesor_list[i].empty()) {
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


    
    
    cout << endl;
    cout << "-------------------------------------------------------------------" << endl;

    return graph_matrix;
}


bool dfs_adj_matrix(int u, graph& adj_matrix, vector<int>& state, vector<int>& result) {
    // 0 - Nieodwiedzony, 1- w trakcie odwiedzania, 2- odwiedzony
    state[u] = 1;
    int V = adj_matrix.size() -1;

    for (int v = 1; v <= V; v++) {
        if (adj_matrix[u][v] == 1) {
            if (state[v] == 1) {
                return false; //sprawdzanie cyklu
            }
            if (state[v] == 0) {
                if (!dfs_adj_matrix(v, adj_matrix, state, result)) {
                    return false; 
                }
            }
        }
    }
    state[u] = 2;
    result.push_back(u);
    return true;
}

vector<int> topological_sort_adj(graph& adj_matrix) {
    int V = adj_matrix.size() - 1;
    vector<int> state(V + 1, 0);
    vector<int> result;

    for (int i = 1; i <= V; i++) {
        if (state[i] == 0) {
            if (!dfs_adj_matrix(i, adj_matrix, state, result)) {
                cerr << "Error: The Graph has a cycle";
                return {};
            }
        }
    }
    reverse(result.begin(), result.end());
    cout << "DFS Topological Sort (adj matrix)" << endl;
    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << "\t";
    }
    cout << endl;
    return result;

}


bool dfs_graph_matrix(int u, graph& graph_matrix, vector<int>& state, vector<int>& result) {
    state[u] = 1;
    int V = graph_matrix.size() - 1;
    int current_neighbor = graph_matrix[u][V + 1];

    if (current_neighbor != 0) {
        while (true) {
            int v = current_neighbor;

            if (state[v] == 1) {
                return false; //znaleziono cykl
            }
            if (state[v] == 0) {
                if (!dfs_graph_matrix(v, graph_matrix, state, result)) {
                    return false;
                }
            }
            int next_neighbor = graph_matrix[u][v];
            if (next_neighbor == v) {
                break;
            }
            current_neighbor = next_neighbor;
        }

    }
    state[u] = 2;
    result.push_back(u);
    return true;

}

vector<int> topological_sort_graph_matrix(graph& graph_matrix) {
    int V = graph_matrix.size()-1;
    vector<int> state(V + 1, 0);
    vector<int> result;

    for (int i = 1; i <= V; i++) {
        if (state[i] == 0) {
            if (!dfs_graph_matrix(i, graph_matrix, state, result)) {
                cerr << "Error: The Graph has a cycle";
                return {};
            }
        }
    }
    reverse(result.begin(), result.end());
    cout << "DFS Topological Sort (graph matrix)" << endl;
    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << "\t";
    }
    cout << endl;
    return result;
}

vector<int> kahn_sort_adj_matrix(graph& adj_matrix) {
    int V = adj_matrix.size() - 1;
    vector<int> indegree(V + 1, 0);
    vector<int> result;

    for (int i =1; i <= V; i++) {
        for (int j = 1; j <= V; j++) {
            if (adj_matrix[i][j] == 1) {
                indegree[j]++;
            }
        }
    }
    queue<int> q;
    for (int i = 1; i <= V; i++) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result.push_back(u);
        //szukanie nastepnikow i obnizanie poziomow
        for (int v = 1; v <= V; v++) {
            if (adj_matrix[u][v]==1) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }
    }
    if (result.size() != V) {
        cerr << "The Graph has a cycle (Khan algorithm, adj matrix)";
        return {};
    }

    cout << "Kahn Topological Sort (Adj Matrix) "<<endl;
    for (int v : result) cout << v << "\t";
    cout << endl;
    
    return result;
    

}

vector<int> kahn_sort_graph_matrix(graph& graph_matrix) {
    int V = graph_matrix.size() - 1;
    vector<int> indeegree(V + 1, 0);
    vector<int> result;
    //wykorzystanie LN
    for (int i = 1; i <= V; i++) {
        int curr_neigh = graph_matrix[i][V + 1];

        if (curr_neigh != 0) {
            while (true) {
                int v = curr_neigh;
                indeegree[v]++;
                
                int next_neigh = graph_matrix[i][v];
                if (next_neigh == v) break; //koniec łancuhca
                curr_neigh = next_neigh;
            }
        }
    }
    queue<int> q;
    for (int i = 1; i <= V; i++) {
        if (indeegree[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result.push_back(u);

        int curr_neigh = graph_matrix[u][V + 1];
        if (curr_neigh != 0) {
            while (true) {
                int v = curr_neigh;

                indeegree[v]--;
                if (indeegree[v] == 0) {
                    q.push(v);
                }
                int next_neigh = graph_matrix[u][v];
                if (next_neigh == v) break;
                curr_neigh = next_neigh;
            }
        }

    }
    if (result.size() != V) {
        cerr << "The Graph has a cycle (Khan algorithm, graph matrix)" << endl;
        return {};
    }

    cout << "Kahn Topological Sort (graph Matrix) "<<endl;
    for (int v : result) cout << v << "\t";
    cout << endl;

    return result;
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
    graph adj_matrix = generate_adjacency_matrix(adjancency_list);
    graph graph_matrix =generate_graph_matrix(adjancency_list);

    topological_sort_adj(adj_matrix);
    topological_sort_graph_matrix(graph_matrix);
    kahn_sort_adj_matrix(adj_matrix);
    kahn_sort_graph_matrix(graph_matrix);
}

