#ifndef GRAFOS_H
#define GRAFOS_H
#include <iostream>
#include <queue> //Para implementar el algoritmo BFS
#include <vector> //Almacenar la lista de adyacencia, vertices visitados y rutas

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
        //Metodo auxiliar para recorrer las habitaciones mediante recursividad
        void DFSRecursivo(int actual, bool visitados[], std :: vector<int> &recorrido){
            visitados[actual] = true;
            recorrido.push_back(actual);
            for(int i = 0; i < adyacencia[actual].size(); i++){
                int vecino = adyacencia[actual][i].getDestino(); //Obtiene el ID de la habitacion vecina
                if(!visitados[vecino] && PuedePasar(actual, vecino)){ //Verifica que la habitacion no haya sido visitada y sea accesible
                    DFSRecursivo(vecino, visitados, recorrido); //Continua el recorrido mediante una llamada recursiva
                }
            }
        }

    public:
        void ConectarHabitaciones(short int origen, short int destino, bool bloqueada, bool secreta, bool descubierta){
            //Valida que los ID se encuentren dentro del rango de habitaciones
            if(origen < 0 || origen >= 20 || destino < 0 || destino >= 20){
                return;
            }

            //Evita conectar una habitacion consigo misma
            if(origen == destino){
                return;
            }

            //Evita registrar conexiones duplicadas
            if(ExisteConexion(origen, destino)){
                return;
            }

            //Agrega la conexion de origen a destino
            adyacencia[origen].push_back(Conexion(destino, bloqueada, secreta, descubierta));

            //Agrega la conexion inversa porque el grafo es no dirigido
            adyacencia[destino].push_back(Conexion(origen, bloqueada, secreta, descubierta));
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

        //Metodo que verifica si existe una conexion directa entre dos habitaciones
        bool ExisteConexion(int origen, int destino){
            //Valida que los ID de las habitaciones sean correctos
            if(origen < 0 || origen >= 20 || destino < 0 || destino >= 20){
                return false;
            }
            //Recorre las conexiones de la habitacion de origen
            for(int i = 0; i < adyacencia[origen].size(); i++){
                if(adyacencia[origen][i].getDestino() == destino){
                    return true;
                }
            }
            return false; //No se encontro la conexion
        }

        //Metodo que verifica si una conexion entre dos habitaciones esta bloqueada
        bool EstaBloqueada(int origen, int destino){
            //Valida que los ID de las habitaciones sean correctos
            if(origen < 0 || origen >= 20 || destino < 0 || destino >= 20){
                return false;
            }

            //Recorre las conexiones de la habitacion de origen
            for(int i = 0; i < adyacencia[origen].size(); i++){
                //Busca la conexion con la habitacion de destino
                if(adyacencia[origen][i].getDestino() == destino){
                    return adyacencia[origen][i].getBloqueada();
                }
            }
            return false; //No se encontro la conexion
        }

        //Metodo que verifica si una conexion corresponde a un pasadizo secreto
        bool EsSecreta(int origen, int destino){
            //Valida que los ID de las habitaciones sean correctos
            if(origen < 0 || origen >= 20 || destino < 0 || destino >= 20){
                return false;
            }

            //Recorre las conexiones de la habitacion de origen
            for(int i = 0; i < adyacencia[origen].size(); i++){
                //Busca la conexion y consulta si es secreta
                if(adyacencia[origen][i].getDestino() == destino){
                    return adyacencia[origen][i].getSecreta();
                }
            }
            return false; //No se encontro la conexion
        }

        //Metodo que verifica si el jugador ya descubrio una conexion
        bool EstaDescubierta(int origen, int destino){

            //Valida que los ID de las habitaciones sean correctos
            if(origen < 0 || origen >= 20 || destino < 0 || destino >= 20){
                return false;
            }

            //Recorre las conexiones de la habitacion de origen
            for(int i = 0; i < adyacencia[origen].size(); i++){

                //Busca la conexion y consulta si fue descubierta
                if(adyacencia[origen][i].getDestino() == destino){
                    return adyacencia[origen][i].getDescubierta();
                }
            }

            return false; //No se encontro la conexion
        }

        //Metodo que determina si el jugador puede pasar de una habitacion a otra
        bool PuedePasar(int origen, int destino){

            //Verifica que exista una conexion entre las habitaciones
            if(!ExisteConexion(origen, destino)){
                return false;
            }

            //Impide el acceso si la conexion esta bloqueada
            if(EstaBloqueada(origen, destino)){
                return false;
            }

            //Impide el acceso si el pasadizo es secreto y aun no se descubre
            if(EsSecreta(origen, destino) && !EstaDescubierta(origen, destino)){
                return false;
            }

            return true; //El jugador puede atravesar la conexion
        }
        /*Aqui se terminaron los metodos de consultas de las conexiones*/

        //Metodo que permite desbloquear una conexion entre dos habitaciones
        void DesbloquearConexion(int origen, int destino){
            //Verifica que exista la conexion entre las habitaciones
            if(!ExisteConexion(origen, destino)){
                return;
            }
            
            //Desbloquea la conexion de origen a destino
            for(int i = 0; i < adyacencia[origen].size(); i++){
                if(adyacencia[origen][i].getDestino() == destino){
                    adyacencia[origen][i].setBloqueada(false);
                    break;
                }
            }

            //Desbloquea la conexion inversa porque el grafo es no dirigido
            for(int i = 0; i < adyacencia[destino].size(); i++){
                if(adyacencia[destino][i].getDestino() == origen){
                    adyacencia[destino][i].setBloqueada(false);
                    break;
                }
            }
        }

        //Metodo que permite registrar el descubrimiento de un pasadizo secreto
        void DescubrirConexion(int origen, int destino){
            //Verifica que exista la conexion
            if(!ExisteConexion(origen, destino)){
                return;
            }

            //Verifica que la conexion sea secreta
            if(!EsSecreta(origen, destino)){
                return;
            }

            //Registra el descubrimiento de origen a destino
            for(int i = 0; i < adyacencia[origen].size(); i++){
                if(adyacencia[origen][i].getDestino() == destino){
                    adyacencia[origen][i].setDescubierta(true);
                    break;
                }
            }

            //Registra el descubrimiento de la conexion inversa
            for(int i = 0; i < adyacencia[destino].size(); i++){
                if(adyacencia[destino][i].getDestino() == origen){
                    adyacencia[destino][i].setDescubierta(true);
                    break;
                }
            }
        }
        /*Fin de los metodos de modificacion de las conexiones*/

        /*Algoritmos de busqueda y recorrido del grafo*/

        //Algoritmo BFS para encontrar la ruta mas corta entre dos habitaciones
        std :: vector<int> BFS(int origen, int destino){
            std :: vector<int> ruta; //Vector que almacenara la ruta encontrada
            if(origen < 0 || origen >= 20 || destino < 0 || destino >= 20){  
                return ruta;
            }

            std :: queue<int> cola;  //Cola que almacena las habitaciones pendientes de visitar
            bool visitados[20]; 
            int predecesores[20];

            for(int i = 0; i < 20; i++){ //Inicializacion de los arreglos
                visitados[i] = false;
                predecesores[i] = -1;
            }

            visitados[origen] = true; 
            cola.push(origen);

            while(!cola.empty()){ //Mientras existan habitaciones pendientes de visitar
                int actual = cola.front(); 
                cola.pop(); 
                if(actual == destino){  
                    break;
                }
                for(int i = 0; i < adyacencia[actual].size(); i++){ //Recorre las conexiones de la habitacion actual
                    int vecino = adyacencia[actual][i].getDestino(); //Obtiene el ID de la habitacion vecina
                    if(!visitados[vecino] && PuedePasar(actual, vecino)){ 
                        visitados[vecino] = true; 
                        predecesores[vecino] = actual;
                        cola.push(vecino);
                    }
                }
            }

            if(!visitados[destino]){ //verifica si se encontro el destino
                return ruta;
            }
            
            int actual = destino; //Reconstruye la ruta desde el destino hasta el origen
            while(actual != -1){
                ruta.push_back(actual);
                actual = predecesores[actual];
            }

            for(int i = 0; i < ruta.size() / 2; i++){ //Invierte la ruta para ordenarla desde el origen hasta el destino
                int aux = ruta[i];
                ruta[i] = ruta[ruta.size() - 1 - i];
                ruta[ruta.size() - 1 - i] = aux;
            }

            return ruta;
        }

                
        std :: vector<int> DFS(int origen){ //Algoritmo DFS para conocer las habitaciones accesibles desde un origen
            std :: vector<int> recorrido; //Vector que almacenara las habitaciones recorridas
            if(origen < 0 || origen >= 20){
                return recorrido;
            }
            bool visitados[20];
            for(int i = 0; i < 20; i++){
                visitados[i] = false;
            }
            DFSRecursivo(origen, visitados, recorrido); //Inicia el recorrido en profundidad desde la habitacion de origen
            return recorrido;
        }
        
};
#endif