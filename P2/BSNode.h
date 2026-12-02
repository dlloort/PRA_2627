#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T>
class BSNode {
public:
    T elem;              // elemento almacenado
    BSNode<T>* left;     // hijo izquierdo
    BSNode<T>* right;    // hijo derecho

    BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr) {
        this->elem = elem;
        this->left = left;
        this->right = right;
    }

    // Basta con mostrar elem
    friend std::ostream& operator<<(std::ostream& out, const BSNode<T>& bsn) {
        out << bsn.elem;
        return out;
    }
};

#endif
