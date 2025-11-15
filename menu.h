#ifndef LISTADINAMICA1_MENU_H
#define LISTADINAMICA1_MENU_H

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#include "administrador.h"
#include "civilizacion.h"
#include "Aldeano.h"
#include "Barco.h"
#include "guerrero.h"

using namespace std;

inline int leerEntero(const string& prompt) {
    while (true) {
        cout << prompt;
        int v;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        cout << "Entrada invalida. Intenta de nuevo.\n";
        cin.clear();
        cin.ignore(::numeric_limits<::streamsize>::max(), '\n');
    }
}

inline string leerLinea(const ::string& prompt) {
    cout << prompt;
    string s;
    getline(::cin, s);
    return s;
}

inline Civilizacion leerCivilizacion() {
    Civilizacion c;
    c.setNombre(leerLinea("Nombre: "));
    c.setX((int)leerEntero("Ubicacion x (entero): "));
    c.setY((int)leerEntero("Ubicacion y (entero): "));
    c.setPuntuacion((int)leerEntero("Puntuacion (entero): "));
    return c;
}

inline Aldeano capturarAldeano() {
    string nombre; int edad; char genero; int salud;
    nombre = leerLinea("Nombre: ");
    edad   = leerEntero("Edad: ");
    cout << "Genero (M/F): ";
    cin >> genero;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    salud  = leerEntero("Salud (0..100): ");
    return Aldeano(nombre, edad, genero, salud);
}

inline double leerDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double v;
        if (std::cin >> v) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        std::cout << "Entrada invalida. Intenta de nuevo.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

inline Barco* capturarBarco() {
    std::string id;
    double combustible, velocidad, armadura;
    
    id = leerLinea("ID del barco: ");
    combustible = leerDouble("Combustible (0.0-100.0): ");
    velocidad = leerDouble("Velocidad (0.0-14.0): ");
    armadura = leerDouble("Armadura (0.0-100.0): ");
    
    Barco* b = new Barco(id, combustible, velocidad, armadura);
    return b;
}

inline Guerrero capturarGuerrero() {
    std::string id;
    int salud;
    double fuerza, escudo;
    int tipoOp;
    
    id = leerLinea("ID del guerrero: ");
    salud = leerEntero("Salud (0-100): ");
    fuerza = leerDouble("Fuerza (0.0-60.0): ");
    escudo = leerDouble("Escudo (0.0-30.0): ");
    
    std::cout << "Tipo de guerrero:\n"
         << "1) Lancero\n"
         << "2) Arquero\n"
         << "3) Paladin\n"
         << "4) Caballero\n";
    tipoOp = leerEntero("Opcion: ");
    
    TipoGuerrero tipo;
    switch(tipoOp) {
        case 1: tipo = TipoGuerrero::LANCERO; break;
        case 2: tipo = TipoGuerrero::ARQUERO; break;
        case 3: tipo = TipoGuerrero::PALADIN; break;
        case 4: tipo = TipoGuerrero::CABALLERO; break;
        default: tipo = TipoGuerrero::LANCERO;
    }
    
    return Guerrero(id, salud, fuerza, escudo, tipo);
}

inline void imprimirResumen(const Administrador& adm) {
    const int WN = 22, WX = 8, WY = 8, WP = 12;

    cout << "\n"
         << left
         << setw(WN) << "Nombre"
         << setw(WX) << "x"
         << setw(WY) << "y"
         << setw(WP) << "Puntuacion" << "\n";

    cout << setw(WN) << string(WN-1,'-')
         << setw(WX) << string(WX-1,'-')
         << setw(WY) << string(WY-1,'-')
         << setw(WP) << string(WP-1,'-') << "\n";

    const auto& lista = adm.getCivilizaciones();
    size_t n = adm.total();

    for (size_t i = 0; i < n; ++i) {
        const Civilizacion& c = lista[i];
        cout << left
             << setw(WN) << c.getNombre()
             << setw(WX) << c.getX()
             << setw(WY) << c.getY()
             << setw(WP) << c.getPuntuacion()
             << "\n";
    }
    if (n == 0) cout << "(sin civilizaciones)\n";
    cout << "\n";
}

inline void submenuBarco(Barco* barco) {
    while (true) {
        cout << "\n== Submenu Barco '" << barco->getId() << "' ==\n"
             << "1) Agregar guerrero (apilar)\n"
             << "2) Eliminar guerrero (desapilar)\n"
             << "3) Mostrar ultimo guerrero\n"
             << "4) Mostrar todos los guerreros\n"
             << "0) Volver\n"
             << "Opcion: ";
        
        int op;
        if (!(cin >> op)) { cin.clear(); cin.ignore(1<<20, '\n'); continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (op == 0) break;

        switch (op) {
            case 1: {
                cout << "\n-- Agregar Guerrero --\n";
                Guerrero g = capturarGuerrero();
                barco->apilarGuerrero(g);
                cout << "Guerrero agregado al barco.\n";
            } break;
            
            case 2: {
                if (barco->cantidadGuerreros() == 0) {
                    cout << "El barco no tiene guerreros.\n";
                } else {
                    barco->desapilarGuerrero();
                    cout << "Guerrero eliminado del barco.\n";
                }
            } break;
            
            case 3: {
                Guerrero* ultimo = barco->ultimoGuerrero();
                if (ultimo) {
                    cout << "Ultimo guerrero:\n" << *ultimo << "\n";
                } else {
                    cout << "El barco no tiene guerreros.\n";
                }
            } break;
            
            case 4: {
                cout << "\n-- Mostrar todos los guerreros --\n";
                barco->getGuerreros().mostrarTodos();
            } break;
            
            default: break;
        }
    }
}

inline void submenuBarcos(Civilizacion& civ) {
    while (true) {
        cout << "\n== Gestion de Barcos - '" << civ.getNombre() << "' ==\n"
             << "1) Agregar barco al puerto\n"
             << "2) Mostrar todos los barcos\n"
             << "3) Buscar barco por ID\n"
             << "4) Eliminar primer barco\n"
             << "5) Eliminar ultimo barco\n"
             << "0) Volver\n"
             << "Opcion: ";
        
        int op;
        if (!(cin >> op)) { cin.clear(); cin.ignore(1<<20, '\n'); continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (op == 0) break;

        switch (op) {
            case 1: {
                cout << "\n-- Agregar Barco --\n";
                Barco* b = capturarBarco();
                civ.agregarBarco(b);
                cout << "Barco agregado al puerto.\n";
            } break;
            
            case 2: {
                cout << "\n-- Barcos en el puerto --\n";
                civ.mostrarBarcosTabla(cout);
            } break;
            
            case 3: {
                string id = leerLinea("ID del barco a buscar: ");
                Barco* encontrado = civ.buscarBarco(id);
                if (encontrado) {
                    cout << "Barco encontrado:\n" << *encontrado << "\n";
                    submenuBarco(encontrado);
                } else {
                    cout << "Barco no encontrado.\n";
                }
            } break;
            
            case 4: {
                if (civ.eliminarBarcoInicio()) {
                    cout << "Primer barco eliminado.\n";
                } else {
                    cout << "No hay barcos en el puerto.\n";
                }
            } break;
            
            case 5: {
                if (civ.eliminarBarcoFinal()) {
                    cout << "Ultimo barco eliminado.\n";
                } else {
                    cout << "No hay barcos en el puerto.\n";
                }
            } break;
            
            default: break;
        }
    }
}

inline void submenuCivilizacion(Civilizacion& c) {
    while (true) {
        cout << "\n== Submenu de '" << c.getNombre() << "' ==\n"
             << "1) Agregar aldeano al INICIO (+100)\n"
             << "2) Agregar aldeano al FINAL  (+100)\n"
             << "3) Eliminar PRIMER aldeano\n"
             << "4) Eliminar ULTIMO aldeano\n"
             << "5) Buscar aldeano (por nombre)\n"
             << "6) Modificar aldeano (por nombre)\n"
             << "7) Mostrar aldeanos (tabla)\n"
             << "8) Gestionar barcos del puerto\n"
             << "0) Volver\n"
             << "Opcion: ";
        int op;
        if (!(cin >> op)) { cin.clear(); cin.ignore(1<<20, '\n'); continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (op == 0) break;

        switch (op) {
            case 1: {
                cout << "\n-- Alta INICIO --\n";
                Aldeano a = capturarAldeano();
                c.agregarAldeanoInicio(a);
                cout << "Aldeano agregado. Puntaje: " << c.getPuntuacion() << "\n";
            } break;
            case 2: {
                cout << "\n-- Alta FINAL --\n";
                Aldeano a = capturarAldeano();
                c.agregarAldeanoFinal(a);
                cout << "Aldeano agregado. Puntaje: " << c.getPuntuacion() << "\n";
            } break;
            case 3: {
                cout << (c.eliminarAldeanoPrimero() ? "Eliminado.\n" : "Lista vacia.\n");
            } break;
            case 4: {
                cout << (c.eliminarAldeanoUltimo() ? "Eliminado.\n" : "Lista vacia.\n");
            } break;
            case 5: {
                string nombre = leerLinea("Nombre a buscar: ");
                Aldeano* p = c.buscarAldeano(nombre);
                if (p) cout << "Encontrado: " << *p << "\n";
                else   cout << "No encontrado.\n";
            } break;
            case 6: {
                string nombre = leerLinea("Nombre a modificar: ");
                Aldeano* p = c.buscarAldeano(nombre);
                if (!p) { cout << "No encontrado.\n"; break; }
                cout << "Actual: " << *p << "\n";
                while (true) {
                    cout << "  1) nombre  2) edad  3) genero  4) salud  0) salir\n  Opcion: ";
                    int m; if (!(cin >> m)) { cin.clear(); cin.ignore(1<<20, '\n'); continue; }
                    cin.ignore(1<<20, '\n');
                    if (m == 0) break;
                    switch (m) {
                        case 1: { string v = leerLinea("Nuevo nombre: "); p->setNombre(v);} break;
                        case 2: { int v = leerEntero("Nueva edad: ");       p->setEdad(v);} break;
                        case 3: { char v; cout << "Genero: "; cin >> v; cin.ignore(1<<20,'\n'); p->setGenero(v);} break;
                        case 4: { int v = leerEntero("Salud: ");             p->setSalud(v);} break;
                        default: break;
                    }
                    cout << "Modificado: " << *p << "\n";
                }
            } break;
            case 7: {
                cout << "\n";
                c.mostrarAldeanosTabla(cout);
            } break;
            case 8: {
                submenuBarcos(c);
            } break;
            default: break;
        }
    }
}

inline void run_menu(Administrador& admin) {
    while (true) {
        cout << "\n===== MENU =====\n"
             << "1) Agregar al final\n"
             << "2) Agregar al inicio\n"
             << "3) Insertar en posicion\n"
             << "4) Eliminar al final\n"
             << "5) Eliminar al inicio\n"
             << "6) Eliminar en posicion\n"
             << "7) Total\n"
             << "8) Resumen (tabla)\n"
             << "9) Buscar civilizacion por nombre\n"
             << "0) Salir\n";

        int op = (int)leerEntero("Opcion: ");
        cout << "\n";

        switch (op) {
            case 1:
                cout << "== Agregar al final ==\n";
                admin.agregar_final(leerCivilizacion());
                cout << "Agregada.\n"; break;
            case 2:
                cout << "== Agregar al inicio ==\n";
                admin.agregar_inicio(leerCivilizacion());
                cout << "Agregada.\n"; break;
            case 3: {
                cout << "== Insertar en posicion ==\n";
                Civilizacion c = leerCivilizacion();
                size_t pos = (size_t)leerEntero("Posicion (0..total): ");
                admin.agregar(c, pos);
                cout << "Insertada en " << pos << ".\n"; break;
            }
            case 4:
                if (admin.total() == 0) ::cout << "No hay elementos.\n";
                else { admin.eliminar_final(); ::cout << "Eliminada.\n"; }
                break;
            case 5:
                if (admin.total() == 0) ::cout << "No hay elementos.\n";
                else { admin.eliminar_inicio(); ::cout << "Eliminada.\n"; }
                break;
            case 6:
                if (admin.total() == 0) ::cout << "No hay elementos.\n";
                else {
                    size_t pos = (size_t)leerEntero("Posicion (0..total-1): ");
                    admin.eliminar(pos);
                    cout << "Eliminada posicion " << pos << ".\n";
                }
                break;
            case 7:
                cout << "Total: " << admin.total() << "\n"; break;
            case 8:
                cout << "== Resumen ==\n"; imprimirResumen(admin); break;

            case 9: {
                if (admin.total() == 0) { cout << "No hay civilizaciones.\n"; break; }
                string nombre = leerLinea("Nombre de la civilizacion: ");

                auto& lista = admin.getCivilizaciones();
                int idx = -1;
                for (size_t i = 0; i < admin.total(); ++i) {
                    if (lista[i].getNombre() == nombre) { idx = (int)i; break; }
                }

                if (idx < 0) {
                    cout << "No encontrada.\n";
                } else {
                    Civilizacion& ref = lista[(size_t)idx];
                    submenuCivilizacion(ref);
                }

            } break;

            case 0:
                cout << "Saliendo...\n"; return;

            default:
                cout << "Opcion no valida.\n"; break;
        }
    }
}

inline void run_menu() {
    Administrador admin(leerLinea("Usuario administrador: "));
    run_menu(admin);
}

#endif