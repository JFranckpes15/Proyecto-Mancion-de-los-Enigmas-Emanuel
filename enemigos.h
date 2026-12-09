#include <iostream>
#include <string>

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
    bool vivo;//si esta vivo o no

    public:
        Enemigos(string nombre, int vidaActual, int vidaMaxima, int ataque, int defensa, float velocidad, int posicionX, int posicionY){
            this->nombre = nombre;
            this->vidaActual = vidaActual;
            this->vidaMaxima = vidaMaxima;
            this->ataque = ataque;
            this->defensa = defensa;
            this->velocidad = velocidad;
            this->posicionX = posicionX;
            this->posicionY = posicionY;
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

        
        void mover(int x, int y){
            if(vivo){ //Esto es por si el enemigo esta vivo, si no esta vivo no se puede mover
                posicionX += x; //se mueve en X
                posicionY += y; //se mueve en Y
            }   
        }
        void mostrarInformacion(){
            cout<< "Nombre: " << nombre << endl;
            cout<< "Vida Actual: " << vidaActual << endl;   
            cout<< "Vida Maxima: " << vidaMaxima << endl;
            cout<< "Ataque: " << ataque << endl;
            cout<< "Defensa: " << defensa << endl;
            cout<< "Velocidad: " << velocidad << endl;
            cout<< "Posicion X: " << posicionX << endl;
            cout<< "Posicion Y: " << posicionY << endl;
        }
        bool estaVivo(){
            return vivo;
        }
        
    };