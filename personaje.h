#include <iostream>
#include <utility> //en esta nos permite trabajar con pares ordenados
#include <raylib.h>

enum class clasificacion {
    arma, // 0 terminada
    escudo, // 1 terminada
    armadura, // 2 terminda
    pocion, // 3 terminada
    mochila, // 4 terminda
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

    objetos(short int id, std :: string nombre, short int cantidad){
        this-> id = id;
        this-> nombre = nombre;
        this-> cantidad = cantidad;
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
    short int defensa; // en decimales entre 0 y 1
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

    inline short int calculardannorecivido(short int ataque){
        return ataque * defensa;
    }
};

class escudo : public armadura{
    private:
    short int durabilidadDeEscudo;
    bool roto = false;

    public:
    escudo(){
        this -> durabilidadDeEscudo = 0;
    }

    inline void setDurabilidad(short int durabilidad){
        this -> durabilidadDeEscudo = durabilidad;
    }

    inline short int getDurabilidad(){
        return this -> durabilidadDeEscudo;
    }

    short int recibirgolpe(short int ataque){
        if (roto == true)
            return -1;
        this->durabilidadDeEscudo -= calculardannorecivido(ataque);
        if(durabilidadDeEscudo <= 0){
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

class mochila : public objetos{
    private:
    short int tamannoDeMochila;
    objetos** inventarioAmpliado;
    short int inventarioUsado;
    public:
    mochila(){
        tamannoDeMochila = 0;
        inventarioAmpliado = nullptr;
        inventarioUsado = 0;
    }
    ~mochila(){

    }

    void setTamannoDeMochila(short int tamannoDeMochila){
        this->tamannoDeMochila = tamannoDeMochila;
        inventarioAmpliado = new objetos* [tamannoDeMochila];
    }

    inline short int getTamannoDeMochila(){
        return tamannoDeMochila;
    }

    inline short int getInventarioUsado(){
        return inventarioUsado;
    }

    inline bool meterObjetoEnLaMochila(objetos& objetoAGuardar){
        if(tamannoDeMochila == inventarioUsado)
            return false;
        *inventarioAmpliado[inventarioUsado] = objetoAGuardar;
        inventarioUsado++;
        return true;
    }
};

struct personaje {
    std :: string nombre;
    short int vida; //entero de 2 bytes
    pair <short int, short int> cordenadas;
    objetos* inventario;
};

class personaje{
    private:
    std :: string nombre;
    short int vida;
    pair <short int, short int> coordenadas;
    objetos** inventario;

    public:
    personaje(){
        nombre = "";
        vida = 20;
        coordenadas = {0, 0};
        inventario = new objetos* [10];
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

    void cambiarposicion(){
        pair <short int, short int> arriba = {0, 1};
        pair <short int, short int> abajo = {0, -1};
        pair <short int, short int> derecha = {1, 0};
        pair <short int, short int> izquierda = {-1, 0};
        /*
        pair <short int, short int> arriba_derecha = {1, 1};
        pair <short int, short int> arriba_izquierda = {-1, 1};
        pair <short int, short int> abajo_derecha = {1, -1};
        pair <short int, short int> abajo_izquierda = {-1, -1};
        */
        
        if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)){
            if(true) // validar con emanuel y anuar;
                coordenadas.second++;
        }
        
        if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)){
            if(true)
                coordenadas.second--;
        }

        if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
            if(true)
                coordenadas.first--;
            
        if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
            if(true)
                coordenadas.first++;
    }
};