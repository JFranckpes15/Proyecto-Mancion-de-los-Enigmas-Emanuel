# PROYECTO MANSION DE LOS MISTERIOS

## **Integrantes**
    -José Francisco Pérez Solórzano ID-572693
    -Ulises Emanuel Medina Flores ID-
    -Emanuel Pérez Flores ID- 569043
    -Diego Anuar Barzalobre Palomino ID-574351

## **Descripcion General**
El proyecto consta de un videojuego programado en c++, la libreria grafica empleada para esto es SMFL ademas de algunas librerias de autoria prpia del equipo, las cuales seran listadas con una descripcion del funcionamiento más adelante

### *Reseña del juego*

### *Jugabilidad*

## **Librerias**
### *Principal.cpp*

### *enemigos.h*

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

### *mapa.h*

### *personaje.h*