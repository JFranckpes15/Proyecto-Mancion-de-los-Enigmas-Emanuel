#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <string>
#include <utility> //en esta nos permite trabajar con pares ordenados
#include <SFML/Graphics.hpp> // libreria grafica
#include <objetos.h> //permite trabajar la clase objetos

class personaje{
    private:
    std :: string nombre;
    short int vida;
    pair <short int, short int> coordenadas;
    Objetos** inventario;

    public:
    personaje(){
        nombre = "";
        vida = 20;
        coordenadas = {0, 0};
        inventario = new Objetos* [10];
        for(int i = 0; i < 10; i++)
            inventario[i] = nullptr;
    }

    inline void setnombredepersonaje(std :: string nombre){
        this->nombre = nombre;
    }

    inline void setvidadejugador(short int vida){
        this->vida = vida;
    }

    inline void setcoordenadas(short int x, short int y){
        coordenadas.first = x;
        coordenadas.second = y;
    }

    inline std :: string getnombrepersonaje() const{
        return nombre;
    }

    inline short int getvidadeljugador() const{
        return vida;
    }

    void cambiarposicion(){
        if(sf :: Keyboard :: isKeyPressed(sf :: Keyboard:: Key :: W) || sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: Up)){
            if(true) // validar con emanuel y anuar;
                coordenadas.second++;
        }
        
        if(sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: S) || sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: S)){
            if(true)
                coordenadas.second--;
        }

        if(sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: A) || sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: Left))
            if(true)
                coordenadas.first--;
            
        if(sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: D) || sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: Right))
            if(true)
                coordenadas.first++;
    }
};

#endif