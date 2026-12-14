# PROYECTO MANSION DE LOS MISTERIOS

## **Integrantes**
    -José Francisco Pérez Solórzano ID- 572693
    -Ulises Emanuel Medina Flores ID- 575433
    -Emmanuel Pérez Flores ID- 569043
    -Diego Anuar Barzalobre Palomino ID- 574351

## **Interfaz Grafica**
Se configuró el entorno de desarrollo (SFML) en Visual Studio Code utilizando la librería SFML 3.1.0 junto con el compilador MinGW (UCRT64) bajo el estándar C++17.

## **Descripcion General**
El proyecto consta de un videojuego programado en c++, la libreria grafica empleada para esto es SMFL ademas de algunas librerias de autoria prpia del equipo, las cuales seran listadas con una descripcion del funcionamiento más adelante.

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

### *grafos.h*

Este archivo se encarga de la representacion logica de la mansion mediante un grafo no dirigido, utilizando una lista de adyacencia.

El grafo cuenta con 20 vertices que representan las habitaciones y zonas de la mansion, asi como 19 aristas que representan las conexiones entre ellas.

#### Clases utilizadas

- **Conexion:** Almacena el ID de la habitacion destino y los estados de la conexion (bloqueada, secreta y descubierta).
- **Grafo:** Administra las conexiones entre las habitaciones mediante un arreglo de 20 vectores de tipo Conexion.

#### Metodos de la clase Grafo

ConectarHabitaciones(): Establece una conexion entre dos habitaciones en ambos sentidos.
ExisteConexion(): Verifica si existe una conexion directa.
EstaBloqueada(): Consulta si una conexion esta bloqueada.
EsSecreta(): Verifica si una conexion es secreta.
EstaDescubierta(): Consulta si una conexion ya fue descubierta.
PuedePasar(): Determina si el jugador puede pasar de una habitacion a otra.
DesbloquearConexion(): Desbloquea una conexion en ambos sentidos.
DescubrirConexion(): Registra el descubrimiento de un pasadizo secreto en ambos sentidos.
BFS(): Encuentra la ruta mas corta entre dos habitaciones accesibles. 
DFS(): Obtiene las habitaciones accesibles desde una habitacion de origen. 
DFSRecursivo(): Metodo auxiliar privado que realiza el recorrido en profundidad mediante recursividad. 

#### Justificacion de la estructura de datos

Se utilizo una lista de adyacencia debido a que la mansion cuenta con pocas conexiones respecto a la cantidad de habitaciones. Esto permite almacenar unicamente las conexiones existentes y facilita su consulta, modificacion y recorrido.

#### Librerias utilizadas

- **iostream:** Entrada y salida de datos.
- **vector:** Almacenamiento de las conexiones de cada habitacion.
- **queue:** Se utilizara para implementar el algoritmo BFS.

#### Sintaxis y metodos de la STL

- **std::** Permite acceder a los elementos del espacio de nombres de la biblioteca estandar de C++.
- **vector:** Contenedor que permite almacenar elementos de manera dinamica.
- **push_back():** Agrega un elemento al final de un vector.
- **size():** Retorna la cantidad de elementos almacenados en un vector.
- **queue:** Contenedor de tipo cola que funciona mediante el principio FIFO (First In, First Out).

#### Algoritmos implementados

**BFS (Busqueda en anchura)**

Se utiliza para encontrar la ruta mas corta entre dos habitaciones de la mansion, considerando la cantidad de conexiones que se deben recorrer.
Para su implementacion se utiliza una cola, un arreglo de vertices visitados y un arreglo de predecesores que permite reconstruir la ruta encontrada.
El algoritmo considera unicamente las conexiones accesibles mediante el metodo PuedePasar(), evitando atravesar puertas bloqueadas o pasadizos secretos que aun no han sido descubiertos.

**DFS (Busqueda en profundidad)**

Se utiliza para conocer todas las habitaciones accesibles desde una habitacion de origen.
Su implementacion se realiza mediante recursividad, utilizando un arreglo de vertices visitados y un vector que almacena el orden del recorrido.
Se utiliza un metodo auxiliar privado llamado DFSRecursivo(), el cual es llamado desde el metodo publico DFS().
Al igual que BFS, considera unicamente las conexiones accesibles para el jugador.

#### Estructuras de datos utilizadas

Grafo: Representacion de las habitaciones y sus conexiones.
    El grafo se implemento mediante una lista de adyacencia,
    utilizando un arreglo de 20 vectores de tipo Conexion,
    donde cada vector almacena las conexiones correspondientes
    a una habitacion de la mansion.
Cola: Almacenamiento de las habitaciones pendientes de visitar en BFS. 
Otras Estructuras massencilla vistas antes

### *mapa.h*

La librería "mapa.h" contiene las clases encargadas de representar las habitaciones de la mansión, sus dimensiones, fondos, matrices de colisión y las coordenadas de las puertas que conectan una habitación con otra.

Se utilizaron datos de tipo `short int` para almacenar los identificadores, dimensiones y valores de las matrices, ya que los números que se manejan no requieren un rango demasiado grande.

#### `Clase habitacionEnMapa`

Esta clase contiene los atributos necesarios para representar una habitación de manera individual.

```cpp
class habitacionEnMapa{
    private:
        short int id;
        std :: string nombre;
        short int ancho;
        short int alto;
        std :: string rutaImagen;
        std :: vector<std :: vector<short int>> matrizColision;
        std :: vector<PuertaMapa> puertas;

    public:
        /*METODOS SET, GET Y DE COLISION*/
};
```

Los atributos que se manejan son:

- **id:** Identificador de cada habitación.
- **nombre:** Nombre de la habitación.
- **ancho y alto:** Dimensiones establecidas en el boceto original del mapa.
- **rutaImagen:** Dirección del archivo PNG correspondiente al fondo de la habitación.
- **matrizColision:** Matriz que permite identificar los espacios por donde puede desplazarse el personaje.
- **puertas:** Vector que almacena las coordenadas y destinos de las puertas de cada habitación.

#### `Dimensiones y matriz de colision`

Para determinar las dimensiones de las habitaciones y sus matrices de colisión se utilizaron las siguientes constantes:

```cpp
constexpr short int TAM_UNIDAD = 64;
constexpr short int TAM_CELDA = 32;
constexpr short int SUBDIVISION = TAM_UNIDAD / TAM_CELDA;
```

Cada unidad del boceto original equivale a 64 píxeles, mientras que cada celda de la matriz de colisión equivale a 32 píxeles. Esto permite tener una mayor precisión al momento de determinar los espacios por donde puede pasar el personaje.

Por ejemplo, H3 tiene unas dimensiones originales de 11 x 9 unidades, por lo que su matriz de colisión tiene 22 columnas y 18 filas.

Para almacenar las matrices se utilizaron vectores bidimensionales, debido a que no todas las habitaciones tienen las mismas dimensiones.

Los valores que se manejan dentro de las matrices son los siguientes:

| Valor | Descripción |
|-------|-------------|
| 0 | Espacio libre |
| 1 | Pared, mueble u obstáculo |
| 2 | Puerta abierta |
| 3 | Puerta bloqueada |
| 4 | Puerta secreta |
| 5 | Ubicación de un objeto |

Para la elaboración de las matrices se desarrolló un programa de prueba utilizando SFML, el cual permitía visualizar el fondo de cada habitación y asignar manualmente los valores de las celdas mediante el mouse.

Las matrices se guardaron en archivos TXT dentro de la carpeta:

`accesorios/Colisiones/`

De esta manera no fue necesario escribir todos los valores directamente dentro del código de la librería.

#### `METODOS DE COLISION`

```cpp
inline short int getCelda(short int x, short int y){
    if(x >= 0 && x < getColumnasColision() &&
       y >= 0 && y < getFilasColision()){
        return matrizColision[y][x];
    }
    return 1;
}
```

Este método permite consultar el valor de una celda mediante sus coordenadas. En caso de que las coordenadas estén fuera de los límites de la matriz, se devuelve un 1 para que se considere como un obstáculo.

```cpp
inline bool puedeCaminar(short int x, short int y){
    short int valor = getCelda(x, y);
    return valor == 0 || valor == 2;
}
```

Se utiliza para determinar si una celda permite el desplazamiento del personaje. Los valores que permiten el paso son el 0 y el 2.

También se cuenta con los siguientes métodos:

- `setCelda()`: Permite modificar el valor de una celda.
- `getColumnasColision()`: Devuelve la cantidad de columnas de la matriz.
- `getFilasColision()`: Devuelve la cantidad de filas de la matriz.
- `inicializarMatrizColision()`: Inicializa la matriz dependiendo de las dimensiones de la habitación.
- `cargarMatrizColision()`: Recupera los valores almacenados en el archivo TXT correspondiente a la habitación.

En caso de que una matriz no pueda cargarse correctamente, se bloquean sus celdas para evitar que el personaje pueda desplazarse por una habitación sin colisiones definidas.

#### `Estructura PuertaMapa`

Para almacenar la ubicación de las puertas se utilizó la siguiente estructura:

```cpp
struct PuertaMapa{
    short int destino;
    short int xInicio;
    short int yInicio;
    short int xFin;
    short int yFin;
};
```

Se decidió manejar las puertas mediante un rango de coordenadas debido a que una puerta puede ocupar varias celdas de la matriz.

El atributo `destino` almacena el ID de la habitación a la que conduce la puerta, mientras que los demás atributos delimitan el espacio que ocupa.

Cada habitación cuenta con un vector de estas estructuras, ya que la cantidad de puertas puede variar dependiendo de la habitación.

```cpp
inline short int getDestinoPuerta(short int x, short int y){

    short int valor = getCelda(x, y);

    if(valor != 2 && valor != 3 && valor != 4){
        return -1;
    }

    for(int i = 0; i < puertas.size(); i++){

        if(x >= puertas[i].xInicio &&
           x <= puertas[i].xFin &&
           y >= puertas[i].yInicio &&
           y <= puertas[i].yFin){

            return puertas[i].destino;
        }
    }

    return -1;
}
```

Mediante una búsqueda lineal en el vector de puertas se determina si las coordenadas pertenecen a alguna de ellas. En caso de encontrarla, se devuelve el ID de la habitación destino.

Antes de realizar la búsqueda se verifica que la celda realmente corresponda a una puerta, ya que algunas puertas no tienen una forma completamente rectangular.

#### `Posiciones de llegada`

Para evitar que el personaje aparezca encima de una puerta al cambiar de habitación, se implementó el método `getPosicionLlegada()`.

Este método busca la puerta que conecta con la habitación de origen y calcula sus coordenadas centrales.

Posteriormente se recorre la matriz de colisión buscando una celda libre cercana a dicha puerta. Para calcular la distancia se utiliza la siguiente operación:

```cpp
int distancia = std :: abs(columna - centroX)
              + std :: abs(fila - centroY);
```

Esta operación corresponde a la distancia Manhattan, la cual permite calcular la distancia entre dos puntos dentro de una matriz utilizando sus coordenadas horizontales y verticales.

Se conserva la celda libre con la menor distancia y se devuelven sus coordenadas mediante parámetros por referencia.

#### `Clase Mapa`

La clase Mapa se encarga de almacenar y administrar todas las habitaciones de la mansión.

```cpp
class Mapa{
    private:
        habitacionEnMapa habitaciones[20];

    public:
        /*CONSTRUCTOR Y METODOS DE CONSULTA*/
};
```

Se utilizó un arreglo de 20 habitaciones, ya que desde la elaboración del boceto se conocía la cantidad de espacios que tendría el mapa, incluyendo la salida de la mansión.

Dentro del constructor se asignan los identificadores, nombres, dimensiones y rutas de las imágenes. Posteriormente se inicializan y cargan las matrices de colisión y se registran las puertas de cada habitación.

Debido a que el arreglo de habitaciones es privado, se implementaron métodos públicos para consultar la información desde las demás librerías del proyecto.

#### `METODOS PUBLICOS DE MAPA`

| Método | Funcionamiento |
|--------|----------------|
| `getIdHabitacion(posicion)` | Devuelve el ID de una habitación. |
| `getRutaImagenHabitacion(posicion)` | Devuelve la ruta de su fondo. |
| `getAnchoHabitacion(posicion)` | Devuelve su ancho original. |
| `getAltoHabitacion(posicion)` | Devuelve su alto original. |
| `getCelda(idHabitacion, x, y)` | Consulta el valor de una celda. |
| `puedeCaminar(idHabitacion, x, y)` | Determina si una celda permite el desplazamiento. |
| `setCelda(idHabitacion, x, y, valor)` | Modifica el valor de una celda. |
| `getDestinoPuerta(idHabitacion, x, y)` | Devuelve el ID de la habitación destino o -1 si no existe una puerta. |
| `getPosicionLlegada(destino, origen, x, y)` | Obtiene las coordenadas de llegada a otra habitación. |
| `getHabitacionInicial()` | Devuelve el ID de la habitación donde comienza el juego. |
| `getPosicionInicialX()` | Devuelve la coordenada inicial en X. |
| `getPosicionInicialY()` | Devuelve la coordenada inicial en Y. |

El personaje comienza en H3, correspondiente a la habitación con ID 16, en las coordenadas (10,10) de su matriz de colisión.

#### `Integracion con las demas librerias`

La librería mapa.h se encarga de la representación física de las habitaciones, mientras que grafos.h se encarga de manejar las conexiones y las restricciones de acceso entre ellas.

Para consultar si el personaje puede desplazarse por una celda se puede utilizar:

```cpp
mapa.puedeCaminar(idHabitacion, x, y);
```

En caso de manejar el desplazamiento del personaje mediante píxeles, las coordenadas deben convertirse a celdas antes de realizar la consulta:

```cpp
int celdaX = posicionX / TAM_CELDA;
int celdaY = posicionY / TAM_CELDA;
```

Estas operaciones consideran las dimensiones originales del mapa. En caso de redimensionar gráficamente el fondo, se debe tomar en cuenta la escala utilizada.

Para realizar una transición entre habitaciones se puede consultar primero el destino de la puerta:

```cpp
short int destino = mapa.getDestinoPuerta(idHabitacion, x, y);
```

Una vez comprobado mediante el grafo que se permite el acceso, se pueden obtener las coordenadas de llegada:

```cpp
short int llegadaX, llegadaY;

if(mapa.getPosicionLlegada(destino, idHabitacion,
                         llegadaX, llegadaY)){
    /*ACTUALIZAR HABITACION Y COORDENADAS DEL PERSONAJE*/
}
```

El destino 0 corresponde a la salida de la mansión, por lo que no requiere calcular una posición de llegada.

La detección de proximidad, la interacción mediante la tecla E, la validación de llaves y el cambio de habitación se realizan durante la integración con las demás librerías.

Al desbloquear o descubrir una puerta se debe mantener actualizado su estado tanto en el grafo como en la matriz de colisión, según corresponda.

#### `Pruebas realizadas`

Durante el desarrollo de la librería se realizaron diferentes pruebas para comprobar su funcionamiento antes de integrarla con el resto del proyecto.

- Carga de las 19 matrices de colisión.
- Registro de 37 puertas, considerando las conexiones de ida y vuelta y la salida de la mansión.
- Validación de las 424 celdas correspondientes a puertas.
- Comprobación de los destinos de las puertas.
- Comprobación de las coordenadas de llegada.
- Validación de la posición inicial del personaje.
- Pruebas gráficas de las transiciones entre habitaciones utilizando SFML.

Las pruebas automáticas finalizaron con 0 errores y posteriormente se comprobó de manera visual que las puertas dirigieran a las habitaciones correspondientes.

Estas pruebas se realizaron de manera independiente, por lo que las interacciones con el personaje, el inventario y las restricciones del grafo deberán comprobarse durante la integración final.

#### `Apoyo de inteligencia artificial`

Durante el desarrollo del mapa se utilizaron herramientas de inteligencia artificial como apoyo para la generación de los fondos en pixel art, la resolución de dudas de programación, la elaboración de algunos fragmentos de código y la corrección de errores.

También se utilizaron como apoyo para desarrollar los programas de prueba de las matrices de colisión y las transiciones entre habitaciones.

Las propuestas obtenidas fueron revisadas, adaptadas y probadas durante el desarrollo del mapa.

### *personaje.h*
se usaron datos de tipo *short int* pues estos solo ocupan 2 bytes de espacio, de esa forma se mantiene más bajo el gasto en memoria.
#### `ATRIBUTOS`
La libreria "*personaje.h*" contiene la clase en la que se basa el personaje, la cual esta programada de la siguiente forma.
```
class Personaje{
    private:
    std :: string nombre;
    short int vida;
    protected:
    std::pair <short int, short int> coordenadas;
    /*METODOS EN EL PUBLIC*/
};
```
Las cordenadas las manejamos como un pair de dos short int.

De la clase personaje deriva la Clase jugador, por eso se agrego como un dato protegido. El Jugador solo agrega como atributos:
```
class Jugador : public Personaje{
    private:
    Objetos** inventario;
    armadura* espacioDeArmadura;
    armas* espacioDeArma;
    /*METODOS EN EL PUBLIC*/
}
```
#### `METODOS`
Consta de varios metodos set y get, tracicionales, que sirven para llenar los espacios de atributos de las clases. Pero tenemos varios metodos como más especificos:
```
void cambiarPosicion() override{
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            coordenadas.second++;
        /**/
}
```
Revisa el imput que manda el teclado y si se presionan las teclas validas, las coordenadas del personaje se cambian conforme la tecla presionadaas.

```
short int atacar() override {
        int i=0;
        if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X) && !(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C) || sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))){
            if(espacioDeArma == nullptr){return 1;}
            return 1 + espacioDeArma->getDannoArma();
        }
        return 0;
    }
```
Revisa las teclas que presionas y revisa que no se este presionando el boton para cubrirse y de esa forma no permite atacar mientras te cubres.

```
void recibirDanno(short int dannoRecibido){
    int i = 0;

    while(i < 5){
        if(inventario[i]->getIdObjetos() == 0 && !inventario[i]->getEstaRoto() && /*CONDICIONES DE TECLAS PRECIONADAS*/){
            inventario[i]->PerderDurabilidad(dannoRecibido);
            dannoRecibido -= inventario[i]->calcularAbsorcionDeDanno(dannoRecibido);
            break;
        }
        i++;
    }

    /*REDUCCION DEL DAÑO DE LA ARMADURA*/

    vida -= dannoRecibido;
}
```
Realiza una busqueda Lineal en el inventario buscando un escudo para hacer los calculos nesesarios de cuanto daño recivira el personaje.

### *Objetos.h*

Esta librería contiene las clases encargadas de representar los diferentes objetos que pueden encontrarse y utilizarse dentro del videojuego. Para su implementación se utilizó la herencia y el polimorfismo, permitiendo manejar los distintos tipos de objetos mediante una misma clase base.

La clase principal es `Objetos`, de la cual derivan las clases `armas`, `armadura` y `Posion`. A su vez, la clase `escudo` deriva de `armadura`, debido a que comparte algunas de sus características, como la capacidad de absorber daño.

#### `Clase Objetos`

La clase `Objetos` funciona como clase base para todos los objetos del videojuego. Contiene los atributos generales que comparten todos ellos:

    class Objetos{
        private:
        short int IdObjeto;
        std :: string nombreObjeto;
        short int CantidadObjetos;
        /*METODOS EN EL PUBLIC*/
    };

Se utilizaron tres atributos principales:

- **IdObjeto:** Identificador numérico del objeto, utilizado para reconocer su tipo.
- **nombreObjeto:** Cadena de caracteres que almacena el nombre del objeto.
- **CantidadObjetos:** Indica cuántas unidades de ese objeto se poseen.

Además, cuenta con métodos `set` y `get` para modificar y consultar sus atributos.

Una característica importante de esta clase es que contiene métodos virtuales relacionados con las propiedades particulares de sus clases derivadas. Estos métodos permiten acceder a las características de los objetos mediante punteros de tipo `Objetos`, sin necesidad de conocer directamente la clase a la que pertenecen.

Los métodos virtuales tienen implementaciones predeterminadas que no realizan ninguna operación o devuelven valores por defecto. Esto permite que las clases derivadas sobrescriban únicamente los métodos que necesitan.

También se implementó un destructor virtual para garantizar una destrucción adecuada de los objetos cuando se manejan mediante punteros a la clase base.

#### `Clase armas`

Esta clase deriva directamente de `Objetos` y representa las armas que puede utilizar el jugador.

Su atributo particular es:

    short int danno;

Este atributo almacena la cantidad de daño que puede realizar el arma.

Sobrescribe los siguientes métodos virtuales:

- `setDannoArma()`: Permite modificar el daño del arma.
- `getDannoArma()`: Devuelve el daño que realiza.

De esta manera, cuando se tiene un puntero de tipo `Objetos` que apunta a un objeto `armas`, es posible consultar o modificar su daño mediante el polimorfismo.

#### `Clase armadura`

Esta clase también deriva de `Objetos` y representa las armaduras que permiten reducir el daño recibido por el jugador.

Su atributo principal es:

    float AbsorcionDeDanno;

Se utiliza un dato de tipo `float` debido a que la absorción se representa mediante un porcentaje expresado en un intervalo de 0.0 a 1.0.

Por ejemplo, una absorción de 0.5 representa una reducción del 50% del daño recibido.

Entre sus métodos principales se encuentran:

- `setAbsorcionDeDanno()`: Modifica el porcentaje de absorción. Se verifica que el valor se encuentre entre 0.0 y 1.0.
- `getAbsorcionDeDanno()`: Devuelve el porcentaje de absorción.
- `calcularAbsorcionDeDanno()`: Recibe el daño que se pretende calcular y devuelve la cantidad de daño que será absorbida por la armadura.

Para realizar este último cálculo se utiliza la siguiente operación:

    return static_cast<short int>(
        AbsorcionDeDanno * dannoRecibido + 0.50
    );

Se agrega 0.50 para redondear el resultado al convertirlo a un número entero.

#### `Clase escudo`

La clase `escudo` deriva de `armadura`, por lo que hereda tanto sus atributos como sus métodos. Esto permite reutilizar el funcionamiento de absorción de daño sin tener que implementarlo nuevamente.

Además, incorpora dos atributos propios:

    short int durabilidad;
    bool EstaRoto;

- **durabilidad:** Representa la resistencia restante del escudo.
- **EstaRoto:** Indica mediante un valor booleano si el escudo se encuentra roto.

Sus métodos principales son:

- `setDurabilidad()` y `getDurabilidad()`: Permiten modificar y consultar la durabilidad.
- `setEstaRoto()` y `getEstaRoto()`: Permiten modificar y consultar el estado del escudo.
- `PerderDurabilidad()`: Reduce la durabilidad del escudo dependiendo del daño recibido.

Cuando el escudo ya está roto, el método `PerderDurabilidad()` termina su ejecución sin realizar modificaciones. En caso contrario, calcula cuánto daño absorbe y reduce su durabilidad. Si esta llega a cero o a un valor inferior, el atributo `EstaRoto` cambia a `true`.

#### `Clase Posion`

Esta clase deriva directamente de `Objetos` y representa las pociones que permiten recuperar vida al jugador.

Cuenta con un único atributo particular:

    short int cantidadDeCuracion;

Este atributo almacena la cantidad de vida que puede recuperar el jugador al utilizar la poción.

Sus métodos son:

- `setCantidadDeCuracion()`: Permite modificar la cantidad de vida que recupera.
- `getCantidadDeCuracion()`: Devuelve la cantidad de vida que puede recuperar.

#### `Clase Nota`
Las notas son una clase que solo almacenan un dato y un metodo que guarde y devuelve un texto
```
class Nota : public Objetos{
    private:
    std :: string texto;

    public:
    /*CONSTRUCTOR POR DEFECTO*/

    const std::string& getTextoDeNota() const override {return texto;}
};
```

#### `Implementación del polimorfismo`

Una de las principales razones para implementar esta estructura fue permitir que el inventario del jugador pudiera almacenar diferentes tipos de objetos utilizando un mismo tipo de puntero:

    Objetos** inventario;

De esta manera, el inventario puede contener armas, armaduras, escudos y pociones sin necesidad de crear un arreglo independiente para cada tipo de objeto.

Gracias a los métodos virtuales y a la sobrescritura mediante `override`, es posible acceder a las propiedades particulares de cada objeto a través de un puntero de tipo `Objetos`, permitiendo que se ejecute la implementación correspondiente a la clase real del objeto.

### *diseño del mapa*
    Se realizó el primer boceto del mapa de la mansión, en el
    que se definió cómo estarán distribuidas las 20 habitaciones
    del juego.

    Este boceto nos servirá como base para definir las medidas
    de cada habitación, sus conexiones, la ubicación de las puertas
    y los espacios por donde podrá moverse el personaje. También
    nos ayudará a diseñar las imágenes y texturas en pixel art.

    [Consultar el boceto del mapa](accesorios/Fondos/boceto_mapa.pdf)

## *Guion*

### 1. El despertar

El personaje despierta en H3, en el segundo piso de una mansión desconocida. Encuentra una espada junto a la cama y la recoge antes de salir. Al explorar descubre que la salida principal está cerrada y que tendrá que buscar una forma de escapar.

### 2. Exploración del segundo piso

Al salir de H3 puede recorrer el pasillo y visitar H1, donde encuentra la primera curación. En H2 se encuentra con el monstruo 1 y descubre la llave del billar sobre un mueble. En el cine se encuentra con el monstruo 2.

Si se acerca a la entrada oculta del pasillo, descubre una habitación secreta que contiene el escudo.

### 3. Descenso al primer piso

El personaje baja al vestíbulo y puede explorar las habitaciones abiertas. En la cocina encuentra la segunda curación. En el comedor se enfrenta al monstruo 3 y en el garaje al monstruo 4.

También puede recorrer el jardín y el almacén, donde encuentra la tercera y última curación.

### 4. El billar y el acceso secreto

Con la llave encontrada en H2, el personaje entra al billar, donde se encuentra con el monstruo 5. Dentro de la habitación encuentra la llave del sótano.

Desde el billar puede pasar al baño y, al acercarse a la entrada oculta, descubrir la segunda habitación secreta, donde se encuentra la armadura.

### 5. El sótano y la biblioteca

El personaje entra al sótano con la llave obtenida en el billar y se enfrenta al monstruo 6. Entre los objetos del escenario encuentra la llave de la biblioteca.

Regresa al segundo piso y entra en la biblioteca, donde lo espera el monstruo 7. En esta habitación encuentra la última llave, la de la puerta principal de la mansión.

### 6. El escape

Con la última llave en su poder, el personaje vuelve al vestíbulo, abre la puerta principal y logra escapar.

La partida termina al salir de la mansión. El recorrido puede variar según las habitaciones que decida explorar; la armadura, el escudo y las tres curaciones son los únicos objetos adicionales a la espada y las llaves.

## Registro de cambios — 11/12/2026

### Sistema de inventario
- Implementación de una interfaz gráfica de inventario accesible mediante la tecla `G`.
- Incorporación de cinco espacios para el almacenamiento de objetos.
- Visualización de los objetos mediante imágenes dentro del inventario.
- Implementación del intercambio de posiciones entre objetos.
- Reorganización automática del inventario, desplazando los espacios vacíos hacia el final.

### Sistema de combate
- Implementación de las interacciones de ataque del jugador.
- Incorporación del cálculo de daño en función del arma disponible en el inventario.
- Integración de objetos mediante herencia y polimorfismo.

### Sistema de curación
- Implementación del consumo de pociones.
- Actualización de la vida del jugador al utilizar objetos curativos.
- Corrección de errores al intentar superar el límite máximo de vida.
- Validación del consumo consecutivo de pociones.

### Mejoras generales
- Incorporación de funciones auxiliares para la administración del inventario.
- Corrección de errores durante la ejecución.
- Realización de pruebas individuales de las funcionalidades implementadas.
- Actualización del archivo `.gitignore` para excluir archivos de prueba, ejecutables temporales y configuraciones locales de Visual Studio Code.
## **Novedades 13-12-26**

### *personaje.h*

#### `Movimiento del jugador`

Se agregó a la clase `Personaje` el atributo protegido `habitacionActual`, pues podemos tener las mismas coordenadas en dos habitaciones distintas. También se agregaron sus respectivos métodos `setHabitacionActual()` y `getHabitacionActual()`.

Se modificó el método `cambiarPosicion()` tanto en la clase padre como en la clase `Jugador`. Ahora recibe por referencia el mapa y el grafo.

```cpp
void cambiarPosicion(Mapa& mapa, Grafo& grafo) override
```

Antes modificábamos directamente las coordenadas del jugador al presionar una tecla. Ahora guardamos el desplazamiento en dos variables de tipo *short int*, `dx` y `dy`, y revisamos la casilla a la que se quiere mover el jugador antes de cambiar sus coordenadas.

Se corrigió el tiempo entre movimientos y se agregó el método `puedeDesplazarseEnElMapa()`. Cuando el jugador se mueve en diagonal se revisan también las dos casillas laterales, pues de otra forma podía pasar entre las esquinas de dos paredes.

#### `Cambio de habitación e interacción con puertas`

Se agregó el método `cambiarHabitacion()`. Mediante `getDestinoPuerta()` obtenemos el número de la habitación a la que conduce la puerta y con `getPosicionLlegada()` obtenemos las coordenadas en las que aparecerá el jugador tomando en cuenta de dónde viene.

- Para cruzar una puerta el jugador debe moverse hacia ella de forma horizontal o vertical.
- Si la puerta está cerrada se presiona la tecla **E** al intentar cruzarla. Se utiliza una sola llave del inventario y se desbloquea la conexión en ambos sentidos.
- Si se trata de un pasadizo secreto se utiliza la tecla **E** para descubrirlo. El descubrimiento se registra en el grafo, por lo que al regresar ya no se tiene que descubrir nuevamente.

Antes de cambiar la habitación y las coordenadas del jugador se revisa mediante `PuedePasar()` que el grafo permita el paso.

#### `Inventario`

Se modificó el inventario del jugador para manejar 10 espacios mediante un arreglo de punteros de tipo `Objetos*`. Se cuenta también con un espacio para el arma, otro para la armadura y otro para el escudo. Al recoger alguno de estos objetos se equipa directamente si su espacio está libre.

Se corrigieron los métodos `tieneObjeto()` y `buscarPilaDisponible()`. Ahora se revisa que el objeto no se encuentre ya en el inventario o equipado y se buscan pilas del mismo ID que todavía tengan espacio.

Se modificó el método `RecogerObjeto()` para permitir recoger una parte de los objetos de una misma pila. Por ejemplo, si tenemos 4 pociones, los demás espacios del inventario están ocupados y encontramos 3 pociones del mismo tipo, se recoge una y las otras 2 se quedan en la habitación.

Al consumir una poción con la tecla **Z** se resta una unidad. Cuando se termina la pila se libera el espacio y se reacomoda el inventario mediante `reubicarInventario()`. Lo mismo se hace con el espacio de la llave al utilizarla.

### *objetos.h*

Se agregó la clase `Llave` derivada de `Objetos` y el método virtual `EsLlave()`. Las llaves no son apilables y cualquiera de ellas sirve para abrir una puerta cerrada.

Se modificó el manejo de las cantidades mediante `setCantidadObjetos()`, `getCantidadObjetos()`, `EsApilable()` y `CantidadMaxima()`. Los objetos no apilables admiten una unidad y la clase `Posion` admite hasta 5 unidades por pila. La cantidad de pociones se maneja por separado de la cantidad de vida que recupera cada una.

### *administradorDeObjetos.h*

Se creó esta librería para llevar el registro de los objetos de las distintas habitaciones de la mansión. Para esto se utilizó una lista simplemente ligada cuyos nodos tienen la siguiente estructura.

```cpp
struct NodoObjeto{
    Objetos* objeto;
    short int habitacion;
    short int x;
    short int y;
    bool EnElEsenario;
    NodoObjeto* siguiente;
};
```

#### `Clase AdministradorDeObjetos`

Se cuenta con un puntero al inicio de la lista y un contador de los objetos registrados. Cada nodo guarda la dirección de un objeto, por lo que podemos utilizar la misma lista para las armas, armaduras, escudos, pociones, notas y llaves.

#### `METODOS`

- `registrarObjeto()` agrega un nodo al inicio de la lista y marca la casilla con el valor 5 en la matriz de colisiones. Se revisa que el puntero sea válido, que el objeto tenga unidades disponibles y que la posición permita colocar un objeto.
- `buscarNodo()` localiza el nodo mediante la dirección de memoria del objeto. De esta forma podemos distinguir dos objetos con el mismo ID.
- `objetoRegistrado()` y `posicionOcupada()` evitan registrar dos veces el mismo puntero o colocar dos objetos en la misma casilla de una habitación.
- `buscarObjetoEnMapa()` recibe el número de habitación y las coordenadas del objeto que se quiere buscar.
- `objetoEnEscenario()` permite consultar si el objeto sigue disponible para recoger.
- `getCantidadDeObjetos()` devuelve la cantidad de nodos registrados, mientras que `cantidadObjetosEnHabitacion()` cuenta únicamente los objetos que siguen en el escenario de esa habitación.
- `recogerObjetoDelMapa()` obtiene la habitación y las coordenadas del jugador y manda llamar a `RecogerObjeto()`. Si se recoge todo, se manda llamar a `retirarObjetoDelEscenario()` y la casilla vuelve a tener el valor 0. Si quedan unidades, la casilla conserva el valor 5.

#### `Manejo de memoria dinámica`

Al recoger un objeto se conserva su nodo en la lista, pues el inventario del jugador puede estar utilizando la misma dirección de memoria. Si elimináramos el objeto al recogerlo, el puntero del inventario quedaría apuntando a memoria liberada.

Por este motivo el administrador se encarga de liberar la memoria de cada objeto y de su respectivo nodo al ejecutar el destructor. También se restringió la copia del administrador para evitar que dos listas intenten liberar las mismas direcciones de memoria.
