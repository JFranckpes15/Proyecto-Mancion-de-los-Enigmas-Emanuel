#ifdef ADMINOB_H
#define ADMINOMB_H

#include "objetos.h"

struct NodoObjeto{
    Objetos *objeto;

    short int habitacion;
    short int x;
    short int y;

    bool EnElEsenario;

    NodoObjeto *siguiente;
};

class AdministradorDeObjetos{
    /*ATRIBUTOS*/
private:
    NodoObejeto *inicio;
    int cantidadDeObjetos;

    AdministradorObjetos(const AdministradorObjetos &);
    AdministradorObjetos &operator=(const AdministradorObjetos &);

    bool ObjetoRegistrado(const Objetos *objeto){
        NodoObjeto *auxiliar = inicio;
        while (auxiliar != nullptr){
            if (auxiliar->objeto == objeto)
                return true;

            auxiliar = auxiliar->siguiente;
        }

        return false;
    }

    bool posicionOcupada(short int habitacion, short int x, short int y) const{
        NodoObjeto auxiliar = inicio;

        while (auxiliar != nullptr){
            if (auxilia->EnElEsenario && auxiliar->habitacion == habitacion && auxiliar->x == x, auxiliar->y == y)
                return true;
        }

        return false;
    }

public:
    AdministradorObjetos() : inicio(nullptr), cantidadDeObjetos(0) {}

    inline int getCantidadDeObjetos() { return cantidadDeObjetos; }

    bool registrarObjeto(Objetos *objeto, short int habitacion, short int x, short int y){

        if (objeto == nullptr)
            return false;

        if (objetoRegistrado(objeto))
            return false;

        if (objeto->getCantidadObjetos() <= 0)
            return false;

        if (habitacion <= 0 || habitacion >= 20)
            return false;

        if (x < 0 || y < 0)
            return false;

        if (posicionOcupada(habitacion, x, y))
            return false;

        NodoObjeto *nuevo = new NodoObjeto;

        nuevo->objeto = objeto;
        nuevo->habitacion = habitacion;
        nuevo->x = x;
        nuevo->y = y;
        nuevo->enEscenario = true;

        nuevo->siguiente = inicio;
        inicio = nuevo;

        cantidadObjetos++;

        return true;
    }

    ~AdministradorObjetos(){

        NodoObjeto *auxiliar;

        while (inicio != nullptr){

            auxiliar = inicio;
            inicio = inicio->siguiente;

            delete auxiliar->objeto;
            delete auxiliar;
        }
    }
};

#endif