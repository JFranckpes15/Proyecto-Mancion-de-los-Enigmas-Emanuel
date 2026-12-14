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
Descripción

La clase Enemigos se encarga de manejar las características y acciones de los enemigos que aparecerán durante el juego. Tendrán una apariencia de sombras oscuras y diferentes habilidades dependiendo de su tipo.

Atributos

nombre: Nombre del enemigo.
vidaActual: Vida actual del enemigo.
vidaMaxima: Vida máxima del enemigo.
ataque: Daño que puede causar.
defensa: Reduce el daño recibido.
velocidad: Velocidad de movimiento.
posicionX y posicionY: Ubicación dentro del mapa.
recompensa: Recompensa al derrotar al enemigo.
vivo: Indica si el enemigo está vivo o muerto.

Funciones
recibirDanio(): Disminuye la vida del enemigo.
atacar(): Realiza un ataque.
mover(): Cambia la posición del enemigo.
estaVivo(): Verifica si el enemigo sigue vivo.
mostrarInformacion(): Muestra los datos del enemigo.
obtenerRecompensa(): Devuelve la recompensa del enemigo.

## Actualizacion del de enemigos.h 13-12-26

### Estructura DatosEnemigo

Esta estructura permite almacenar los datos numéricos de los enemigos para su posterior escritura y lectura mediante archivos binarios.

Contiene los siguientes atributos:

- `int vidaActual`: Vida actual del enemigo.
- `int vidaMaxima`: Vida máxima del enemigo.
- `int ataque`: Cantidad de daño que puede ocasionar.
- `float velocidad`: Velocidad de movimiento.

### Manejo de archivos binarios

La librería implementa dos funciones para administrar las estadísticas de los enemigos.

#### guardarDatosEnemigos()

Se encarga de almacenar las estadísticas predeterminadas de los cinco tipos de enemigos dentro del archivo binario `accesorios/enemigos.dat`.

Retorna un valor booleano que indica si la escritura se realizó correctamente.

#### leerDatosEnemigo(int id)

Permite recuperar las estadísticas de un enemigo mediante su identificador, utilizando acceso directo al archivo binario mediante `seekg()`.

En caso de presentar algún error de lectura o encontrar datos inválidos, se utilizarán los valores predeterminados correspondientes.

### Herencia de enemigos

La clase `Enemigos` funciona como clase base de cinco clases derivadas, cada una con características e imágenes propias.

| Clase | ID | Vida | Ataque | Velocidad |
|---|---|---|---|---|
| Sombra | 0 | 50 | 10 | 1.0 |
| Espectro | 1 | 40 | 15 | 2.0 |
| EnteOscuro | 2 | 100 | 30 | 0.5 |
| Acechador | 3 | 80 | 20 | 1.5 |
| SombraSuprema | 4 | 250 | 50 | 1.0 |

### Métodos gráficos

#### cargarImagen(string ruta)

Carga la textura correspondiente al enemigo mediante SFML, asignándola a su sprite y ajustando su tamaño a 100 píxeles de ancho, conservando sus proporciones originales.

#### dibujar(sf::RenderWindow &ventana)

Se encarga de representar gráficamente al enemigo dentro de la ventana del videojuego, siempre que este permanezca con vida.

También dibuja una barra de vida compuesta por dos rectángulos:

- Un rectángulo rojo que representa la vida máxima.
- Un rectángulo verde que representa la proporción de vida restante.

### Polimorfismo

La clase Enemigos cuenta con un destructor virtual y los métodos virtuales `recibirDanio()` y `atacarE()`, permitiendo que las clases derivadas puedan implementar comportamientos especializados.

### Administración de memoria

Se deshabilitaron el constructor de copia y el operador de asignación por copia, con la finalidad de evitar problemas relacionados con las referencias entre los sprites y las texturas de SFML.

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