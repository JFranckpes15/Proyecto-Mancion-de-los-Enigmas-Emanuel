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

## **Interfaz Grafica**

## **Librerias**

### *Principal.cpp*

### *enemigos.h*

### *grafos.h*

### *mapa.h*
La libreria "mapa.h" contiene la class en la cual se desarrollaran los datos necesarios para dicha class, asi como los espacios por donde el personaje (controlado por el usuario) se movera.

Se usaron datos de tipo short int pues estos solo ocupan 2 bytes de espacio, de esa forma se mantiene más bajo el gasto en memoria.

La class que se utilizara para dimensionar y verificar distintas zonas del mapa sera la siguiente:

    class habitacionEnMapa {
    private:
        short int id;
        std :: string nombre;
        short int ancho; //Espacio horizontal de la habitacion
        short int alto; //Espacio vertical de la habitacion
        bool desbloqueado; //Ayuda a saber si la habitacion esta desbloqueada o no

    public:
        habitacionEnMapa(){ //Constructor por defecto
            id = 0;                 
            nombre = "";
            ancho = 0;
            alto = 0;
            desbloqueado = false; 
        }
        /*Metodos sets y gets...*/
    }

Para la elaboracion de la matriz adyacente se determinaron el numero de habitaciones.
Una vez con las habitaciones ya contadas se les asigno mediante un for su indice, para después poder unirlas mediante un origen y un destino (origen siendo la habitacion a conectar con el indice de la habitacion destino)

### *personaje.h*