#ifndef BARCO_H
#define BARCO_H

#include <iostream>
#include <string>
#include "pila.h"
#include "guerrero.h"

using namespace std;

class Barco {
private:
    string id;
    double combustible;
    double velocidad;
    double armadura;
    Pila<Guerrero> guerreros;

public:
    Barco() = default;
    
    Barco(const string& id, double combustible, double velocidad, double armadura) {
        this->id = id;
        setCombustible(combustible);
        setVelocidad(velocidad);
        setArmadura(armadura);
    }

    string getId() const { return id; }
    double getCombustible() const { return combustible; }
    double getVelocidad() const { return velocidad; }
    double getArmadura() const { return armadura; }
    Pila<Guerrero>& getGuerreros() { return guerreros; }
    const Pila<Guerrero>& getGuerreros() const { return guerreros; }

    void setId(const string& id) { this->id = id; }
    
    void setCombustible(double combustible) {
        if (combustible >= 0.0 && combustible <= 100.0) {
            this->combustible = combustible;
        }
    }
    
    void setVelocidad(double velocidad) {
        if (velocidad >= 0.0 && velocidad <= 14.0) {
            this->velocidad = velocidad;
        }
    }
    
    void setArmadura(double armadura) {
        if (armadura >= 0.0 && armadura <= 100.0) {
            this->armadura = armadura;
        }
    }

    void apilarGuerrero(const Guerrero& g) {
        guerreros.push(g);
    }
    
    void desapilarGuerrero() {
        guerreros.pop();
    }
    
    Guerrero* ultimoGuerrero() {
        return guerreros.top();
    }

    size_t cantidadGuerreros() const {
        return guerreros.size();
    }

    friend ostream& operator<<(ostream& os, const Barco& b) {
        os << "Barco(id=" << b.id 
           << ", combustible=" << b.combustible 
           << ", velocidad=" << b.velocidad 
           << ", armadura=" << b.armadura 
           << ", guerreros=" << b.cantidadGuerreros() << ")";
        return os;
    }
};

#endif