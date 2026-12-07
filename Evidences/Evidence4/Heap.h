#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <vector>
#include <functional>
#include <stdexcept>
#include <cmath>

template <typename T, typename Compare = std::less<T>>
class Heap {
private:
    std::vector<T> heap;
    Compare comp;
    long long comparisons;

    void swap(int a, int b);
    void siftUp(int index);
    void siftDown(int index);

public:
    Heap() : comparisons(0) {}
    explicit Heap(const Compare& comparator) : comp(comparator), comparisons(0) {}
    explicit Heap(const std::vector<T>& list, const Compare& comparator = Compare());

    void push(const T& data);
    T pop();
    T top() const;
    bool empty() const;
    int size() const;
    int height() const;
    long long getComparisons() const;
    void resetComparisons();
    void print() const;
    void printTree(int index, int space) const;
};

template <typename T, typename Compare>
void Heap<T, Compare>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T, typename Compare>
void Heap<T, Compare>::siftUp(int index) {
    while (index > 0) {
        int father = (index - 1) / 2;
        comparisons++;
        if (comp(heap[father], heap[index])) {
            swap(index, father);
            index = father;
        } else {
            break;
        }
    }
}

template <typename T, typename Compare>
void Heap<T, Compare>::siftDown(int index) {
    int n = static_cast<int>(heap.size());
    int lastParent = n / 2 - 1;

    while (index <= lastParent) {
        int first = index * 2 + 1;
        int priorityChild = first;

        if (first + 1 < n) {
            int second = first + 1;
            comparisons++;
            if (comp(heap[first], heap[second])) {
                priorityChild = second;
            }
        }

        comparisons++;
        if (comp(heap[index], heap[priorityChild])) {
            swap(index, priorityChild);
            index = priorityChild;
        } else {
            break;
        }
    }
}

template <typename T, typename Compare>
Heap<T, Compare>::Heap(const std::vector<T>& list, const Compare& comparator)
    : heap(list), comp(comparator), comparisons(0) {
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    for (int parent = lastParent; parent >= 0; parent--) {
        siftDown(parent);
    }
}

template <typename T, typename Compare>
void Heap<T, Compare>::push(const T& data) {
    heap.push_back(data);
    siftUp(static_cast<int>(heap.size()) - 1);
}

template <typename T, typename Compare>
T Heap<T, Compare>::pop() {
    if (heap.empty()) {
        throw std::out_of_range("El Heap esta vacio");
    }
    T data = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        siftDown(0);
    }
    return data;
}

template <typename T, typename Compare>
T Heap<T, Compare>::top() const {
    if (heap.empty()) {
        throw std::out_of_range("El Heap esta vacio");
    }
    return heap[0];
}

template <typename T, typename Compare>
bool Heap<T, Compare>::empty() const {
    return heap.empty();
}

template <typename T, typename Compare>
int Heap<T, Compare>::size() const {
    return static_cast<int>(heap.size());
}

// Altura medida en aristas (-1 si esta vacio, 0 si solo tiene raiz)
template <typename T, typename Compare>
int Heap<T, Compare>::height() const {
    if (heap.empty()) {
        return -1;
    }
    return static_cast<int>(std::floor(std::log2(static_cast<double>(heap.size()))));
}

template <typename T, typename Compare>
long long Heap<T, Compare>::getComparisons() const {
    return comparisons;
}

template <typename T, typename Compare>
void Heap<T, Compare>::resetComparisons() {
    comparisons = 0;
}

template <typename T, typename Compare>
void Heap<T, Compare>::print() const {
    for (size_t i = 0; i < heap.size(); i++) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

template <typename T, typename Compare>
void Heap<T, Compare>::printTree(int index, int space) const {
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

// Funcion HeapSort utilizando la propia clase Heap
template <typename T, typename Compare = std::less<T>>
std::vector<T> heapSort(const std::vector<T>& data, long long* totalComparisons = nullptr, int* finalHeapHeight = nullptr, const Compare& comparator = Compare()) {
    Heap<T, Compare> h(comparator);
    for (size_t i = 0; i < data.size(); i++) {
        h.push(data[i]);
    }
    if (finalHeapHeight != nullptr) {
        *finalHeapHeight = h.height();
    }

    std::vector<T> sorted;
    sorted.reserve(data.size());
    while (!h.empty()) {
        sorted.push_back(h.pop());
    }

    if (totalComparisons != nullptr) {
        *totalComparisons = h.getComparisons();
    }
    return sorted;
}

#endif // HEAP_H