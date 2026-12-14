#ifndef ENEMIGOS_H
#define ENEMIGOS_H
#include <iostream>
#include <string>
#include <fstream>
#include "personaje.h"
#include <SFML/Graphics.hpp>

using namespace std;

// Solo se guardan datos numericos, no sprites ni texturas.
struct DatosEnemigo{
    int vidaActual;
    int vidaMaxima;
    int ataque;
    float velocidad;
};

inline bool guardarDatosEnemigos(){
    DatosEnemigo datos[5] = {
        {50, 50, 10, 1.0f},
        {40, 40, 15, 2.0f},
        {100, 100, 30, 0.5f},
        {80, 80, 20, 1.5f},
        {250, 250, 50, 1.0f}
    };
    ofstream archivo("accesorios/enemigos.dat", ios::binary);
    if(!archivo) return false;
    for(int i = 0; i < 5; i++){
        archivo.write(reinterpret_cast<const char*>(&datos[i]), sizeof(DatosEnemigo));
    }
    archivo.close();
    return !archivo.fail();
}

inline DatosEnemigo leerDatosEnemigo(int id){
    DatosEnemigo datos[5] = {
        {50, 50, 10, 1.0f}, {40, 40, 15, 2.0f},
        {100, 100, 30, 0.5f}, {80, 80, 20, 1.5f},
        {250, 250, 50, 1.0f}
    };
    if(id < 0 || id >= 5) return datos[0];
    ifstream archivo("accesorios/enemigos.dat", ios::binary);
    DatosEnemigo registro{};
    archivo.seekg(id * sizeof(DatosEnemigo), ios::beg);
    if(archivo.read(reinterpret_cast<char*>(&registro), sizeof(DatosEnemigo)) &&
       registro.vidaMaxima > 0 && registro.vidaActual > 0 &&
       registro.vidaActual <= registro.vidaMaxima && registro.ataque >= 0 &&
       registro.ataque <= 32767 && registro.velocidad > 0){
        return registro;
    }
    cerr << "Error al leer enemigo; se usan valores originales" << endl;
    return datos[id];
}

class Enemigos{
    string nombre; //Nombre del enemigo
    int vidaActual; //Vida actual del enemigo
    int vidaMaxima; //Vida maxima del enemigo
    int ataque; //Ataque del enemigo
    float velocidad; //Velocidad del enemigo
    int posicionX; //Posicion X del enemigo
    int posicionY; //Posicion Y del enemigo
    bool vivo; //Si esta vivo o no

    sf::Texture textura; //Almacena la imagen del enemigo
    sf::Sprite sprite{textura}; //Permite mostrar la imagen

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

        Enemigos(string nombre, DatosEnemigo datos, int posicionX, int posicionY)
            : Enemigos(nombre, datos.vidaActual, datos.vidaMaxima, datos.ataque,
                       datos.velocidad, posicionX, posicionY){}

        inline int getPosicionX() const { 
            return posicionX;
         }
        inline int getPosicionY() const {
            return posicionY;
         }
        inline float getVelocidad() const { 
            return velocidad; 
        }
        inline int getVidaActual() const { 
            return vidaActual; 
        }
        inline int getVidaMaxima() const { 
            return vidaMaxima; 
        }
        inline int getAtaque() const { 
            return ataque; 
        }

        //Destructor virtual
        virtual ~Enemigos() = default;

        //Evita copiar enemigos con sprites ligados a otras texturas
        Enemigos(const Enemigos&) = delete;
        Enemigos& operator=(const Enemigos&) = delete;

        virtual void recibirDanio(int danio){
            if(vivo && danio > 0){
                vidaActual -= danio; //Se le resta el daño a la vida actual

                if(vidaActual <= 0){
                    vivo = false;
                    vidaActual = 0;
                }
            }
        }

        virtual void atacarE(Jugador &personaje){
            if(vivo){
                personaje.recibirDanno(static_cast<short int>(ataque)); //El enemigo ataca al personaje
            }
        }

        void mover(int x, int y){
            if(vivo){
                posicionX += x; //Se mueve en X
                posicionY += y; //Se mueve en Y

                //Actualiza la posicion de la imagen
                sprite.setPosition({float(posicionX), float(posicionY)});
            }
        }

        void mostrarInformacion(){
            cout << "Nombre: " << nombre << endl;
            cout << "Vida Actual: " << vidaActual << endl;
            cout << "Vida Maxima: " << vidaMaxima << endl;
            cout << "Ataque: " << ataque << endl;
            cout << "Velocidad: " << velocidad << endl;
            cout << "Posicion X: " << posicionX << endl;
            cout << "Posicion Y: " << posicionY << endl;
        }

        bool estaVivo(){
            return vivo;
        }

        void cargarImagen(string ruta){

            //Comprueba si la imagen se carga correctamente
            if(textura.loadFromFile(ruta)){

                //Le asigna la textura al sprite
                sprite.setTexture(textura, true);

                //Coloca la imagen en la posicion del enemigo
                sprite.setPosition({float(posicionX), float(posicionY)});

                //Calcula la escala para que mida 100 pixeles de ancho
                float escala = 100.f / textura.getSize().x;

                //Ajusta el tamaño de la imagen
                sprite.setScale({escala, escala});

            }else{
                cout << "Error al cargar imagen: " << ruta << endl;
            }
        }

        void dibujar(sf::RenderWindow &ventana){

            if(vivo){

                //Dibuja la imagen del enemigo
                ventana.draw(sprite);

                //Creamos el fondo de la barra de vida
                sf::RectangleShape fondo({60.f, 6.f});

                //Pinta el fondo de color rojo
                fondo.setFillColor(sf::Color::Red);

                //Coloca la barra encima del enemigo y centrada
                fondo.setPosition({float(posicionX + 20), float(posicionY - 10)});

                //Calcula la proporcion de vida restante
                float porcentaje = float(vidaActual) / vidaMaxima;

                //Crea la barra dependiendo de la vida restante
                sf::RectangleShape barra({60.f * porcentaje, 6.f});

                //Pinta la vida restante de color verde
                barra.setFillColor(sf::Color::Green);

                //Coloca la barra verde encima del fondo rojo
                barra.setPosition({float(posicionX + 20), float(posicionY - 10)});

                //Dibuja el fondo rojo
                ventana.draw(fondo);

                //Dibuja la barra verde
                ventana.draw(barra);
            }
        }
};


//CLASES HIJAS

class Sombra : public Enemigos{
    public:
        Sombra(int posicionX, int posicionY)
        : Enemigos("Sombra", leerDatosEnemigo(0), posicionX, posicionY){

            cargarImagen("accesorios/Imagenes Enemigos/Sombra.png");
        }
};


class Espectro : public Enemigos{
    public:
        Espectro(int posicionX, int posicionY)
        : Enemigos("Espectro", leerDatosEnemigo(1), posicionX, posicionY){

            cargarImagen("accesorios/Imagenes Enemigos/Espectro.png");
        }
};


class EnteOscuro : public Enemigos{
    public:
        EnteOscuro(int posicionX, int posicionY)
        : Enemigos("Ente Oscuro", leerDatosEnemigo(2), posicionX, posicionY){

            cargarImagen("accesorios/Imagenes Enemigos/Ente Oscuro.png");
        }
};


class Acechador : public Enemigos{
    public:
        Acechador(int posicionX, int posicionY)
        : Enemigos("Acechador", leerDatosEnemigo(3), posicionX, posicionY){

            cargarImagen("accesorios/Imagenes Enemigos/Acechador.png");
        }
};


class SombraSuprema : public Enemigos{
    public:
        SombraSuprema(int posicionX, int posicionY)
        : Enemigos("Sombra Suprema", leerDatosEnemigo(4), posicionX, posicionY){

            cargarImagen("accesorios/Imagenes Enemigos/Sombra Suprema.png");
        }
};
#endif // ENEMIGOS_H
