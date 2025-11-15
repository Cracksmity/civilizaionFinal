#ifndef GUERRERO_H
#define GUERRERO_H

#include <iostream>
#include <string>

using namespace std;

enum class TipoGuerrero {
    LANCERO,
    ARQUERO,
    PALADIN,
    CABALLERO
};

class Guerrero {
private:
    string id;
    int salud;
    double fuerza;
    double escudo;
    TipoGuerrero tipo;

public:
    Guerrero() = default;
    
    Guerrero(const string& id, int salud, double fuerza, double escudo, TipoGuerrero tipo) {
        this->id = id;
        setSalud(salud);
        setFuerza(fuerza);
        setEscudo(escudo);
        this->tipo = tipo;
    }

    string getId() const { return id; }
    int getSalud() const { return salud; }
    double getFuerza() const { return fuerza; }
    double getEscudo() const { return escudo; }
    TipoGuerrero getTipo() const { return tipo; }

    void setId(const string& id) { this->id = id; }
    
    void setSalud(int salud) {
        if (salud >= 0 && salud <= 100) {
            this->salud = salud;
        }
    }
    
    void setFuerza(double fuerza) {
        if (fuerza >= 0.0 && fuerza <= 60.0) {
            this->fuerza = fuerza;
        }
    }
    
    void setEscudo(double escudo) {
        if (escudo >= 0.0 && escudo <= 30.0) {
            this->escudo = escudo;
        }
    }
    
    void setTipo(TipoGuerrero tipo) { this->tipo = tipo; }

    string tipoToString() const {
        switch(tipo) {
            case TipoGuerrero::LANCERO: return "Lancero";
            case TipoGuerrero::ARQUERO: return "Arquero";
            case TipoGuerrero::PALADIN: return "Paladin";
            case TipoGuerrero::CABALLERO: return "Caballero";
            default: return "Desconocido";
        }
    }

    friend ostream& operator<<(ostream& os, const Guerrero& g) {
        os << "Guerrero(id=" << g.id 
           << ", salud=" << g.salud 
           << ", fuerza=" << g.fuerza 
           << ", escudo=" << g.escudo 
           << ", tipo=" << g.tipoToString() << ")";
        return os;
    }
};

#endif