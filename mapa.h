#include <iostream>
#include <vector>
#include <string>


class habitacionEnMapa {
    private:
        short int id;
        std :: string nombre;
        short int ancho; //Espacio horizontal de la habitacion
        short int alto; //Espacio vertical de la habitacion
        std :: string rutaImagen; //sirve para guardar la ruta de la imagen
        std :: vector<std :: vector<short int>> matrizColision; //cada habitacion tendrá su matriz de colision

    public:
        habitacionEnMapa(){ //Constructor por defecto
            id = 0;                 
            nombre = "";
            ancho = 0;
            alto = 0;
            rutaImagen = "";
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

    inline void setRutaImagen(std :: string rutaImagen){
    this -> rutaImagen = rutaImagen;
    }

    inline std :: string getRutaImagen(){
        return rutaImagen;
    }

    inline void inicializarMatrizColision(){
        matrizColision.assign(alto, std :: vector<short int>(ancho, 0));
    }

    inline void setCelda(short int x, short int y, short int valor){ //se modifica el valor de la celda que se busca dependiendo las cordenadas con x y y, cambiando el valor
        if(x >= 0 && x < ancho && y >= 0 && y < alto){
            matrizColision[y][x] = valor;
        }
    }

    inline short int getCelda(short int x, short int y){// con esta podemos revisar qué hay en esa celda de la matriz
        if(x >= 0 && x < ancho && y >= 0 && y < alto){
            return matrizColision[y][x];
        }
        return 1;
    }

    inline bool puedeCaminar(short int x, short int y){// si el espacio está en 0 pues se puede pasar y sino regresa un false 
        return getCelda(x, y) == 0;
    }
};



class Mapa{ //Maneja la representación de las habitaciones
    private:

        habitacionEnMapa habitaciones[20]; //Habitaciones del mapa manejadas en un vector de habitaciones
    public: 
        Mapa(){
            habitaciones[0].setId(0);
            habitaciones[0].setNombre("Salida");
            habitaciones[0].setAncho(4);
            habitaciones[0].setAlto(2);
            habitaciones[0].setRutaImagen("accesorios/Fondos/entrada.png");//para que la habitacion tome la imagen en los archivos de accesorios

            habitaciones[1].setId(1);
            habitaciones[1].setNombre("Sala");
            habitaciones[1].setAncho(60);
            habitaciones[1].setAlto(27);
            habitaciones[1].setRutaImagen("accesorios/Fondos/sala.png");

            habitaciones[2].setId(2);
            habitaciones[2].setNombre("Cocina");
            habitaciones[2].setAncho(18);
            habitaciones[2].setAlto(8);
            habitaciones[2].setRutaImagen("accesorios/Fondos/cocina.png");

            habitaciones[3].setId(3);
            habitaciones[3].setNombre("Comedor");
            habitaciones[3].setAncho(14);
            habitaciones[3].setAlto(8);
            habitaciones[3].setRutaImagen("accesorios/Fondos/comedor.png");

            habitaciones[4].setId(4);
            habitaciones[4].setNombre("Jardin");
            habitaciones[4].setAncho(60);
            habitaciones[4].setAlto(8);
            habitaciones[4].setRutaImagen("accesorios/Fondos/jardin.png");

            habitaciones[5].setId(5);
            habitaciones[5].setNombre("Billar");
            habitaciones[5].setAncho(20);
            habitaciones[5].setAlto(8);
            habitaciones[5].setRutaImagen("accesorios/Fondos/billar.png");

            habitaciones[6].setId(6);
            habitaciones[6].setNombre("Banio_billar");
            habitaciones[6].setAncho(8);
            habitaciones[6].setAlto(8);
            habitaciones[6].setRutaImagen("accesorios/Fondos/banio_billar.png");

            habitaciones[7].setId(7);
            habitaciones[7].setNombre("H_secreta");
            habitaciones[7].setAncho(9);
            habitaciones[7].setAlto(5);
            habitaciones[7].setRutaImagen("accesorios/Fondos/H_S_1.png");

            habitaciones[8].setId(8);
            habitaciones[8].setNombre("Sotano");
            habitaciones[8].setAncho(10);
            habitaciones[8].setAlto(15);
            habitaciones[8].setRutaImagen("accesorios/Fondos/sotano.png");

            habitaciones[9].setId(9);
            habitaciones[9].setNombre("Garaje");
            habitaciones[9].setAncho(18);
            habitaciones[9].setAlto(12);
            habitaciones[9].setRutaImagen("accesorios/Fondos/garaje.png");

            habitaciones[10].setId(10);
            habitaciones[10].setNombre("Almacen");
            habitaciones[10].setAncho(12);
            habitaciones[10].setAlto(9);
            habitaciones[10].setRutaImagen("accesorios/Fondos/almacen.png");

            habitaciones[11].setId(11);
            habitaciones[11].setNombre("Banio_duplex");
            habitaciones[11].setAncho(12);
            habitaciones[11].setAlto(9);
            habitaciones[11].setRutaImagen("accesorios/Fondos/banio_duplex.png");

            habitaciones[12].setId(12);
            habitaciones[12].setNombre("Escaleras");
            habitaciones[12].setAncho(10);
            habitaciones[12].setAlto(13);
            habitaciones[12].setRutaImagen("accesorios/Fondos/escaleras.png");

            habitaciones[13].setId(13);
            habitaciones[13].setNombre("Pasillo_superior");
            habitaciones[13].setAncho(49);
            habitaciones[13].setAlto(4);
            habitaciones[13].setRutaImagen("accesorios/Fondos/pasillo.png");

            habitaciones[14].setId(14);
            habitaciones[14].setNombre("H1");
            habitaciones[14].setAncho(11);
            habitaciones[14].setAlto(9);
            habitaciones[14].setRutaImagen("accesorios/Fondos/H_1.png");

            habitaciones[15].setId(15);
            habitaciones[15].setNombre("H2");
            habitaciones[15].setAncho(11);
            habitaciones[15].setAlto(9);
            habitaciones[15].setRutaImagen("accesorios/Fondos/H_2.png");

            habitaciones[16].setId(16);
            habitaciones[16].setNombre("H3");
            habitaciones[16].setAncho(11);
            habitaciones[16].setAlto(9);
            habitaciones[16].setRutaImagen("accesorios/Fondos/H_3.png");

            habitaciones[17].setId(17);
            habitaciones[17].setNombre("Cine");
            habitaciones[17].setAncho(30);
            habitaciones[17].setAlto(15);
            habitaciones[17].setRutaImagen("accesorios/Fondos/cine.png");

            habitaciones[18].setId(18);
            habitaciones[18].setNombre("Biblioteca");
            habitaciones[18].setAncho(16);
            habitaciones[18].setAlto(9);
            habitaciones[18].setRutaImagen("accesorios/Fondos/biblioteca.png");

            habitaciones[19].setId(19);
            habitaciones[19].setNombre("H_secreta_2");
            habitaciones[19].setAncho(13);
            habitaciones[19].setAlto(5);
            habitaciones[19].setRutaImagen("accesorios/Fondos/H_S_2.png");

            //Inicializacion de las matrices de colision
            for(short int i = 0; i < 20; i++){
                habitaciones[i].inicializarMatrizColision();
            }
        }

        short int getIdHabitacion(int posicion){ //sirve para consultador los Id's desde fuera de la clase Mapa porque pues están en priv
            return habitaciones[posicion].getId();
        }

        std :: string getRutaImagenHabitacion(int posicion){// lo mismo pero con las imagenes y sus rutas
            return habitaciones[posicion].getRutaImagen();
        }

        inline short int getAnchoHabitacion(int posicion){
            return habitaciones[posicion].getAncho();
        }

        inline short int getAltoHabitacion(int posicion){
            return habitaciones[posicion].getAlto();
        }
    };
