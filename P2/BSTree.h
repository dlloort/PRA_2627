#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
private:
    int nelem;          // nº de elementos
    BSNode<T>* root;    // raíz

    // Busca e en el subárbol n
    BSNode<T>* search(BSNode<T>* n, T e) const {
        if (n == nullptr)
            throw std::runtime_error("Element not found!");
        if (e < n->elem)
            return search(n->left, e);
        else if (e > n->elem)
            return search(n->right, e);
        else
            return n;
    }

    // Inserta e en el subárbol n y devuelve la nueva raíz del subárbol
    BSNode<T>* insert(BSNode<T>* n, T e) {
        if (n == nullptr)
            return new BSNode<T>(e);
        if (e < n->elem)
            n->left = insert(n->left, e);
        else if (e > n->elem)
            n->right = insert(n->right, e);
        else
            throw std::runtime_error("Duplicated element!");
        return n;
    }

    // Recorrido inorden: izquierda, nodo, derecha
    void print_inorder(std::ostream& out, BSNode<T>* n) const {
        if (n != nullptr) {
            print_inorder(out, n->left);
            out << n->elem << " ";
            print_inorder(out, n->right);
        }
    }

    // Máximo: el nodo más a la derecha
    T max(BSNode<T>* n) const {
        if (n == nullptr)
            throw std::runtime_error("Element not found!");
        if (n->right != nullptr)
            return max(n->right);
        return n->elem;
    }

    // Elimina el máximo del subárbol n
    BSNode<T>* remove_max(BSNode<T>* n) {
        if (n->right == nullptr) {
            BSNode<T>* l = n->left;
            delete n;
            return l;
        }
        n->right = remove_max(n->right);
        return n;
    }

    // Elimina e del subárbol n
    BSNode<T>* remove(BSNode<T>* n, T e) {
        if (n == nullptr)
            throw std::runtime_error("Element not found!");
        if (e < n->elem) {
            n->left = remove(n->left, e);
        } else if (e > n->elem) {
            n->right = remove(n->right, e);
        } else {
            if (n->left != nullptr && n->right != nullptr) {
                // 2 hijos: se sustituye por el máximo del subárbol izquierdo
                n->elem = max(n->left);
                n->left = remove_max(n->left);
            } else {
                // 0 o 1 hijo: el hijo ocupa su lugar
                BSNode<T>* aux = (n->left != nullptr) ? n->left : n->right;
                delete n;
                return aux;
            }
        }
        return n;
    }

    // Libera todos los nodos (postorden)
    void delete_cascade(BSNode<T>* n) {
        if (n != nullptr) {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

public:
    BSTree() {
        root = nullptr;
        nelem = 0;
    }

    ~BSTree() {
        delete_cascade(root);
    }

    int size() const {
        return nelem;
    }

    T search(T e) const {
        return search(root, e)->elem;
    }

    T operator[](T e) const {
        return search(e);
    }

    void insert(T e) {
        root = insert(root, e);
        nelem++;      // si hubo excepción no se llega aquí
    }

    void remove(T e) {
        root = remove(root, e);
        nelem--;
    }

    friend std::ostream& operator<<(std::ostream& out, const BSTree<T>& bst) {
        bst.print_inorder(out, bst.root);
        return out;
    }
};

#endif
