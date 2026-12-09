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
    protected:
    std::pair <short int, short int> coordenadas;

    public:
    Personaje(const std::string& nombre, short int vida, const std::pair<short int, short int>& coordenadas) : nombre(nombre), vida(vida), coordenadas(coordenadas){}

    inline void setNombre(const std::string& nombre){this->nombre = nombre;}
    inline const std::string& getNombre() const {return nombre;}

    inline void setVida(short int vida){this->vida = vida;}
    inline short int getVida() const {return vida;}

    inline void setCoordenadas(const std::pair<short int, short int>& coordenadas){this->coordenadas = coordenadas;}
    inline const std::pair<short int, short int> getCoordenadas() const {return coordenadas;}

    virtual void cambiarPosicion() = 0;

    virtual short int atacar() = 0;

    ~Personaje() = default;
};

class Jugador : public Personaje{
    private:
    Objetos** inventario;
    armadura* espacioDeArmadura;
    armas* espacioDeArma;

    public:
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

    short int atacar(){
        int i=0;
        if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X)){
            if(espacioDeArma == nullptr){return 1;}
            return 1 + espacioDeArma->getDannoArma();
        }
        return 0;
    }
};

#endif