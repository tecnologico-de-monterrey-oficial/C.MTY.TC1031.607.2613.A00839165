#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include <queue>
#include <algorithm>
#include <stdexcept>
#include "NodeT.h"

using namespace std;

template <typename T>
class BST {
private:
    NodeT<T>* root;

    void printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot) const;
    void preOrder(NodeT<T>* node) const;
    void inOrder(NodeT<T>* node) const;
    void postOrder(NodeT<T>* node) const;
    void levelByLevel(NodeT<T>* node) const;
    int height(NodeT<T>* node) const;
    void destroy(NodeT<T>* node);

public:
    BST() : root(nullptr) {}
    ~BST();

    void insert(T data);
    bool find(T data) const;
    void remove(T data);
    void print() const;
    void visit(int option) const;
    void visit(string method) const;
    int height() const;
    void ancestors(T data) const;
    int whatLevelAmI(T data) const;
};

// Destructor
template <typename T>
void BST<T>::destroy(NodeT<T>* node) {
    if (node != nullptr) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

template <typename T>
BST<T>::~BST() {
    destroy(root);
}

// Inserción
template <typename T>
void BST<T>::insert(T data) {
    if (root == nullptr) {
        root = new NodeT<T>(data);
    } else {
        NodeT<T>* aux = root;
        NodeT<T>* father = root;
        while (aux != nullptr) {
            if (aux->data == data) {
                return; // No se permiten duplicados
            } else {
                father = aux;
                if (data < aux->data) {
                    aux = aux->left;
                } else {
                    aux = aux->right;
                }
            }
        }
        if (data < father->data) {
            father->left = new NodeT<T>(data);
        } else {
            father->right = new NodeT<T>(data);
        }
    }
}

// Búsqueda
template <typename T>
bool BST<T>::find(T data) const {
    NodeT<T>* aux = root;
    while (aux != nullptr) {
        if (aux->data == data) {
            return true;
        }
        aux = (data < aux->data) ? aux->left : aux->right;
    }
    return false;
}

// Eliminación
template <typename T>
void BST<T>::remove(T data) {
    if (root == nullptr) return;

    if (root->data == data) {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            root = nullptr;
            return;
        }
        if (root->left == nullptr || root->right == nullptr) {
            NodeT<T>* aux = root;
            root = (root->left == nullptr) ? root->right : root->left;
            delete aux;
            return;
        }
        NodeT<T>* aux = root;
        if (aux->left->right == nullptr) {
            NodeT<T>* auxRemove = aux->left;
            aux->data = auxRemove->data;
            aux->left = auxRemove->left;
            delete auxRemove;
            return;
        } else {
            NodeT<T>* fatherRemove = aux->left;
            NodeT<T>* auxRemove = fatherRemove->right;
            while (auxRemove->right != nullptr) {
                fatherRemove = auxRemove;
                auxRemove = auxRemove->right;
            }
            aux->data = auxRemove->data;
            fatherRemove->right = auxRemove->left;
            delete auxRemove;
            return;
        }
    } else {
        NodeT<T>* father = root;
        NodeT<T>* aux = (data < root->data) ? root->left : root->right;
        while (aux != nullptr) {
            if (aux->data == data) {
                if (aux->left == nullptr && aux->right == nullptr) {
                    (data < father->data) ? father->left = nullptr : father->right = nullptr;
                    delete aux;
                    return;
                }
                if (aux->left == nullptr || aux->right == nullptr) {
                    NodeT<T>* child = (aux->left != nullptr) ? aux->left : aux->right;
                    if (data < father->data) {
                        father->left = child;
                    } else {
                        father->right = child;
                    }
                    delete aux;
                    return;
                }
                if (aux->left->right == nullptr) {
                    NodeT<T>* auxRemove = aux->left;
                    aux->data = auxRemove->data;
                    aux->left = auxRemove->left;
                    delete auxRemove;
                    return;
                } else {
                    NodeT<T>* fatherRemove = aux->left;
                    NodeT<T>* auxRemove = fatherRemove->right;
                    while (auxRemove->right != nullptr) {
                        fatherRemove = auxRemove;
                        auxRemove = auxRemove->right;
                    }
                    aux->data = auxRemove->data;
                    fatherRemove->right = auxRemove->left;
                    delete auxRemove;
                    return;
                }
            } else {
                father = aux;
                aux = (data < aux->data) ? aux->left : aux->right;  
            }
        }
        throw out_of_range("El nodo a borrar no existe");
    }
}

// Recorridos auxiliares
template <typename T>
void BST<T>::preOrder(NodeT<T>* node) const {
    if (node != nullptr) {
        cout << node->data << " ";
        preOrder(node->left);
        preOrder(node->right);
    }
}

template <typename T>
void BST<T>::inOrder(NodeT<T>* node) const {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }
}

template <typename T>
void BST<T>::postOrder(NodeT<T>* node) const {
    if (node != nullptr) {
        postOrder(node->left);
        postOrder(node->right);
        cout << node->data << " ";
    }
}

template <typename T>
void BST<T>::levelByLevel(NodeT<T>* node) const {
    if (node == nullptr) return;
    queue<NodeT<T>*> q;
    q.push(node);
    while (!q.empty()) {
        NodeT<T>* curr = q.front();
        q.pop();
        cout << curr->data << " ";
        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);
    }
}

// Método visit
template <typename T>
void BST<T>::visit(int option) const {
    switch (option) {
        case 1: preOrder(root); break;
        case 2: inOrder(root); break;
        case 3: postOrder(root); break;
        case 4: levelByLevel(root); break;
        default: cout << "Opción de recorrido inválida."; break;
    }
    cout << endl;
}

template <typename T>
void BST<T>::visit(string method) const {
    if (method == "preOrder" || method == "1") preOrder(root);
    else if (method == "inOrder" || method == "2") inOrder(root);
    else if (method == "postOrder" || method == "3") postOrder(root);
    else if (method == "levelByLevel" || method == "4") levelByLevel(root);
    cout << endl;
}

// Altura del árbol
template <typename T>
int BST<T>::height(NodeT<T>* node) const {
    if (node == nullptr) return 0;
    return 1 + max(height(node->left), height(node->right));
}

template <typename T>
int BST<T>::height() const {
    return height(root);
}

// Ancestros de un nodo
template <typename T>
void BST<T>::ancestors(T data) const {
    if (root == nullptr || !find(data)) {
        cout << "El valor no existe en el árbol." << endl;
        return;
    }
    NodeT<T>* aux = root;
    bool first = true;
    while (aux != nullptr && aux->data != data) {
        if (!first) cout << " ";
        cout << aux->data;
        first = false;

        aux = (data < aux->data) ? aux->left : aux->right;
    }
    cout << endl;
}

// Nivel de un nodo
template <typename T>
int BST<T>::whatLevelAmI(T data) const {
    NodeT<T>* aux = root;
    int level = 1;
    while (aux != nullptr) {
        if (aux->data == data) return level;
        aux = (data < aux->data) ? aux->left : aux->right;
        level++;
    }
    return -1;
}

// Impresión visual
template <typename T>
void BST<T>::printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot) const {
    if (node == nullptr) return;
    printTree(node->right, prefix + (isRoot ? "" : (isRight ? "      " : "|     ")), true, false);
    cout << prefix << (isRoot ? "" : (isRight ? ".---- " : "`---- ")) << node->data << endl;
    printTree(node->left,  prefix + (isRoot ? "" : (isRight ? "|     " : "      ")), false, false);
}

template <typename T>
void BST<T>::print() const {
    if (root == nullptr) { 
        cout << "(Árbol vacío)" << endl; 
        return; 
    }
    printTree(root, "", false, true);
}

#endif // BST_H