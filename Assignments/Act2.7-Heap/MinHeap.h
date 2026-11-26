#ifndef MinHeap_h
#define MinHeap_h

#include <iostream>
#include <vector>
#include <stdexcept>

template <typename T>
class MinHeap {
private:
    std::vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux);
public:
    MinHeap() {};
    MinHeap(std::vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

// shiftDown para Min Heap (el menor tiene prioridad)
template <typename T>
void MinHeap<T>::shiftDown(int aux) {
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    while (aux <= lastParent) {
        int first = aux * 2 + 1;
        int smaller;
        if (first == static_cast<int>(heap.size()) - 1) {
            smaller = first;
        } else {
            int second = aux * 2 + 2;
            smaller = (heap[first] < heap[second]) ? first : second;
        }
        if (heap[smaller] < heap[aux]) {
            swap(aux, smaller);
            aux = smaller;
        } else {
            aux = lastParent + 1;
        }
    }
}

// Constructor en base a una lista
template <typename T>
MinHeap<T>::MinHeap(std::vector<T> list) {
    heap = list;
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    int parent = lastParent;
    while (parent >= 0) {
        shiftDown(parent);
        parent--;
    }
}

template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
T MinHeap<T>::pop() {
    if (!heap.empty()) {
        T data = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        if (!heap.empty()) {
            shiftDown(0);
        }
        return data;
    }
    throw std::out_of_range("El MinHeap está vacío");
}

template <typename T>
void MinHeap<T>::push(T data) {
    heap.push_back(data);
    int index = static_cast<int>(heap.size()) - 1;
    int father = (index - 1) / 2;
    while (index > 0 && father >= 0) {
        if (heap[index] < heap[father]) {
            swap(index, father);
            index = father;
            father = (index - 1) / 2;
        } else {
            return;
        }
    }
}

template <typename T>
T MinHeap<T>::top() {
    if (!heap.empty()) {
        return heap[0];
    }
    throw std::out_of_range("El MinHeap está vacío");
}

template <typename T>
bool MinHeap<T>::empty() {
    return heap.empty();
}

template <typename T>
int MinHeap<T>::size() {
    return static_cast<int>(heap.size());
}

template <typename T>
void MinHeap<T>::print() {
    for (size_t i = 0; i < heap.size(); i++) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

template <typename T>
void MinHeap<T>::printTree(int index, int space) {
    if (index >= static_cast<int>(heap.size())) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    std::cout << std::endl;
    for (int i = 5; i < space; i++) {
        std::cout << " ";
    }
    std::cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

#endif /* MinHeap_h */