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
        return ancho;
    }

    inline short int getAlto(){
        return alto;
    }

    inline bool getDesbloqueado(){
        return desbloqueado;
    }
};

class Mapa{ //Maneja si las habitaciones están conectadas o no
    private:
        habitacionEnMapa habitaciones[13]; //Habitaciones del mapa
        int matrizadyacente[13][13]; //Indica si están conectadas o no
    public: 
            Mapa(){
                for (int f=0; f<13; f++){
                    habitaciones[f].setId(f);
                    for (int c=0; c<13; c++){
                        matrizadyacente[f][c]=0;
                    }
            }
    }

    void ConectarHabitaciones(int origen, int destino){
        if (origen >= 0 && origen < 13 && destino >= 0 && destino <13){
            matrizadyacente[origen][destino]=1; //el 1 sirve para saber si sí tienen conexión entre ellas
            matrizadyacente[destino][origen]=1; 
        }
    }
};
