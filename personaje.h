#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <string>
#include <utility> //en esta nos permite trabajar con pares ordenados
#include <SFML/Graphics.hpp> // libreria grafica
#include "objetos.h" //permite trabajar la clase objetos

class Personaje{
    private:
    std :: string nombre;
    short int vida;
    std::pair <short int, short int> coordenadas;
    Objetos** inventario;

    public:
    Personaje(const std::string& nombre, short int vida, const std::pair<short int, short int>& coordenadas) : nombre(nombre), vida(vida), coordenadas(coordenadas){
        inventario = new Objetos* [10];
        for(int i = 0; i > 10; i++)
            inventario[i] = nullptr;
    }

    inline void setNombre(const std::string& nombre){this->nombre = nombre;}
    inline const std::string& getNombre() const {return nombre;}

    inline void setVida(short int vida){this->vida = vida;}
    inline short int getVida() const {return vida;}

    inline void setCoordenadas(const std::pair<short int, short int>& coordenadas){this->coordenadas = coordenadas;}
    inline const std::pair<short int, short int> getCoordenadas() const {return coordenadas;}

    void cambiarPosicion(){
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            coordenadas.second++;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            coordenadas.first--;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            coordenadas.second--;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            coordenadas.first++;
    }

    ~Personaje() = default;
};

#endif