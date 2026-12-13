#ifndef MAPA_H
#define MAPA_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>

constexpr short int TAM_UNIDAD = 64;// el constexpr sirve para que el valor se conozca desde que se compila // la unidad nos dice el tamaño en pixeles de cada unidad del boceto del mapa
constexpr short int TAM_CELDA = 32; //el tamaño de las celdas para la colision
constexpr short int SUBDIVISION = TAM_UNIDAD / TAM_CELDA;
struct PuertaMapa{
    short int destino;
    short int xInicio;
    short int yInicio;
    short int xFin;
    short int yFin;
};

class habitacionEnMapa {
    private:
        short int id;
        std :: string nombre;
        short int ancho; //Espacio horizontal de la habitacion
        short int alto; //Espacio vertical de la habitacion
        std :: string rutaImagen; //sirve para guardar la ruta de la imagen
        std :: vector<std :: vector<short int>> matrizColision; //cada habitacion tendrá su matriz de colision
        std :: vector<PuertaMapa> puertas;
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
        matrizColision.assign(getFilasColision(),std :: vector<short int>(getColumnasColision(), 0));//ahora se usan las dimensiones de colision
    }

    inline void setCelda(short int x, short int y, short int valor){ //Modifica el valor de una celda dependiendo de sus coordenadas
        if(x >= 0 && x < getColumnasColision() &&
        y >= 0 && y < getFilasColision()){ //Verifica que las coordenadas esten dentro de la matriz
            matrizColision[y][x] = valor;
        }
    }

    inline short int getCelda(short int x, short int y){ //Permite consultar que hay en una celda de la habitacion
        if(x >= 0 && x < getColumnasColision() &&
        y >= 0 && y < getFilasColision()){
            return matrizColision[y][x];
        }
        return 1; //Si las coordenadas estan fuera de la matriz se considera un obstaculo
    }

    inline bool puedeCaminar(short int x, short int y){// si el espacio está en 0 pues se puede pasar y sino regresa un false 
        short int valor = getCelda(x, y);
        return valor == 0 || valor == 2; //el 0 es un espacio libre y el 2 es una puerta abierta
    }

    inline short int getColumnasColision(){//con estos dos sabremos la dimension para la colision gracias al ancho y alto original * los pixeles
        return ancho*SUBDIVISION;
    }

    inline short int getFilasColision(){
        return alto*SUBDIVISION;
    }

    inline bool cargarMatrizColision(){
        std :: string ruta = "accesorios/Colisiones/colision_" + std :: to_string(id) + ".txt";
        std :: ifstream archivo(ruta);
        if(!archivo.is_open()){
            return false;
        }
        short int valor;
        for(int y = 0; y < getFilasColision(); y++){
            for(int x = 0; x < getColumnasColision(); x++){
                if(!(archivo >> valor)){
                    archivo.close();
                    return false;
                }
                if(valor < 0 || valor > 5){
                    archivo.close();
                    return false;
                }
                setCelda(x, y, valor);
            }
        }
        archivo.close();
        return true;
    }

    inline void agregarPuerta(
        short int destino,
        short int xInicio,
        short int yInicio,
        short int xFin,
        short int yFin){
        PuertaMapa puerta;
        puerta.destino = destino;
        puerta.xInicio = xInicio;
        puerta.yInicio = yInicio;
        puerta.xFin = xFin;
        puerta.yFin = yFin;
        puertas.push_back(puerta);
    }

    inline short int getDestinoPuerta(short int x, short int y){
        short int valor = getCelda(x, y);
        //Verificar que la celda realmente sea una puerta
        if(valor != 2 && valor != 3 && valor != 4){
            return -1;
        }
        for(int i = 0; i < puertas.size(); i++){
            if(x >= puertas[i].xInicio && x <= puertas[i].xFin && y >= puertas[i].yInicio && y <= puertas[i].yFin){
                return puertas[i].destino;
            }
        }
        return -1;
    }

    inline bool getPosicionLlegada(short int origen, short int &x, short int &y){
    for(int i = 0; i < puertas.size(); i++){
        if(puertas[i].destino == origen){
            int centroX = (puertas[i].xInicio + puertas[i].xFin)/2;
            int centroY = (puertas[i].yInicio + puertas[i].yFin)/2;
            int menorDistancia = 99999;
            bool encontrado = false;
            for(int fila = 0; fila < getFilasColision(); fila++){
                for(int columna = 0; columna < getColumnasColision(); columna++){
                    if(getCelda(columna, fila) == 0){
                        int distancia = std :: abs(columna - centroX) + std :: abs(fila - centroY);
                        if(distancia < menorDistancia){
                            menorDistancia = distancia;
                            x = columna;
                            y = fila;
                            encontrado = true;
                        }
                    }
                }
            }
            return encontrado;
        }
    }
    return false;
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

            //Inicializacion y carga de las matrices de colision
            for(short int i = 0; i < 20; i++){
                habitaciones[i].inicializarMatrizColision();
                if(i != 0){
                    if(!habitaciones[i].cargarMatrizColision()){
                        std :: cout << "Error al cargar la habitacion " << i << std :: endl;
                        //Bloquear la habitacion si no se cargo correctamente
                        for(int y = 0; y < habitaciones[i].getFilasColision(); y++){
                            for(int x = 0; x < habitaciones[i].getColumnasColision(); x++){
                                habitaciones[i].setCelda(x, y, 1);
                            }
                        }
                    }
                }
            }

            //Sala
            habitaciones[1].agregarPuerta(8, 5, 25, 7, 33);
            habitaciones[1].agregarPuerta(2, 31, 8, 35, 16);
            habitaciones[1].agregarPuerta(9, 45, 49, 50, 49);
            habitaciones[1].agregarPuerta(0, 53, 50, 66, 53);
            habitaciones[1].agregarPuerta(3, 57, 8, 62, 16);
            habitaciones[1].agregarPuerta(11, 69, 49, 74, 49);
            habitaciones[1].agregarPuerta(5, 92, 8, 96, 16);
            habitaciones[1].agregarPuerta(12, 112, 25, 114, 33);

            //Cocina
            habitaciones[2].agregarPuerta(1, 11, 13, 12, 15);
            habitaciones[2].agregarPuerta(4, 23, 3, 24, 5);

            //Comedor
            habitaciones[3].agregarPuerta(1, 12, 15, 15, 15);

            //Jardin
            habitaciones[4].agregarPuerta(2, 37, 11, 40, 15);

            //Billar
            habitaciones[5].agregarPuerta(1, 11, 15, 14, 15);
            habitaciones[5].agregarPuerta(6, 25, 3, 27, 5);

            //Banio del billar
            habitaciones[6].agregarPuerta(5, 3, 15, 5, 15);
            habitaciones[6].agregarPuerta(7, 7, 3, 8, 5);

            //Habitacion secreta 1
            habitaciones[7].agregarPuerta(6, 5, 7, 6, 9);

            //Sotano
            habitaciones[8].agregarPuerta(1, 9, 3, 10, 5);

            //Garaje
            habitaciones[9].agregarPuerta(1, 16, 23, 19, 23);
            habitaciones[9].agregarPuerta(10, 23, 3, 24, 6);

            //Almacen
            habitaciones[10].agregarPuerta(9, 11, 17, 12, 17);

            //Banio duplex
            habitaciones[11].agregarPuerta(1, 22, 8, 22, 12);

            //Escaleras
            habitaciones[12].agregarPuerta(1, 8, 25, 11, 25);
            habitaciones[12].agregarPuerta(13, 9, 2, 10, 4);

            //Pasillo superior
            habitaciones[13].agregarPuerta(19, 1, 4, 1, 5);
            habitaciones[13].agregarPuerta(14, 9, 2, 10, 3);
            habitaciones[13].agregarPuerta(17, 19, 7, 22, 7);
            habitaciones[13].agregarPuerta(15, 29, 2, 30, 3);
            habitaciones[13].agregarPuerta(16, 48, 2, 49, 3);
            habitaciones[13].agregarPuerta(12, 67, 2, 69, 3);
            habitaciones[13].agregarPuerta(18, 87, 2, 88, 3);

            //H1
            habitaciones[14].agregarPuerta(13, 10, 3, 11, 5);

            //H2
            habitaciones[15].agregarPuerta(13, 10, 3, 11, 5);

            //H3
            habitaciones[16].agregarPuerta(13, 10, 3, 11, 5);

            //Cine
            habitaciones[17].agregarPuerta(13, 45, 4, 47, 8);

            //Biblioteca
            habitaciones[18].agregarPuerta(13, 20, 2, 21, 4);

            //Habitacion secreta 2
            habitaciones[19].agregarPuerta(13, 8, 7, 9, 9);
        }

    //Consultar el destino de una puerta
    inline short int getDestinoPuerta(short int idHabitacion, short int x, short int y){
        if(idHabitacion < 0 || idHabitacion >= 20){
            return -1;
        }
        return habitaciones[idHabitacion].getDestinoPuerta(x, y);
    }

    //Consultar el valor de una celda
    inline short int getCelda(short int idHabitacion, short int x, short int y){
        if(idHabitacion < 0 || idHabitacion >= 20){
            return 1;
        }
        return habitaciones[idHabitacion].getCelda(x, y);
    }

    //Consultar si el personaje puede caminar
    inline bool puedeCaminar(short int idHabitacion, short int x, short int y){
        if(idHabitacion < 0 || idHabitacion >= 20){
            return false;
        }
        return habitaciones[idHabitacion].puedeCaminar(x, y);
    }

    //Modificar el valor de una celda
    inline void setCelda(short int idHabitacion, short int x, short int y, short int valor){
        if(idHabitacion >= 0 && idHabitacion < 20){
            habitaciones[idHabitacion].setCelda(x, y, valor);
        }
    }

    inline bool getPosicionLlegada(short int destino, short int origen, short int &x, short int &y){
        if(destino <= 0 || destino >= 20){
        return false;
        }
    return habitaciones[destino].getPosicionLlegada(origen, x, y);
    }

    //Habitacion donde comienza el juego
    inline short int getHabitacionInicial(){
        return 16;
    }

    //Coordenada inicial en X
    inline short int getPosicionInicialX(){
        return 10;
    }

    //Coordenada inicial en Y
    inline short int getPosicionInicialY(){
        return 10;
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

#endif
