#include <iostream>
#include <queue> //Implenta el algoritmo BFS
#include <vector> ///Almacenar la lista de adyacencia, vertices visitados y rutas

class Conexion{
    private:
        short int destino; //El id de la habitacion a la que lleva la conexion
        bool bloqueada; //Indica si alguna habitacion ocupara de alguna condicion para ser desbloqueada
        bool secreta; //Para algun pasadizo secreto
        bool descubierta; //Sirve para indicar si el jugador ya descubrio la conexion secreta, si es que la hay

    public:
        Conexion(short int destino, bool bloqueada, bool secreta, bool descubierta){ /*Se utiliza un constructor con parametros ya que cada*/
            this -> destino = destino;                                               /*habitacion tendra diferentes valores de conexion entre ellas*/
            this -> bloqueada = bloqueada;
            this -> secreta = secreta;
            this -> descubierta = descubierta;
        }
        
        inline short int getDestino(){
            return this -> destino;
        }

        inline bool getBloqueada(){
            return bloqueada;
        }

        inline bool getSecreta(){
            return secreta;
        }

        inline bool getDescubierta(){
            return descubierta;
        }

        /*Solo se agregan los setters que se pueden modificar durante el juego, destino (las conexiones) no cambiaran
        durante la partida, asi como las salas secretas que se mantendran aunque el jugador las descubra*/
        inline void setBloqueada(bool bloqueada){
            this -> bloqueada = bloqueada;
        }

        inline void setDescubierta(bool descubierta){
            this -> descubierta = descubierta;
        }

};

class Grafo{
    private:
        std :: vector<Conexion> adyacencia[20]; //Arreglo que representa las 20 habitaciones

    public:
        void ConectarHabitaciones(short int origen, short int destino, bool bloqueada, bool secreta, bool descubierta){//Permite conectar dos habitaciones
            adyacencia[origen].push_back(Conexion(destino, bloqueada, secreta, descubierta));//Agrega la conexion de la habitacion origen a la habitacion destino
            adyacencia[destino].push_back(Conexion(origen, bloqueada, secreta, descubierta));//Agrega la conexion de la habitacion destino a la habitacion origen
        }
    
        Grafo(){
            //Conexiones de la planta baja
            ConectarHabitaciones(0, 1, true, false, true);  //Salida - Sala
            ConectarHabitaciones(1, 2, false, false, true); //Sala - Cocina
            ConectarHabitaciones(1, 3, false, false, true); //Sala - Comedor
            ConectarHabitaciones(2, 4, false, false, true); //Cocina - Jardin
            ConectarHabitaciones(1, 5, true, false, true);  //Sala - Billar
            ConectarHabitaciones(5, 6, false, false, true); //Billar - Banio
            ConectarHabitaciones(6, 7, false, true, false); //Banio - H_secreta
            ConectarHabitaciones(1, 8, true, false, true);  //Sala - Sotano
            ConectarHabitaciones(1, 9, false, false, true); //Sala - Garaje
            ConectarHabitaciones(9, 10, false, false, true);//Garaje - Almacen
            ConectarHabitaciones(1, 11, false, false, true);//Sala - Banio duplex

            //Conexiones entre ambas plantas
            ConectarHabitaciones(1, 12, false, false, true);//Sala - Escaleras
            ConectarHabitaciones(12, 13, false, false, true);//Escaleras - Pasillo

            //Conexiones de la planta alta
            ConectarHabitaciones(13, 14, false, false, true);//Pasillo - H1
            ConectarHabitaciones(13, 15, false, false, true);//Pasillo - H2
            ConectarHabitaciones(13, 16, false, false, true);//Pasillo - H3
            ConectarHabitaciones(13, 17, false, false, true);//Pasillo - Cine
            ConectarHabitaciones(13, 18, true, false, true); //Pasillo - Biblioteca
            ConectarHabitaciones(13, 19, false, true, false);//Pasillo - H_secreta_2
        }

};