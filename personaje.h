#include <iostream>

enum class clasificacion {
    arma, // 0
    escudo, // 1
    armadura, // 2
    pocion, // 3
    llave, // 4
    mochila, // 5
};

class objetos{
    public:
    short int id;
    std :: string nombre;
};

class arma : public objetos {
    public:
    short int ataque;
};

class escudo : public objetos {
    public:
    float defensa;
    float durabilidad;
};

class armadura : public objetos {
    public:
    short int resistencia;
};

struct personaje {
    std :: string nombre;
    short int vida;
    objetos* inventario;
};