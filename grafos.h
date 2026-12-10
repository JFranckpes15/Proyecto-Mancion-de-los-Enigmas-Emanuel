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