#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <vector>
#include "Edge.h"

using namespace std;

template <class T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge<T>>> adjList;
    int findVertex(T vertex);

public:
    Graph() {}
    Graph(vector<T> initialVertices, vector<Edge<T>> initialEdges);
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void print();
    void BFS(T startVertex);
    void DFS(T startVertex);
    void dijkstra(T startVertex);
};

template <class T>
Graph<T>::Graph(vector<T> initialVertices, vector<Edge<T>> initialEdges) {
    for (const T& v : initialVertices) {
        addVertex(v);
    }
    for (const Edge<T>& e : initialEdges) {
        addEdge(e);
    }
}

template <class T>
int Graph<T>::findVertex(T vertex) {
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return distance(vertices.begin(), it);
    }
    return -1;
}

template <class T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector<Edge<T>>());
    } else {
        throw invalid_argument("El vertice ya existe");
    }
}

template <class T>
void Graph<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    adjList[sourceIndex].push_back(edge);
}

template <class T>
void Graph<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }

    // Eliminar el vértice y su lista de adyacencia
    vertices.erase(vertices.begin() + index);
    adjList.erase(adjList.begin() + index);

    // Eliminar todos los arcos que apuntaban a este vértice
    for (size_t i = 0; i < adjList.size(); i++) {
        for (size_t j = 0; j < adjList[i].size(); ) {
            if (adjList[i][j].target == vertex) {
                adjList[i].erase(adjList[i].begin() + j);
            } else {
                j++;
            }
        }
    }
}

template <class T>
void Graph<T>::removeEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    bool found = false;
    for (size_t i = 0; i < adjList[sourceIndex].size(); ) {
        if (adjList[sourceIndex][i].target == edge.target) {
            adjList[sourceIndex].erase(adjList[sourceIndex].begin() + i);
            found = true;
        } else {
            i++;
        }
    }

    if (!found) {
        throw invalid_argument("El arco no existe");
    }
}

template <class T>
void Graph<T>::print() {
    for (size_t i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (size_t j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "(" << adjList[i][j].weight << ")";
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

template <class T>
void Graph<T>::BFS(T startVertex) {
    int startIndex = findVertex(startVertex);
    if (startIndex == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    queue<int> q;

    visited[startIndex] = true;
    q.push(startIndex);

    cout << "BFS desde " << startVertex << ": ";
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << vertices[current] << " ";

        for (const Edge<T>& edge : adjList[current]) {
            int neighborIndex = findVertex(edge.target);
            if (neighborIndex != -1 && !visited[neighborIndex]) {
                visited[neighborIndex] = true;
                q.push(neighborIndex);
            }
        }
    }
    cout << endl;
}

template <class T>
void Graph<T>::DFS(T startVertex) {
    int startIndex = findVertex(startVertex);
    if (startIndex == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    stack<int> s;

    s.push(startIndex);

    cout << "DFS desde " << startVertex << ": ";
    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (!visited[current]) {
            visited[current] = true;
            cout << vertices[current] << " ";

            // Se insertan en orden inverso para visitar primero el primer vecino agregado
            for (int i = static_cast<int>(adjList[current].size()) - 1; i >= 0; i--) {
                int neighborIndex = findVertex(adjList[current][i].target);
                if (neighborIndex != -1 && !visited[neighborIndex]) {
                    s.push(neighborIndex);
                }
            }
        }
    }
    cout << endl;
}

template <class T>
void Graph<T>::dijkstra(T startVertex) {
    int startIndex = findVertex(startVertex);
    if (startIndex == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    int n = vertices.size();
    vector<int> dist(n, INT_MAX);
    vector<bool> visited(n, false);

    dist[startIndex] = 0;

    for (int count = 0; count < n - 1; count++) {
        int minDist = INT_MAX;
        int u = -1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] <= minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        if (u == -1 || dist[u] == INT_MAX) break;
        visited[u] = true;

        for (const Edge<T>& edge : adjList[u]) {
            int v = findVertex(edge.target);
            if (v != -1 && !visited[v] && dist[u] + edge.weight < dist[v]) {
                dist[v] = dist[u] + edge.weight;
            }
        }
    }

    cout << "Caminos mas cortos (Dijkstra) desde " << startVertex << ":" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  -> " << vertices[i] << ": ";
        if (dist[i] == INT_MAX) {
            cout << "Inalcanzable" << endl;
        } else {
            cout << dist[i] << endl;
        }
    }
}

#endif /* Graph_h */