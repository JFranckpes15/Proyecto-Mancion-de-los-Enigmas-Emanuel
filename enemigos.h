#include <iostream>
#include <string>
#include "personaje.h"
#include <SFML/Graphics.hpp> //SFML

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
    sf::Texture textura; //Almacena la imagen del enemigo
    sf::Sprite sprite{textura}; //permite mostar la imagen 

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

                sprite.setPosition({float(posicionX), float(posicionY)}); //actualiza la posicion del sprite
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
        
        void cargarImagen(string ruta){ //Esto es para cargar la imagen del enemigo ; //ruta es la direccion de la imagen
            if(textura.loadFromFile(ruta)){ //si la imagen se carga correctamente hace lo siguiente
                sprite.setTexture(textura, true); //le asigna la textura al sprite; //el true es para que se ajuste al tamaño de la imagen
                sprite.setPosition({float(posicionX), float(posicionY)});
            }else{
                cout << "Error al cargar imagen: " << ruta << endl;
            }
        }
        void dibujar(sf::RenderWindow &ventana){ //Recibe la ventana donde se dibujara el enemigo

            if(vivo){ 
                ventana.draw(sprite); //Dibuja la imagen del enemigo

                //Creamos el fondo de la barra de vida
                sf::RectangleShape fondo({60.f, 6.f}); //Rectangulo de 60 pixeles de ancho y 6 de alto
                fondo.setFillColor(sf::Color::Red); //Pinta el fondo de color rojo
                fondo.setPosition({float(posicionX), float(posicionY - 10)}); //Coloca la barra encima del enemigo
                //se calcula cuanta vida le queda al enemigo
                float porcentaje = float(vidaActual) / vidaMaxima; //Calcula la proporcion de vida restante
                sf::RectangleShape barra({60.f * porcentaje, 6.f}); //Crea la barra dependiendo de la vida restante
                barra.setFillColor(sf::Color::Green); //Pinta la vida restante de color verde
                barra.setPosition({float(posicionX), float(posicionY - 10)}); //Coloca la barra verde encima del fondo rojo
                ventana.draw(fondo); //Dibuja el fondo rojo
                ventana.draw(barra); //Dibuja la barra verde sobre el fondo rojo
            }
        }
    };  

    class Sombra : public Enemigos{
        public:
            Sombra(int posicionX, int posicionY)
            : Enemigos("Sombra", 50, 50, 10, 1.0f, posicionX, posicionY){
            }
    };

    class Espectro : public Enemigos{
        public:
            Espectro(int posicionX, int posicionY)
            : Enemigos("Espectro", 40, 40, 15, 2.0f, posicionX, posicionY){
            }
    };

    class EnteOscuro : public Enemigos{
        public:
            EnteOscuro(int posicionX, int posicionY)
            : Enemigos("Ente Oscuro", 100, 100, 30, 0.5f, posicionX, posicionY){
            }
    };

    class Acechador : public Enemigos{
        public:
            Acechador(int posicionX, int posicionY)
            : Enemigos("Acechador", 80, 80, 20, 1.5f, posicionX, posicionY){
            }
    };

    class SombraSuprema : public Enemigos{
        public:
            SombraSuprema(int posicionX, int posicionY)
            : Enemigos("Sombra Suprema", 250, 250, 50, 1.0f, posicionX, posicionY){
            }
    };

