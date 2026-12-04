#include <iostream>
#include <utility> //en esta nos permite trabajar con pares ordenados

enum class clasificacion {
    arma, // 0
    escudo, // 1
    armadura, // 2
    pocion, // 3
    llave, // 4
    mochila, // 5
};

class objetos{
    protected:
    short int id;
    std :: string nombre;
    short int cantidad;

    public:
    objetos(){
        this -> id = 0;
        this -> nombre = "";
        this -> cantidad = 0;
    }

    inline void setId(short int id){
        this -> id = id;
    }

    inline void setNombre(std :: string nombre){
        this -> nombre = nombre;
    }

    inline void setCantidad(short int cantidad){
        this -> cantidad = cantidad;
    }

    inline short int getId(){
        return this -> id;
    }

    inline std :: string getNombre(){
        return this -> nombre;
    }

    inline short int getCantidad(){
        return this -> cantidad;
    }
};

class arma : public objetos{
    private:
    short int ataque;

    public:
    arma(){
        this -> ataque = 0;
    }

    inline void setAtaque(short int ataque){
        this -> ataque = ataque;
    }

    inline short int getAtaque(){
        return this -> ataque;
    }
};

class armadura : public objetos{
    private : 
    short int defensa;
    public:
    armadura(){
        this -> defensa = 0;
    }

    inline void setDefensa(short int defensa){
        this -> defensa = defensa;
    }

    inline short int getDefensa(){
        return this -> defensa;
    }

    inline short int getDefensa(){
        return this -> defensa;
    }

    inline short int calculardannorecivido(short int ataque){
        return ataque * defensa;
    }
};

class escudo : public armadura{
    private:
    short int durabilidad;
    bool roto = false;

    public:
    escudo(){
        this -> durabilidad = 0;
    }

    inline void setDurabilidad(short int durabilidad){
        this -> durabilidad = durabilidad;
    }

    inline short int getDurabilidad(){
        return this -> durabilidad;
    }

    short int recibirgolpe(short int ataque){
        if (roto == true)
            return -1;
        this->durabilidad -= calculardannorecivido(ataque);
        if(durabilidad < 0){
            roto = true;
        }
        return ataque * getDefensa();
    }
};

class posion : public objetos{
    private:
    short int curacion;
    public:
    inline posion(){
        curacion = 0;
    }

    inline void setCuracion(short int curacion){
        this->curacion = curacion;
    }

    inline short int getCuracion(){
        return curacion;
    }
};


struct personaje {
    std :: string nombre;
    short int vida;
    pair <short int, short int> cordenadas;
    objetos* inventario;
};