#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <queue>
#include <algorithm>
#include <stdexcept>
#include "NodeT.h"

template <typename T>
class BST {
private:
    NodeT<T>* root;
    int distinctCount;

    void printTree(NodeT<T>* node, std::string prefix, bool isRight, bool isRoot) const;
    void preOrder(NodeT<T>* node) const;
    void inOrder(NodeT<T>* node) const;
    void inOrderCollect(NodeT<T>* node, std::vector<std::pair<T, int>>& result) const;
    void postOrder(NodeT<T>* node) const;
    void levelByLevel(NodeT<T>* node) const;
    int height(NodeT<T>* node) const;
    void destroy(NodeT<T>* node);

public:
    BST() : root(nullptr), distinctCount(0) {}
    ~BST();

    void insert(const T& data);
    std::pair<int, int> search(const T& data) const; // {apariciones, comparaciones}
    bool find(const T& data) const;
    int size() const;
    int height() const;
    bool empty() const;
    void visit(int option) const;
    void visit(const std::string& method) const;
    std::vector<std::pair<T, int>> getInOrderPairs() const;
    void print() const;
};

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

template <typename T>
void BST<T>::insert(const T& data) {
    if (root == nullptr) {
        root = new NodeT<T>(data);
        distinctCount++;
        return;
    }

    NodeT<T>* aux = root;
    NodeT<T>* father = root;

    while (aux != nullptr) {
        if (aux->data == data) {
            aux->count++;
            return;
        }
        father = aux;
        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }

    if (data < father->data) {
        father->left = new NodeT<T>(data);
    } else {
        father->right = new NodeT<T>(data);
    }
    distinctCount++;
}

// Devuelve {apariciones, comparaciones}
template <typename T>
std::pair<int, int> BST<T>::search(const T& data) const {
    NodeT<T>* aux = root;
    int comparisons = 0;

    while (aux != nullptr) {
        comparisons++;
        if (aux->data == data) {
            return {aux->count, comparisons};
        }
        comparisons++;
        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }
    return {0, comparisons};
}

template <typename T>
bool BST<T>::find(const T& data) const {
    return search(data).first > 0;
}

template <typename T>
int BST<T>::size() const {
    return distinctCount;
}

template <typename T>
bool BST<T>::empty() const {
    return root == nullptr;
}

// Altura medida en aristas (-1 si esta vacio, 0 si solo tiene raiz)
template <typename T>
int BST<T>::height(NodeT<T>* node) const {
    if (node == nullptr) {
        return -1;
    }
    return 1 + std::max(height(node->left), height(node->right));
}

template <typename T>
int BST<T>::height() const {
    return height(root);
}

template <typename T>
void BST<T>::preOrder(NodeT<T>* node) const {
    if (node != nullptr) {
        std::cout << node->data << " (" << node->count << ") ";
        preOrder(node->left);
        preOrder(node->right);
    }
}

template <typename T>
void BST<T>::inOrder(NodeT<T>* node) const {
    if (node != nullptr) {
        inOrder(node->left);
        std::cout << node->data << " (" << node->count << ") ";
        inOrder(node->right);
    }
}

template <typename T>
void BST<T>::inOrderCollect(NodeT<T>* node, std::vector<std::pair<T, int>>& result) const {
    if (node != nullptr) {
        inOrderCollect(node->left, result);
        result.push_back({node->data, node->count});
        inOrderCollect(node->right, result);
    }
}

template <typename T>
std::vector<std::pair<T, int>> BST<T>::getInOrderPairs() const {
    std::vector<std::pair<T, int>> result;
    result.reserve(distinctCount);
    inOrderCollect(root, result);
    return result;
}

template <typename T>
void BST<T>::postOrder(NodeT<T>* node) const {
    if (node != nullptr) {
        postOrder(node->left);
        postOrder(node->right);
        std::cout << node->data << " (" << node->count << ") ";
    }
}

template <typename T>
void BST<T>::levelByLevel(NodeT<T>* node) const {
    if (node == nullptr) return;
    std::queue<NodeT<T>*> q;
    q.push(node);
    while (!q.empty()) {
        NodeT<T>* curr = q.front();
        q.pop();
        std::cout << curr->data << " (" << curr->count << ") ";
        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);
    }
}

template <typename T>
void BST<T>::visit(int option) const {
    switch (option) {
        case 1: preOrder(root); break;
        case 2: inOrder(root); break;
        case 3: postOrder(root); break;
        case 4: levelByLevel(root); break;
        default: std::cout << "Opcion de recorrido invalida."; break;
    }
    std::cout << std::endl;
}

template <typename T>
void BST<T>::visit(const std::string& method) const {
    if (method == "preOrder" || method == "1") preOrder(root);
    else if (method == "inOrder" || method == "2") inOrder(root);
    else if (method == "postOrder" || method == "3") postOrder(root);
    else if (method == "levelByLevel" || method == "4") levelByLevel(root);
    std::cout << std::endl;
}

template <typename T>
void BST<T>::printTree(NodeT<T>* node, std::string prefix, bool isRight, bool isRoot) const {
    if (node == nullptr) return;
    printTree(node->right, prefix + (isRoot ? "" : (isRight ? "      " : "|     ")), true, false);
    std::cout << prefix << (isRoot ? "" : (isRight ? ".---- " : "`---- ")) << node->data << " [" << node->count << "]" << std::endl;
    printTree(node->left,  prefix + (isRoot ? "" : (isRight ? "|     " : "      ")), false, false);
}

template <typename T>
void BST<T>::print() const {
    if (root == nullptr) {
        std::cout << "(Arbol vacio)" << std::endl;
        return;
    }
    printTree(root, "", false, true);
}

#endif // BST_H