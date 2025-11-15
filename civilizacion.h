#ifndef CIVILIZACION_H_INCLUDED
#define CIVILIZACION_H_INCLUDED

#include <iostream>
#include <string>
#include <iomanip>
#include "ListaLigada.h"
#include "ListaDobleLigada.h"  
#include "Aldeano.h"
#include "Barco.h"             

using namespace std;

class Civilizacion {
private:
    string nombre;
    int x{};
    int y{};
    int puntuacion{};

    ListaLigada<Aldeano> aldeanos_;
    ListaDobleLigada<Barco*> puerto;  

public:
    Civilizacion() = default;
    Civilizacion(const string& nombre, int x, int y, int puntuacion) {
        Civilizacion::nombre = nombre;
        Civilizacion::x = x;
        Civilizacion::y = y;
        Civilizacion::puntuacion = puntuacion;
    }

    ~Civilizacion() {
        for (size_t i = 0; i < puerto.size(); ++i) {
            delete puerto[i];
        }
    }

    void setNombre(const string& valor) { nombre = valor; }
    [[nodiscard]] const string& getNombre() const { return nombre; }

    void setX(int valor) { x = valor; }
    [[nodiscard]] int getX() const { return x; }

    void setY(int valor) { y = valor; }
    [[nodiscard]] int getY() const { return y; }

    void setPuntuacion(int valor) { puntuacion = valor; }
    [[nodiscard]] int getPuntuacion() const { return puntuacion; }

    void agregarAldeanoInicio(const Aldeano& a) {
        aldeanos_.agregar_inicio(a);
        puntuacion += 100;
    }
    
    void agregarAldeanoFinal(const Aldeano& a) {
        aldeanos_.agregar_final(a);
        puntuacion += 100;
    }

    bool eliminarAldeanoPrimero() {
        if (aldeanos_.size() == 0) return false;
        aldeanos_.eliminar_inicio();
        return true;
    }
    
    bool eliminarAldeanoUltimo() {
        if (aldeanos_.size() == 0) return false;
        aldeanos_.eliminar_final();
        return true;
    }

    [[nodiscard]] size_t totalAldeanos() const { return aldeanos_.size(); }

    [[nodiscard]] int indiceAldeanoPorNombre(const std::string& nombre) const {
        for (size_t i = 0; i < aldeanos_.size(); ++i) {
            if (aldeanos_[i].getNombre() == nombre) return static_cast<int>(i);
        }
        return -1;
    }

    Aldeano* buscarAldeano(const std::string& nombre) {
        int idx = indiceAldeanoPorNombre(nombre);
        if (idx < 0) return nullptr;
        return &aldeanos_[static_cast<size_t>(idx)];
    }

    template <typename Ostream>
    void mostrarAldeanosTabla(Ostream& os) const {
        os << std::left
           << std::setw(20) << "Nombre"
           << std::setw(6)  << "Edad"
           << std::setw(8)  << "Genero"
           << std::setw(7)  << "Salud" << '\n';
        os << std::string(20+6+8+7, '-') << '\n';
        for (size_t i = 0; i < aldeanos_.size(); ++i) {
            const auto& a = aldeanos_[i];
            os << std::left
               << std::setw(20) << a.getNombre()
               << std::setw(6)  << a.getEdad()
               << std::setw(8)  << a.getGenero()
               << std::setw(7)  << a.getSalud() << '\n';
        }
    }

    void agregarBarco(Barco* b) {
        puerto.agregar_final(b);
    }

    bool eliminarBarcoInicio() {
        if (puerto.size() == 0) return false;
        Barco* barco = puerto[0];
        puerto.eliminar_inicio();
        delete barco;
        return true;
    }
 
    bool eliminarBarcoFinal() {
        if (puerto.size() == 0) return false;
        Barco* barco = puerto[puerto.size() - 1];
        puerto.eliminar_final();
        delete barco;
        return true;
    }

    Barco* buscarBarco(const string& id) {
        for (size_t i = 0; i < puerto.size(); ++i) {
            if (puerto[i]->getId() == id) {
                return puerto[i];
            }
        }
        return nullptr;
    }


    template <typename Ostream>
    void mostrarBarcosTabla(Ostream& os) const {
        const int WID = 15, WCOM = 12, WVEL = 10, WARM = 10, WGUER = 12;

        os << left
           << setw(WID) << "ID"
           << setw(WCOM) << "Combustible"
           << setw(WVEL) << "Velocidad"
           << setw(WARM) << "Armadura"
           << setw(WGUER) << "Guerreros" << "\n";

        os << setw(WID) << string(WID-1, '-')
           << setw(WCOM) << string(WCOM-1, '-')
           << setw(WVEL) << string(WVEL-1, '-')
           << setw(WARM) << string(WARM-1, '-')
           << setw(WGUER) << string(WGUER-1, '-') << "\n";

        for (size_t i = 0; i < puerto.size(); ++i) {
            const Barco* b = puerto[i];
            os << left
               << setw(WID) << b->getId()
               << setw(WCOM) << b->getCombustible()
               << setw(WVEL) << b->getVelocidad()
               << setw(WARM) << b->getArmadura()
               << setw(WGUER) << b->cantidadGuerreros() << "\n";
        }
    }

    [[nodiscard]] size_t totalBarcos() const { return puerto.size(); }

    friend std::ostream& operator<<(std::ostream& os, const Civilizacion& c) {
        return os << "Civilizacion{nombre=" << c.nombre
                  << ", x=" << c.x << ", y=" << c.y
                  << ", puntaje=" << c.puntuacion
                  << ", #aldeanos=" << c.aldeanos_.size()
                  << ", #barcos=" << c.puerto.size() << "}";
    }
};

#endif // CIVILIZACION_H_INCLUDED