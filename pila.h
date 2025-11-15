#ifndef PILA_H
#define PILA_H

#include <iostream>
#include <iomanip>
#include "ListaDobleLigada.h"
#include "guerrero.h"

using namespace std;

template<typename T>
class Pila {
private:
    ListaDobleLigada<T> lista;

public:
    Pila() = default;
    
    ~Pila() {

    }

    void push(const T& dato) {
        lista.agregar_final(dato);
    }

    void pop() {
        if (!empty()) {
            lista.eliminar_final();
        }
    }

    T* top() {
        if (empty()) {
            return nullptr;
        }
        return &lista[lista.size() - 1];
    }

    bool empty() const {
        return lista.vacia();
    }

    size_t size() const {
        return lista.size();
    }

    void mostrarTodos() const {
        if (empty()) {
            cout << "La pila está vacía\n";
            return;
        }
        
        cout << "=== Guerreros en el barco (desde el tope) ===\n";
        cout << left 
             << setw(15) << "ID"
             << setw(8) << "Salud"
             << setw(8) << "Fuerza"
             << setw(8) << "Escudo"
             << setw(12) << "Tipo" << "\n";
        cout << string(50, '-') << "\n";
        
        for (int i = lista.size() - 1; i >= 0; --i) {
            const Guerrero& g = lista[i];
            cout << left
                 << setw(15) << g.getId()
                 << setw(8) << g.getSalud()
                 << setw(8) << g.getFuerza()
                 << setw(8) << g.getEscudo()
                 << setw(12) << g.tipoToString() << "\n";
        }
        cout << "Total: " << size() << " guerreros\n";
    }

    void imprimir() const {
        if (empty()) {
            cout << "Pila vacia\n";
            return;
        }
        
        cout << "Contenido de la pila (desde el tope):\n";
        for (int i = lista.size() - 1; i >= 0; --i) {
            cout << "[" << i << "] " << lista[i] << "\n";
        }
    }
};

#endif