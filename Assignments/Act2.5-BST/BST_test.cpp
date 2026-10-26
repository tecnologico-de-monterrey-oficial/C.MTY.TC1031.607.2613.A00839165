#include <iostream>
#include "BST.h"

using namespace std;

void displayMenu() {
    cout << "        MENU" << endl;
    cout << "1. Insertar valor" << endl;
    cout << "2. Mostrar recorridos (visit)" << endl;
    cout << "3. Buscar un valor (find)" << endl;
    cout << "4. Mostrar la altura del arbol (height)" << endl;
    cout << "5. Mostrar ancestros de un nodo (ancestors)" << endl;
    cout << "6. Consultar nivel de un nodo (whatLevelAmI)" << endl;
    cout << "7. Mostrar representacion visual del arbol" << endl;
    cout << "8. Salir" << endl;
    cout << "Selecciona una opcion: ";
}

int main() {
    BST<int> tree;
    int option = 0;
    int val = 0;

    while (option != 8) {
        displayMenu();
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (option) {
            case 1:
                cout << "Ingresa el valor entero a insertar: ";
                cin >> val;
                tree.insert(val);
                cout << "Valor " << val << " insertado correctamente." << endl;
                break;

            case 2: {
                cout << "\nSelecciona el tipo de recorrido:" << endl;
                cout << "1. Preorder\n2. Inorder\n3. Postorder\n4. Level by level" << endl;
                cout << "Opcion: ";
                int subOpt;
                cin >> subOpt;
                cout << "Recorrido: ";
                tree.visit(subOpt);
                break;
            }

            case 3:
                cout << "Ingresa el valor a buscar: ";
                cin >> val;
                if (tree.find(val)) {
                    cout << "El valor " << val << " Si se encuentra en el arbol." << endl;
                } else {
                    cout << "El valor " << val << " No se encuentra en el arbol." << endl;
                }
                break;

            case 4:
                cout << "La altura del arbol es: " << tree.height() << endl;
                break;

            case 5:
                cout << "Ingresa el valor para consultar sus ancestros: ";
                cin >> val;
                cout << "Ancestros de " << val << ": ";
                tree.ancestors(val);
                break;

            case 6:
                cout << "Ingresa el valor para consultar su nivel: ";
                cin >> val;
                {
                    int lvl = tree.whatLevelAmI(val);
                    if (lvl != -1) {
                        cout << "El valor " << val << " se encuentra en el nivel: " << lvl << endl;
                    } else {
                        cout << "El valor " << val << " no existe en el arbol (Nivel -1)." << endl;
                    }
                }
                break;

            case 7:
                cout << "\nEstructura actual del BST:\n";
                tree.print();
                break;

            case 8:
                cout << "Saliendo del programa" << endl;
                break;

            default:
                cout << "Opcion no valida. Intenta de nuevo." << endl;
                break;
        }
    }

    return 0;
}