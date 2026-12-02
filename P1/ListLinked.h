#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {
private:
    Node<T>* first;   // primer nodo de la secuencia
    int n;            // número de elementos

public:
    ListLinked();
    ~ListLinked();

    void insert(int pos, T e) override;
    void append(T e) override;
    void prepend(T e) override;
    T remove(int pos) override;
    T get(int pos) override;
    int search(T e) override;
    bool empty() override;
    int size() override;

    T operator[](int pos);

    friend std::ostream& operator<<(std::ostream& out, const ListLinked<T>& list) {
        out << "List => [";
        Node<T>* aux = list.first;
        while (aux != nullptr) {
            out << std::endl << " " << aux->data;
            aux = aux->next;
        }
        out << std::endl << "]";
        return out;
    }
};

// Constructor: lista vacía
template <typename T>
ListLinked<T>::ListLinked() {
    first = nullptr;
    n = 0;
}

// Destructor: guarda el siguiente, libera el actual, avanza
template <typename T>
ListLinked<T>::~ListLinked() {
    while (first != nullptr) {
        Node<T>* aux = first->next;
        delete first;
        first = aux;
    }
}

// Inserta e en pos. pos válida: [0, n]
template <typename T>
void ListLinked<T>::insert(int pos, T e) {
    if (pos < 0 || pos > n)
        throw std::out_of_range("Posición inválida!");
    if (pos == 0) {
        first = new Node<T>(e, first);          // nuevo primer nodo
    } else {
        Node<T>* prev = first;
        for (int i = 0; i < pos - 1; i++)       // avanzar hasta el nodo anterior a pos
            prev = prev->next;
        prev->next = new Node<T>(e, prev->next);
    }
    n++;
}

template <typename T>
void ListLinked<T>::append(T e) {
    insert(n, e);
}

template <typename T>
void ListLinked<T>::prepend(T e) {
    insert(0, e);
}

// Elimina y devuelve el elemento de pos. pos válida: [0, n-1]
template <typename T>
T ListLinked<T>::remove(int pos) {
    if (pos < 0 || pos >= n)
        throw std::out_of_range("Posición inválida!");
    Node<T>* aux;
    if (pos == 0) {
        aux = first;
        first = first->next;
    } else {
        Node<T>* prev = first;
        for (int i = 0; i < pos - 1; i++)
            prev = prev->next;
        aux = prev->next;                // nodo a borrar
        prev->next = aux->next;          // saltárselo
    }
    T e = aux->data;
    delete aux;
    n--;
    return e;
}

// Devuelve el elemento de pos (recorre la lista: O(n))
template <typename T>
T ListLinked<T>::get(int pos) {
    if (pos < 0 || pos >= n)
        throw std::out_of_range("Posición inválida!");
    Node<T>* aux = first;
    for (int i = 0; i < pos; i++)
        aux = aux->next;
    return aux->data;
}

template <typename T>
int ListLinked<T>::search(T e) {
    Node<T>* aux = first;
    int pos = 0;
    while (aux != nullptr) {
        if (aux->data == e)
            return pos;
        aux = aux->next;
        pos++;
    }
    return -1;
}

template <typename T>
bool ListLinked<T>::empty() {
    return n == 0;
}

template <typename T>
int ListLinked<T>::size() {
    return n;
}

// Igual que get
template <typename T>
T ListLinked<T>::operator[](int pos) {
    return get(pos);
}

#endif
