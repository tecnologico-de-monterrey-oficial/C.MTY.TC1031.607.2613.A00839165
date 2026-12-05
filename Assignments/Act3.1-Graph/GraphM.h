#ifndef GraphM_h
#define GraphM_h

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
class GraphM {
private:
    vector<vector<int>> matrix;
    vector<T> vertices;
    int findVertex(T vertex);

public:
    GraphM() {}
    GraphM(vector<T> initialVertices, vector<Edge<T>> initialEdges);
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void addEdge(T source, T target, int weight);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void removeEdge(T source, T target);
    void print();
    void BFS(T startVertex);
    void DFS(T startVertex);
    void dijkstra(T startVertex);
};

template <class T>
GraphM<T>::GraphM(vector<T> initialVertices, vector<Edge<T>> initialEdges) {
    for (const T& v : initialVertices) {
        addVertex(v);
    }
    for (const Edge<T>& e : initialEdges) {
        addEdge(e);
    }
}

template <class T>
int GraphM<T>::findVertex(T vertex) {
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return distance(vertices.begin(), it);
    }
    return -1;
}

template <class T>
void GraphM<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }

    vertices.push_back(vertex);
    int newSize = vertices.size();

    // Agregar una columna con 0 a todas las filas existentes
    for (int i = 0; i < newSize - 1; i++) {
        matrix[i].push_back(0);
    }
    // Agregar una nueva fila llena de ceros
    matrix.push_back(vector<int>(newSize, 0));
}

template <class T>
void GraphM<T>::addEdge(Edge<T> edge) {
    addEdge(edge.source, edge.target, edge.weight);
}

template <class T>
void GraphM<T>::addEdge(T source, T target, int weight) {
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);

    if (sourceIndex != -1 && targetIndex != -1) {
        matrix[sourceIndex][targetIndex] = weight;
    } else {
        throw invalid_argument("La fuente o el destino no existen");
    }
}

template <class T>
void GraphM<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }

    vertices.erase(vertices.begin() + index);
    matrix.erase(matrix.begin() + index);

    for (size_t i = 0; i < matrix.size(); i++) {
        matrix[i].erase(matrix[i].begin() + index);
    }
}

template <class T>
void GraphM<T>::removeEdge(Edge<T> edge) {
    removeEdge(edge.source, edge.target);
}

template <class T>
void GraphM<T>::removeEdge(T source, T target) {
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    if (matrix[sourceIndex][targetIndex] == 0) {
        throw invalid_argument("El arco no existe");
    }

    matrix[sourceIndex][targetIndex] = 0;
}

template <class T>
void GraphM<T>::print() {
    cout << "\t";
    for (size_t i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (size_t i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << "\t";
        for (size_t j = 0; j < vertices.size(); j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

template <class T>
void GraphM<T>::BFS(T startVertex) {
    int startIndex = findVertex(startVertex);
    if (startIndex == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    int n = vertices.size();
    vector<bool> visited(n, false);
    queue<int> q;

    visited[startIndex] = true;
    q.push(startIndex);

    cout << "BFS desde " << startVertex << ": ";
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << vertices[current] << " ";

        for (int j = 0; j < n; j++) {
            if (matrix[current][j] != 0 && !visited[j]) {
                visited[j] = true;
                q.push(j);
            }
        }
    }
    cout << endl;
}

template <class T>
void GraphM<T>::DFS(T startVertex) {
    int startIndex = findVertex(startVertex);
    if (startIndex == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    int n = vertices.size();
    vector<bool> visited(n, false);
    stack<int> s;

    s.push(startIndex);

    cout << "DFS desde " << startVertex << ": ";
    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (!visited[current]) {
            visited[current] = true;
            cout << vertices[current] << " ";

            for (int j = n - 1; j >= 0; j--) {
                if (matrix[current][j] != 0 && !visited[j]) {
                    s.push(j);
                }
            }
        }
    }
    cout << endl;
}

template <class T>
void GraphM<T>::dijkstra(T startVertex) {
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

        for (int v = 0; v < n; v++) {
            if (!visited[v] && matrix[u][v] != 0 && dist[u] + matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + matrix[u][v];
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

#endif /* GraphM_h */