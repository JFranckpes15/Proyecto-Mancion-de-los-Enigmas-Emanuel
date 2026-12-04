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

class escudo : public objetos{
    private:
    short int defensa;
    short int durabilidad;
    bool roto = false;

    public:
    escudo(){
        this -> defensa = 0;
        this -> durabilidad = 0;
    }

    inline void setDefensa(short int defensa){
        this -> defensa = defensa;
    }

    inline void setDurabilidad(short int durabilidad){
        this -> durabilidad = durabilidad;
    }

    inline short int getDefensa(){
        return this -> defensa;
    }

    inline short int getDurabilidad(){
        return this -> durabilidad;
    }

    short int recibirgolpe(short int ataque){
        if (roto == true)
            return -1;
        this->durabilidad -= ataque * (1 - defensa);
        if(durabilidad < 0){
            roto = true;
        }
        return ataque * defensa;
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

class llave : public objetos{
    /*PENDIENTE*/
};

struct personaje {
    std :: string nombre;
    short int vida;
    objetos* inventario;
};