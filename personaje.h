#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <string>
#include <utility> //en esta nos permite trabajar con pares ordenados
#include <SFML/Graphics.hpp> // libreria grafica
#include <objetos.h> //permite trabajar la clase objetos

class Personaje{
    private:
    std :: string nombre;
    short int vida;
    pair <short int, short int> coordenadas;

    public:
    Personaje(const std::string& nombre, short int vida, pair<short int, short int> coordenadas){
        this->nombre = nombre;
        this->vida = vida;
        this->coordenadas = coordenadas;
    }

    inline void setNombre(const std::string& nombre){this->nombre = nombre;}
    inline const std::string& getNombre() const {return nombre;}

    inline void setVida(short int vida){this->vida = vida;}
    inline short int getVida() const {return vida;}

    inline void setCoordenadas(std::pair<short int, short int> coordenadas){this->coordenadas = coordenadas;}
    inline std::pair<short int, short int> getCoordenadas() const {return coordenadas;}
};

#endif