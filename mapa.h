#include <iostream>

class habitacionEnMapa {
    private:
        short int id;
        std :: string nombre;
        short int ancho; //Espacio horizontal de la habitacion
        short int alto; //Espacio vertical de la habitacion
        bool desbloqueado; //Ayuda a saber si la habitacion esta desbloqueada o no

    public:
        habitacionEnMapa(){ //Constructor por defecto
            id = 0;                 
            nombre = "";
            ancho = 0;
            alto = 0;
            desbloqueado = false; 
        }

    inline void setId(short int id){
        this -> id = id;
    }

    inline void setNombre(std :: string nombre){
        this -> nombre = nombre;
    }

    inline void setAncho(short int ancho){
        this -> ancho = ancho;
    }

    inline void setAlto(short int alto){
        this -> alto = alto;
    }

    inline void setDesbloqueado(bool desbloqueado){
        this -> desbloqueado = desbloqueado;
    }

    inline short int getId(){
        return id;
    }

    inline std :: string getNombre(){
        return nombre;
    }

    inline short int getAncho(){
        retunrn ancho;
    }

    inline short int getAlto(){
        return alto;
    }

    inline bool getDesbloquedo(){
        return desbloqueado;
    }
    
    };

