#include <iostream>
#include <vector>
#include <stdexcept>
#include "Heap.h"
#include "MinHeap.h"

using namespace std;

// Función Heap Sort: ascendente = true usa MinHeap; ascendente = false usa MaxHeap
template <typename T>
vector<T> heapSort(const vector<T>& list, bool ascending) {
    vector<T> sorted;
    if (ascending) {
        MinHeap<T> minH(list);
        while (!minH.empty()) {
            sorted.push_back(minH.pop());
        }
    } else {
        Heap<T> maxH(list);
        while (!maxH.empty()) {
            sorted.push_back(maxH.pop());
        }
    }
    return sorted;
}

void printVector(const vector<int>& vec) {
    for (size_t i = 0; i < vec.size(); i++) {
        cout << vec[i] << " ";
    }
    cout << endl;
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int option = 0;

    while (option != 7) {
        cout << "\n--- MENU ARBOL HEAP (FILA PRIORIZADA) ---" << endl;
        cout << "1. Insertar valor (push) en MaxHeap o MinHeap" << endl;
        cout << "2. Eliminar el tope (pop)" << endl;
        cout << "3. Consultar el tope (top)" << endl;
        cout << "4. Verificar si esta vacio (empty)" << endl;
        cout << "5. Obtener el tamano (size)" << endl;
        cout << "6. Ejecutar Heap Sort (ascendente y descendente)" << endl;
        cout << "7. Salir del programa" << endl;
        cout << "Selecciona una opcion: ";
        cin >> option;

        if (option >= 1 && option <= 5) {
            int heapChoice;
            cout << "Selecciona estructura (1 = MaxHeap, 2 = MinHeap): ";
            cin >> heapChoice;

            if (heapChoice != 1 && heapChoice != 2) {
                cout << "Opcion de estructura invalida." << endl;
                continue;
            }

            try {
                switch (option) {
                    case 1: {
                        int val;
                        cout << "Ingresa el entero a insertar: ";
                        cin >> val;
                        if (heapChoice == 1) {
                            maxHeap.push(val);
                            cout << "MaxHeap actual: ";
                            maxHeap.print();
                        } else {
                            minHeap.push(val);
                            cout << "MinHeap actual: ";
                            minHeap.print();
                        }
                        break;
                    }
                    case 2: {
                        if (heapChoice == 1) {
                            int removed = maxHeap.pop();
                            cout << "Elemento eliminado del MaxHeap: " << removed << endl;
                        } else {
                            int removed = minHeap.pop();
                            cout << "Elemento eliminado del MinHeap: " << removed << endl;
                        }
                        break;
                    }
                    case 3: {
                        if (heapChoice == 1) {
                            cout << "Tope del MaxHeap: " << maxHeap.top() << endl;
                        } else {
                            cout << "Tope del MinHeap: " << minHeap.top() << endl;
                        }
                        break;
                    }
                    case 4: {
                        if (heapChoice == 1) {
                            cout << (maxHeap.empty() ? "El MaxHeap esta vacio." : "El MaxHeap tiene datos.") << endl;
                        } else {
                            cout << (minHeap.empty() ? "El MinHeap esta vacio." : "El MinHeap tiene datos.") << endl;
                        }
                        break;
                    }
                    case 5: {
                        if (heapChoice == 1) {
                            cout << "Tamano del MaxHeap: " << maxHeap.size() << endl;
                        } else {
                            cout << "Tamano del MinHeap: " << minHeap.size() << endl;
                        }
                        break;
                    }
                }
            } catch (const out_of_range& e) {
                cout << "Error (Precondicion no cumplida): " << e.what() << endl;
            }
        } else if (option == 6) {
            int listChoice;
            cout << "1. Usar lista de ejemplo {30, 50, 20, 90, 40, 80, 70}" << endl;
            cout << "2. Ingresar lista personalizada" << endl;
            cout << "Elige una opcion: ";
            cin >> listChoice;

            vector<int> data;
            if (listChoice == 1) {
                data = {30, 50, 20, 90, 40, 80, 70};
            } else if (listChoice == 2) {
                int n;
                cout << "¿Cuantos elementos deseas ingresar?: ";
                cin >> n;
                for (int i = 0; i < n; i++) {
                    int val;
                    cout << "Elemento " << i + 1 << ": ";
                    cin >> val;
                    data.push_back(val);
                }
            } else {
                cout << "Opcion invalida." << endl;
                continue;
            }

            cout << "\nLista original: ";
            printVector(data);

            vector<int> asc = heapSort(data, true);
            cout << "Orden ascendente (MinHeap): ";
            printVector(asc);

            vector<int> desc = heapSort(data, false);
            cout << "Orden descendente (MaxHeap): ";
            printVector(desc);

        } else if (option == 7) {
            cout << "Saliendo del programa..." << endl;
        } else {
            cout << "Opcion no valida, intenta de nuevo." << endl;
        }
    }

    return 0;
}