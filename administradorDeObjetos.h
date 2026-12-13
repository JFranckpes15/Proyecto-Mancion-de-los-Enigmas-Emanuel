#ifndef ADMINOBJ_H
#define ADMINOBJ_H

#include "objetos.h"
#include "personaje.h"

struct NodoObjeto
{
    Objetos *objeto;

    short int habitacion;
    short int x;
    short int y;

    bool EnElEsenario;

    NodoObjeto *siguiente;
};

class AdministradorDeObjetos
{
private:
    NodoObjeto *inicio;
    int cantidadDeObjetos;

    /*METODOS*/
    AdministradorDeObjetos(const AdministradorDeObjetos &);
    AdministradorDeObjetos &operator=(const AdministradorDeObjetos &);

    NodoObjeto *buscarNodo(const Objetos *objeto) const
    {

        NodoObjeto *auxiliar = inicio;

        while (auxiliar != nullptr)
        {

            if (auxiliar->objeto == objeto)
                return auxiliar;

            auxiliar = auxiliar->siguiente;
        }

        return nullptr;
    }

    inline bool objetoRegistrado(const Objetos *objeto) const
    {
        return buscarNodo(objeto) != nullptr;
    }

    inline bool posicionOcupada(short int habitacion, short int x, short int y)
    {
        return buscarObjetoEnMapa(habitacion, x, y) != nullptr;
    }

    bool retirarObjetoDelEscenario(Objetos *objeto)
    {

        if (objeto == nullptr)
            return false;

        NodoObjeto *auxiliar = buscarNodo(objeto);

        if (auxiliar == nullptr || !auxiliar->EnElEsenario)
            return false;

        auxiliar->EnElEsenario = false;
        auxiliar->habitacion = -1;
        auxiliar->x = -1;
        auxiliar->y = -1;

        return true;
    }

public:
    AdministradorDeObjetos() : inicio(nullptr), cantidadDeObjetos(0) {}

    inline int getCantidadDeObjetos() const { return cantidadDeObjetos; }

    bool registrarObjeto(Objetos *objeto, short int habitacion, short int x, short int y, Mapa &mapa)
    {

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

        short int celda = mapa.getCelda(habitacion, x, y);

        if (celda != 0 && celda != 5)
            return false;

        NodoObjeto *nuevo = new NodoObjeto;

        nuevo->objeto = objeto;
        nuevo->habitacion = habitacion;
        nuevo->x = x;
        nuevo->y = y;
        nuevo->EnElEsenario = true;

        nuevo->siguiente = inicio;
        inicio = nuevo;

        cantidadDeObjetos++;

        mapa.setCelda(habitacion, x, y, 5);

        return true;
    }

    Objetos *buscarObjetoEnMapa(short int habitacion, short int x, short int y)
    {

        NodoObjeto *auxiliar = inicio;

        while (auxiliar != nullptr)
        {

            if (auxiliar->EnElEsenario && auxiliar->habitacion == habitacion && auxiliar->x == x && auxiliar->y == y)
                return auxiliar->objeto;

            auxiliar = auxiliar->siguiente;
        }

        return nullptr;
    }

    bool objetoEnEscenario(const Objetos *objeto) const
    {

        NodoObjeto *auxiliar = buscarNodo(objeto);

        if (auxiliar == nullptr)
            return false;

        return auxiliar->EnElEsenario;
    }

    int cantidadObjetosEnHabitacion(short int habitacion) const
    {

        NodoObjeto *auxiliar = inicio;
        int cantidad = 0;

        while (auxiliar != nullptr)
        {

            if (auxiliar->EnElEsenario && auxiliar->habitacion == habitacion)
                cantidad++;

            auxiliar = auxiliar->siguiente;
        }

        return cantidad;
    }

    bool recogerObjetoDelMapa(Jugador &jugador, Mapa &mapa)
    {

        short int habitacion = jugador.getHabitacionActual();
        short int x = jugador.getCoordenadas().first;
        short int y = jugador.getCoordenadas().second;

        if (mapa.getCelda(habitacion, x, y) != 5)
            return false;

        Objetos *objeto = buscarObjetoEnMapa(habitacion, x, y);

        if (objeto == nullptr)
            return false;

        short int cantidadAnterior = objeto->getCantidadObjetos();

        if (jugador.RecogerObjeto(*objeto))
        {

            if (!retirarObjetoDelEscenario(objeto))
                return false;

            mapa.setCelda(habitacion, x, y, 0);

            return true;
        }

        if (objeto->getCantidadObjetos() < cantidadAnterior)
            return true;

        return false;
    }

    ~AdministradorDeObjetos()
    {

        NodoObjeto *auxiliar;

        while (inicio != nullptr)
        {

            auxiliar = inicio;
            inicio = inicio->siguiente;

            delete auxiliar->objeto;
            delete auxiliar;
        }
    }
};

#endif