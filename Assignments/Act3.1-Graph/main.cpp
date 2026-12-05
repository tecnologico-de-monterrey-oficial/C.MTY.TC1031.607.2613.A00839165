#include <iostream>
#include <string>
#include <vector>
#include "Edge.h"
#include "Graph.h"
#include "GraphM.h"

using namespace std;

template <typename G>
void menuOperaciones(G& grafo, const string& tipoGrafo) {
    int opcion = 0;
    string v1, v2;
    int peso;

    while (opcion != 9) {
        cout << "   MENU DE OPERACIONES (" << tipoGrafo << ")\n";
        cout << "1. Agregar vertice (addVertex)\n";
        cout << "2. Agregar arco (addEdge)\n";
        cout << "3. Eliminar vertice (removeVertex)\n";
        cout << "4. Eliminar arco (removeEdge)\n";
        cout << "5. Imprimir grafo (print)\n";
        cout << "6. Recorrido BFS\n";
        cout << "7. Recorrido DFS\n";
        cout << "8. Camino mas corto (Dijkstra)\n";
        cout << "9. Volver / Salir\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida. Intenta de nuevo.\n";
            continue;
        }

        try {
            switch (opcion) {
                case 1:
                    cout << "Nombre del vertice a agregar: ";
                    cin >> v1;
                    grafo.addVertex(v1);
                    cout << "Vertice agregado correctamente.\n";
                    break;
                case 2:
                    cout << "Vertice origen: ";
                    cin >> v1;
                    cout << "Vertice destino: ";
                    cin >> v2;
                    cout << "Peso del arco: ";
                    cin >> peso;
                    grafo.addEdge(Edge<string>(v1, v2, peso));
                    cout << "Arco agregado correctamente.\n";
                    break;
                case 3:
                    cout << "Nombre del vertice a eliminar: ";
                    cin >> v1;
                    grafo.removeVertex(v1);
                    cout << "Vertice eliminado correctamente.\n";
                    break;
                case 4:
                    cout << "Vertice origen del arco a eliminar: ";
                    cin >> v1;
                    cout << "Vertice destino del arco a eliminar: ";
                    cin >> v2;
                    grafo.removeEdge(Edge<string>(v1, v2, 0));
                    cout << "Arco eliminado correctamente.\n";
                    break;
                case 5:
                    cout << "\n--- Estructura del Grafo ---\n";
                    grafo.print();
                    break;
                case 6:
                    cout << "Vertice inicial para BFS: ";
                    cin >> v1;
                    grafo.BFS(v1);
                    break;
                case 7:
                    cout << "Vertice inicial para DFS: ";
                    cin >> v1;
                    grafo.DFS(v1);
                    break;
                case 8:
                    cout << "Vertice inicial para Dijkstra: ";
                    cin >> v1;
                    grafo.dijkstra(v1);
                    break;
                case 9:
                    cout << "Has salido del menu\n";
                    break;
                default:
                    cout << "Opcion no valida.\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

int main() {
    // Datos iniciales para probar el constructor con parametros
    vector<string> verticesIniciales = {"Ana", "Beto", "Caro", "Dani", "Eli"};
    vector<Edge<string>> arcosIniciales = {
        Edge<string>("Ana", "Beto", 4),
        Edge<string>("Ana", "Dani", 2),
        Edge<string>("Beto", "Caro", 3),
        Edge<string>("Dani", "Beto", 1),
        Edge<string>("Dani", "Eli", 5),
        Edge<string>("Caro", "Eli", 2)
    };

    int seleccion = 0;
    while (seleccion != 3) {
        cout << "IMPLEMENTACION GRAFOS\n";
        cout << "1. Probar Lista de Adyacencias (Graph)\n";
        cout << "2. Probar Matriz de Adyacencias (GraphM)\n";
        cout << "3. Salir del programa\n";
        cout << "Elige una estructura: ";
        cin >> seleccion;

        if (seleccion == 1) {
            Graph<string> grafoLista(verticesIniciales, arcosIniciales);
            menuOperaciones(grafoLista, "Lista de Adyacencias");
        } else if (seleccion == 2) {
            GraphM<string> grafoMatriz(verticesIniciales, arcosIniciales);
            menuOperaciones(grafoMatriz, "Matriz de Adyacencias");
        } else if (seleccion == 3) {
            cout << "Programa finalizado.\n";
        } else {
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}