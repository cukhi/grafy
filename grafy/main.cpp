#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <queue>
#include <bits/stdc++.h>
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
      \
        return {};
    }

    
    
    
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
        
        return {};
    }


    return result;
}


graph generate_dag(int v, int u) {
   
    graph adj(v + 1);

    random_device rd;
    mt19937 gen(rd());

    vector<int> order(v);
    iota(order.begin(), order.end(), 1); 
    shuffle(order.begin(), order.end(), gen);

    
    for (int i = 0; i < v; i++) {
        int current_node = order[i];
    
        int available_forward_nodes = v - 1 - i;
        
       
        if (available_forward_nodes == 0) continue; 

        int edges_to_add = min(u, available_forward_nodes);
  
        vector<int> possible_targets;
        for (int j = i + 1; j < v; j++) {
            possible_targets.push_back(order[j]);
        }
        

        shuffle(possible_targets.begin(), possible_targets.end(), gen);
        
        for (int e = 0; e < edges_to_add; e++) {
            adj[current_node].push_back(possible_targets[e]);
        }
    }
    
    
return adj;
}

void print_graph(graph adj){
    for (int i = 1; i < adj.size(); i++) {
        cout << "Wierzchołek " << i << " -> ";
        
        if (adj[i].empty()) {
            cout << "(brak krawędzi wychodzących)";
        } else {
            for (int neighbor : adj[i]) {
                cout << neighbor << " ";
            }
        }
        cout << "\n";
    }
}
void proper_generation(vector<int> n){
    vector<int> kahn_times_adj(n.size());
    vector<int> kahn_times_graph(n.size());
    vector<int> topological_times_adj(n.size());
       vector<int> topological_times_graph(n.size());
    for(int i =0; i<n.size(); i++){
        int u = ((n[i]*(n[i]-1)/2)/n[i])+1;
        graph curr_graph = generate_dag(n[i],u);
    graph curr_adjacency_matrix = generate_adjacency_matrix(curr_graph);
     graph curr_matrix_graph =    generate_graph_matrix(curr_graph);
     
        auto kahn_adj_start = std::chrono::high_resolution_clock::now();
        kahn_sort_adj_matrix(curr_adjacency_matrix);
        auto kahn_adj_stop = std::chrono::high_resolution_clock::now();
        kahn_times_adj[i] = std::chrono::duration_cast<std::chrono::microseconds>(kahn_adj_stop - kahn_adj_start).count();

        auto kahn_graph_start = std::chrono::high_resolution_clock::now();
        kahn_sort_graph_matrix(curr_matrix_graph);
        auto kahn_graph_stop = std::chrono::high_resolution_clock::now();
        kahn_times_graph[i] = std::chrono::duration_cast<std::chrono::microseconds>(kahn_graph_stop - kahn_graph_start).count();
    
    
        auto top_adj_start = std::chrono::high_resolution_clock::now();
        topological_sort_adj(curr_adjacency_matrix);
        auto top_adj_stop = std::chrono::high_resolution_clock::now();
        topological_times_adj[i] = std::chrono::duration_cast<std::chrono::microseconds>(top_adj_stop - top_adj_start).count();
    
        auto top_graph_start = std::chrono::high_resolution_clock::now();
        topological_sort_graph_matrix(curr_matrix_graph);
        auto top_graph_stop = std::chrono::high_resolution_clock::now();
        topological_times_graph[i] = std::chrono::duration_cast<std::chrono::microseconds>(top_graph_stop - top_graph_start).count();
    
    }
    //wyswietlenie czasow
    cout<< "----KAHN_ADJ----" <<endl;
    for(int i =0; i<n.size(); i++){
        cout<< kahn_times_adj[i] << " ";
    }
    cout<<"\n";
    cout<< "----KAHN_GRAPH----" <<endl;
    for(int i =0; i<n.size(); i++){
        cout<< kahn_times_graph[i] << " ";
    }
    cout<<"\n";
    cout<< "----TOPOLOGICAL_ADJ----" <<endl;
    for(int i =0; i<n.size(); i++){
        cout<< topological_times_adj[i] << " ";
    }
    cout<<"\n";
    cout<< "----TOPOLOGICAL_GRAPH----" <<endl;
    for(int i =0; i<n.size(); i++){
        cout<< topological_times_graph[i] << " ";
    }
    cout<<"\n";




}

int main()
{   
    vector<int> v = {100,200,300,400,500,600,700,800,900,1000,1100,1200,1300,1400,1500};
    proper_generation(v);
}
