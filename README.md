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

### *grafos.h*

### *mapa.h*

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