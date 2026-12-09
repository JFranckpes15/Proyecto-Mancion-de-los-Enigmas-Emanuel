#include <iostream>
#include <string>
#include <personaje.h>

using namespace std;

class Enemigos{
    string nombre;//nombre del enemigo
    int vidaActual;//vida actual del enemigo
    int vidaMaxima;//vida maxima del enemigo
    int ataque;//ataque del enemigo
    float velocidad;//velocidad del enemigo
    int posicionX;//posicion X del enemigo
    int posicionY;//posicion Y del enemigo
    bool vivo;//si esta vivo o no

    public:
        Enemigos(string nombre, int vidaActual, int vidaMaxima, int ataque, float velocidad, int posicionX, int posicionY){
            this->nombre = nombre;
            this->vidaActual = vidaActual;
            this->vidaMaxima = vidaMaxima;
            this->ataque = ataque;
            this->velocidad = velocidad;
            this->posicionX = posicionX;
            this->posicionY = posicionY;
            this->vivo = true;
        }
        virtual void recibirDanio(int danio){
            vidaActual -= danio; //se le resta el daño a la vida actual
            if(vidaActual <= 0){ //si la vida actual es menor o igual a 0, el enemigo muere
                vivo = false;
                vidaActual = 0;
            }
        }
        virtual void atacarE(Personaje &personaje){
            if(vivo){
                personaje.recibirDanio(ataque);//Aqui lo que hace es que el enemigo ataca al personaje y le quita vida
            }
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
            cout<< "Velocidad: " << velocidad << endl;
            cout<< "Posicion X: " << posicionX << endl;
            cout<< "Posicion Y: " << posicionY << endl;
        }
        bool estaVivo(){
            return vivo;
        }
    };  
        class Sombra:public Enemigos{//clase Sombra que hereda de Enemigos
            public:
                Sombra(string nombre, int vidaActual, int vidaMaxima, int ataque, int defensa, float velocidad, int posicionX, int posicionY):Enemigos(nombre, vidaActual, vidaMaxima, ataque, defensa, velocidad, posicionX, posicionY){
                    //constructor de la clase Sombra
             }
                
        };
        

       class Espectro : public Enemigos{
        public:
            Espectro(string nombre, int vidaActual, int vidaMaxima,
                 int ataque, int defensa, float velocidad,
                 int posicionX, int posicionY)
            : Enemigos(nombre, vidaActual, vidaMaxima, ataque,
                       defensa, velocidad, posicionX, posicionY){
           
            }
       };
    

        class EnteOscuro : public Enemigos{
            public:
                EnteOscuro(string nombre, int vidaActual, int vidaMaxima,
                       int ataque, int defensa, float velocidad,
                       int posicionX, int posicionY)
              : Enemigos(nombre, vidaActual, vidaMaxima, ataque,
                       defensa, velocidad, posicionX, posicionY){
             };     
        };   
        class Acechador : public Enemigos{
            public:
                Acechador(string nombre, int vidaActual, int vidaMaxima,int ataque, int defensa, float velocidad,int posicionX, int posicionY):
                Enemigos(nombre, vidaActual, vidaMaxima, ataque,
                       defensa, velocidad, posicionX, posicionY){
                };
        };

        class SombraSuprema : public Enemigos{
            public:
                SombraSuprema(string nombre, int vidaActual, int vidaMaxima,int ataque, int defensa, float velocidad,int posicionX, int posicionY):
                Enemigos(nombre, vidaActual, vidaMaxima, ataque,
                       defensa, velocidad, posicionX, posicionY){
                };
        };
        



        