// Diego Contreras
// A00845716
#pragma once

// Un arco (arista) del grafo: sale de source, llega a target y cuesta weight.
// Con el template los vertices pueden ser de cualquier tipo (string, int, char...).
template <typename T>
struct Edge {
    T source;
    T target;
    int weight;
    Edge() : source(), target(), weight(0) {}
    Edge(T source, T target, int weight) : source(source), target(target), weight(weight) {}
};
