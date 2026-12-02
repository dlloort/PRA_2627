#ifndef NODE_H
#define NODE_H

#include <ostream>

template <typename T>
class Node {
public:
    T data;          // elemento almacenado
    Node<T>* next;   // puntero al siguiente nodo (nullptr si es el último)

    // Constructor: si no se pasa next, vale nullptr
    Node(T data, Node<T>* next = nullptr) {
        this->data = data;
        this->next = next;
    }

    // Imprime solo el dato del nodo
    friend std::ostream& operator<<(std::ostream& out, const Node<T>& node) {
        out << node.data;
        return out;
    }
};

#endif
