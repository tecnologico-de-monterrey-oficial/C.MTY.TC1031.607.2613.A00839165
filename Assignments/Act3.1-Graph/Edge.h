#pragma once
#include <iostream>

template <class T>
struct Edge {
    T source;
    T target;
    int weight;

    Edge() : source(T()), target(T()), weight(0) {}
    Edge(T s, T t, int w) : source(s), target(t), weight(w) {}

    bool operator==(const Edge<T>& other) const {
        return source == other.source && target == other.target;
    }
};