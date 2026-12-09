#include <iostream>

using namespace std;

class Enemigos{
    string nombre;//nombre del enemigo
    int vidaActual;//vida actual del enemigo
    int vidaMaxima;//vida maxima del enemigo
    int ataque;//ataque del enemigo
    int defensa;//defensa del enemigo
    float velocidad;//velocidad del enemigo
    int posicionX;//posicion X del enemigo
    int posicionY;//posicion Y del enemigo
    int nivel;//nivel del enemigo
    int recompensa;//recompensa que te da
    bool vivo;//si esta vivo o no

    public:
        Enemigos(String nombre, int vidaActual, int vidaMaxima, int ataque, int defensa, float velocidad, int posicionX, int posicionY, int nivel, int recompensa){
            this->nombre = nombre;
            this->vidaActual = vidaActual;
            this->vidaMaxima = vidaMaxima;
            this->ataque = ataque;
            this->defensa = defensa;
            this->velocidad = velocidad;
            this->posicionX = posicionX;
            this->posicionY = posicionY;
            this->nivel = nivel;
            this->recompensa = recompensa;
            this->vivo = true;
        }
        void recibirDanio(int danio){
            vidaActual -= danio;
            if(vidaActual <= 0){ //si la vida actual es menor o igual a 0, el enemigo muere
                vivo = false;
                vidaActual = 0;
            }
        }
        void atacar(Enemigos &enemigo){
            enemigo.recibirDanio(ataque); //el enemigo recibe el daño del ataque
        }
}