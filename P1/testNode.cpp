#include <iostream>
#include "Node.h"

int main() {
    Node<char>* first = nullptr;

    // Anteponer 'A', 'R' y 'P' (cada nuevo nodo apunta al anterior primero)
    first = new Node<char>('A', first);
    first = new Node<char>('R', first);
    first = new Node<char>('P', first);

    // Recorrer e imprimir
    std::cout << "Secuencia: ";
    Node<char>* aux = first;
    while (aux != nullptr) {
        std::cout << *aux << " ";
        aux = aux->next;
    }
    std::cout << std::endl;

    // Liberar memoria
    while (first != nullptr) {
        Node<char>* sig = first->next;
        delete first;
        first = sig;
    }

    return 0;
}
