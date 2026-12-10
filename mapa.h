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
        habitacionEnMapa habitaciones[20]; //Habitaciones del mapa
    public: 
        Mapa(){
            habitaciones[0].setId(0);
            habitaciones[0].setNombre("Salida");
            habitaciones[0].setAncho(4);
            habitaciones[0].setAlto(2);
            habitaciones[0].setDesbloqueado(false);

            habitaciones[1].setId(1);
            habitaciones[1].setNombre("Sala");
            habitaciones[1].setAncho(60);
            habitaciones[1].setAlto(27);
            habitaciones[1].setDesbloqueado(true);

            habitaciones[2].setId(2);
            habitaciones[2].setNombre("Cocina");
            habitaciones[2].setAncho(18);
            habitaciones[2].setAlto(8);
            habitaciones[2].setDesbloqueado(true);

            habitaciones[3].setId(3);
            habitaciones[3].setNombre("Comedor");
            habitaciones[3].setAncho(14);
            habitaciones[3].setAlto(8);
            habitaciones[3].setDesbloqueado(true);

            habitaciones[4].setId(4);
            habitaciones[4].setNombre("Jardin");
            habitaciones[4].setAncho(60);
            habitaciones[4].setAlto(8);
            habitaciones[4].setDesbloqueado(true);

            habitaciones[5].setId(5);
            habitaciones[5].setNombre("Billar");
            habitaciones[5].setAncho(20);
            habitaciones[5].setAlto(8);
            habitaciones[5].setDesbloqueado(false);

            habitaciones[6].setId(6);
            habitaciones[6].setNombre("Banio_billar");
            habitaciones[6].setAncho(8);
            habitaciones[6].setAlto(8);
            habitaciones[6].setDesbloqueado(true);

            habitaciones[7].setId(7);
            habitaciones[7].setNombre("H_secreta");
            habitaciones[7].setAncho(9);
            habitaciones[7].setAlto(5);
            habitaciones[7].setDesbloqueado(false);

            habitaciones[8].setId(8);
            habitaciones[8].setNombre("Sotano");
            habitaciones[8].setAncho(10);
            habitaciones[8].setAlto(15);
            habitaciones[8].setDesbloqueado(false);

            habitaciones[9].setId(9);
            habitaciones[9].setNombre("Garaje");
            habitaciones[9].setAncho(18);
            habitaciones[9].setAlto(12);
            habitaciones[9].setDesbloqueado(true);

            habitaciones[10].setId(10);
            habitaciones[10].setNombre("Almacen");
            habitaciones[10].setAncho(12);
            habitaciones[10].setAlto(9);
            habitaciones[10].setDesbloqueado(true);

            habitaciones[11].setId(11);
            habitaciones[11].setNombre("Banio_duplex");
            habitaciones[11].setAncho(12);
            habitaciones[11].setAlto(9);
            habitaciones[11].setDesbloqueado(true);

            habitaciones[12].setId(12);
            habitaciones[12].setNombre("Escaleras");
            habitaciones[12].setAncho(10);
            habitaciones[12].setAlto(13);
            habitaciones[12].setDesbloqueado(true);

            habitaciones[13].setId(13);
            habitaciones[13].setNombre("Pasillo_superior");
            habitaciones[13].setAncho(49);
            habitaciones[13].setAlto(4);
            habitaciones[13].setDesbloqueado(true);

            habitaciones[14].setId(14);
            habitaciones[14].setNombre("H1");
            habitaciones[14].setAncho(11);
            habitaciones[14].setAlto(9);
            habitaciones[14].setDesbloqueado(true);

            habitaciones[15].setId(15);
            habitaciones[15].setNombre("H2");
            habitaciones[15].setAncho(11);
            habitaciones[15].setAlto(9);
            habitaciones[15].setDesbloqueado(true);

            habitaciones[16].setId(16);
            habitaciones[16].setNombre("H3");
            habitaciones[16].setAncho(11);
            habitaciones[16].setAlto(9);
            habitaciones[16].setDesbloqueado(true);

            habitaciones[17].setId(17);
            habitaciones[17].setNombre("Cine");
            habitaciones[17].setAncho(30);
            habitaciones[17].setAlto(15);
            habitaciones[17].setDesbloqueado(true);

            habitaciones[18].setId(18);
            habitaciones[18].setNombre("Biblioteca");
            habitaciones[18].setAncho(16);
            habitaciones[18].setAlto(9);
            habitaciones[18].setDesbloqueado(false);

            habitaciones[19].setId(19);
            habitaciones[19].setNombre("H_secreta_2");
            habitaciones[19].setAncho(13);
            habitaciones[19].setAlto(5);
            habitaciones[19].setDesbloqueado(false);
        }
        
        short int getIdHabitacion(int posicion){ //sirve para consultador los Id's desde fuera de la clase Mapa porque pues están en priv
            return habitaciones[posicion].getId();
        }
};
