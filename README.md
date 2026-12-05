# PROYECTO MANSION DE LOS MISTERIOS

## **Integrantes**
    >José Francisco Pérez Solórzano ID-572693
    >Ulises Emanuel Medina Flores ID-
    >Emanuel Pérez Flores ID- 569043
    >Diego Anuar Barzalobre Palomino ID-574351

## **Descripcion General**
El proyecto consta de un videojuego programado en c++, la libreria grafica empleada para esto es SMFL ademas de algunas librerias de autoria prpia del equipo, las cuales seran listadas con una descripcion del funcionamiento más adelante

### *Reseña del juego*

### *Jugabilidad*

## **Librerias**
### *Principal.cpp*

### *enemigos.h*

### *grafos.h*

### *mapa.h*

### *personaje.h*
La libreria "*personaje.h*" contiene la estructura en la que se basa el personaje, la cual esta programada de la siguiente forma
```
struct personaje {
    std :: string nombre;
    short int vida;
    pair <short int, short int> cordenadas;
    objetos* inventario;
};
```
se usaron datos de tipo *short int* pues estos solo ocupan 2 bytes de espacio, de esa forma se mantiene más bajo el gasto en memoria.
Las clases de los objetos parten de la *objeto*, la cual es la siguiente
```
class objetos{
    protected:
    short int id;
    std :: string nombre;
    short int cantidad;

    public:
    objetos(){
        this -> id = 0;
        this -> nombre = "";
        this -> cantidad = 0;
    }
    /*Resto de sets y gets*/
}
```
Esta es la clase base de la cual salen el reto de clases para los objetos

#### *Clase Arma*
#### *Clase armadura*
#### *Clase escudo*
#### *Clase Posion*
#### *Clse mochila*