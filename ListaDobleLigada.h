#ifndef LISTADOBLELIGADA_H
#define LISTADOBLELIGADA_H

#include <iostream>
#include <stdexcept>

using namespace std;

template<typename T>
class ListaDobleLigada {
    struct Node {
        T dato;
        Node* sig;
        Node* ant;

        explicit Node(const T& dato) : dato(dato), sig(nullptr), ant(nullptr) {}
    };

    Node* inicio;
    Node* fin;
    size_t contador;

public:
    ListaDobleLigada() : inicio(nullptr), fin(nullptr), contador(0) {}
    
    ~ListaDobleLigada() {
        while (!vacia()) {
            eliminar_inicio();
        }
    }

    void agregar_inicio(const T& dato) {
        Node* nuevo = new Node(dato);
        if (vacia()) {
            inicio = fin = nuevo;
        } else {
            nuevo->sig = inicio;
            inicio->ant = nuevo;
            inicio = nuevo;
        }
        ++contador;
    }

    void agregar_final(const T& dato) {
        Node* nuevo = new Node(dato);
        if (vacia()) {
            inicio = fin = nuevo;
        } else {
            fin->sig = nuevo;
            nuevo->ant = fin;
            fin = nuevo;
        }
        ++contador;
    }

    void eliminar_inicio() {
        if (vacia()) {
            cout << "Lista vacia, no se puede eliminar" << endl;
            return;
        }
        Node* temp = inicio;
        if (inicio == fin) { // solo un nodo
            inicio = fin = nullptr;
        } else {
            inicio = inicio->sig;
            inicio->ant = nullptr;
        }
        delete temp;
        --contador;
    }

    void eliminar_final() {
        if (vacia()) {
            cout << "Lista vacia, no se puede eliminar" << endl;
            return;
        }
        Node* temp = fin;
        if (inicio == fin) { // solo un nodo
            inicio = fin = nullptr;
        } else {
            fin = fin->ant;
            fin->sig = nullptr;
        }
        delete temp;
        --contador;
    }

    [[nodiscard]] size_t size() const { return contador; }
    bool vacia() const { return inicio == nullptr; }

    T& operator[](size_t posicion) {
        if (posicion >= contador) throw out_of_range("Posicion fuera de rango");
        
        if (posicion < contador / 2) {
            Node* temp = inicio;
            for (size_t i = 0; i < posicion; ++i) {
                temp = temp->sig;
            }
            return temp->dato;
        } else {
            Node* temp = fin;
            for (size_t i = contador - 1; i > posicion; --i) {
                temp = temp->ant;
            }
            return temp->dato;
        }
    }

    const T& operator[](size_t posicion) const {
        if (posicion >= contador) throw out_of_range("Posicion fuera de rango");
        
        if (posicion < contador / 2) {
            Node* temp = inicio;
            for (size_t i = 0; i < posicion; ++i) {
                temp = temp->sig;
            }
            return temp->dato;
        } else {
            Node* temp = fin;
            for (size_t i = contador - 1; i > posicion; --i) {
                temp = temp->ant;
            }
            return temp->dato;
        }
    }

    void print() const {
        Node* temp = inicio;
        while (temp != nullptr) {
            cout << temp->dato;
            if (temp->sig != nullptr) cout << " <-> ";
            temp = temp->sig;
        }
        cout << endl;
    }

    void print_reverso() const {
        Node* temp = fin;
        while (temp != nullptr) {
            cout << temp->dato;
            if (temp->ant != nullptr) cout << " <-> ";
            temp = temp->ant;
        }
        cout << endl;
    }
};

#endif // LISTADOBLELIGADA_H