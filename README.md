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