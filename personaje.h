#ifndef PERSONAJE_H
#define PERSONAJE_H
#define TamannoDelInventario 10
#define VidaMaximaDeJugador 100

#include <string>
#include <utility>           //en esta nos permite trabajar con pares ordenados
#include <SFML/Graphics.hpp> // libreria grafica
#include <algorithm>         //nomspoermite usar min
#include <process.h>
#include <cstdlib>
#include <cstdio>
#include "objetos.h" //permite trabajar la clase objetos
#include "mapa.h"    // permite trabajar con las estructuras de mapas implementadas
#include "grafos.h"

class Personaje
{
private:
    std::string nombre;
    short int vida;

protected:
    std::pair<short int, short int> coordenadas;
    short int habitacionActual;

public:
    Personaje(const std::string &nombre, short int vida, const std::pair<short int, short int> &coordenadas) : nombre(nombre), vida(vida <= 0 ? 0 : vida), coordenadas(coordenadas), habitacionActual(-1) {}

    inline void setNombre(const std::string &nombre) { this->nombre = nombre; }
    inline const std::string &getNombre() const { return nombre; }

    inline void setVida(short int vida) { this->vida = (vida <= 0 ? 0 : vida); }
    inline short int getVida() const { return vida; }
    inline void PerderVidaPersonaje(short int danno)
    {
        if (danno <= 0)
            return;
        vida = (vida >= danno ? vida - danno : 0);
    }
    inline void SumarVidaPersonaje(short int curacion)
    {
        if (curacion <= 0)
            return;
        if (vida + curacion <= VidaMaximaDeJugador)
            vida += curacion;
        else
            vida = VidaMaximaDeJugador;
    }

    inline void setCoordenadas(const std::pair<short int, short int> &coordenadas) { this->coordenadas = coordenadas; }
    inline const std::pair<short int, short int> getCoordenadas() const { return coordenadas; }

    inline void setHabitacionActual(short int habitacionActual) { this->habitacionActual = habitacionActual; }
    inline short int getHabitacionActual() const { return habitacionActual; }

    virtual void cambiarPosicion(Mapa &, Grafo &) = 0;

    virtual short int atacar() = 0;

    virtual ~Personaje() = default;
};

class Jugador : public Personaje
{
private:
    /*INVENTARIO*/
    Objetos *inventario[TamannoDelInventario];
    Objetos *espacioDeArmadura;
    Objetos *espacioDeArma;
    Objetos *espacioDeEscudo;
    /*ARMAS*/
    bool inventarioAbierto;
    short int objetoSeleccionado;
    /*NOTAS*/
    std::string mensajeInventario;
    /*ATAQUE*/
    sf::Clock relojDeAtaque;
    const float tiempoEntreAtaques = 0.5f;
    /*MOVIMIENTO*/
    sf::Clock relojDeMovimiento;
    float tiempoEntreMovimientos = 0.15f;
    float tiempoacumulado;
    /*CONDICION DE VICTORIA*/
    bool victoria;
    /*REINICIAR*/
    sf::Clock relojDeReinico;
    bool presionandoR;
    bool reinicioHabilitado;
    const float tiempoDeReinicio = 3.0f;

    // METODOS PRIVADOS
    /*INVENTARIO*/
    bool tieneObjeto(const Objetos &objeto) const
    {
        if (espacioDeArma == &objeto ||
            espacioDeArmadura == &objeto ||
            espacioDeEscudo == &objeto)
            return true;

        for (short int i = 0; i < TamannoDelInventario; i++)
        {
            if (inventario[i] == &objeto)
                return true;
        }

        return false;
    }

    short int buscarPilaDisponible(const Objetos &objeto) const
    {
        if (!objeto.EsApilable())
            return -1;

        for (int i = 0; i < TamannoDelInventario; i++)
        {
            if (inventario[i] != nullptr && inventario[i]->EsApilable() && inventario[i]->getIdObjetos() == objeto.getIdObjetos() && inventario[i]->getCantidadObjetos() < inventario[i]->CantidadMaxima())
                return i;
        }
        return -1;
    }

    /*MOVIMIENTO*/
    bool casillaEsTransitable(short int casilla)
    {
        switch (casilla)
        {
        case 0:
        case 2:
        case 5:
            return true;

        case 4:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E);

        case 1:
        case 3:
            return false;
        }

        return false;
    }

    bool puedeDesplazarseEnElMapa(Mapa &mapa, short int dx, short int dy)
    {

        if (!casillaEsTransitable(mapa.getCelda(habitacionActual, coordenadas.first + dx, coordenadas.second + dy)))
            return false;

        if (dx != 0 && dy != 0)
        {

            if (!casillaEsTransitable(mapa.getCelda(habitacionActual, coordenadas.first + dx, coordenadas.second)))
                return false;

            if (!casillaEsTransitable(mapa.getCelda(habitacionActual, coordenadas.first, coordenadas.second + dy)))
                return false;
        }

        return true;
    }

    void reiniciarPartida()
    {

        if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
        {
            presionandoR = false;
            reinicioHabilitado = true;
            return;
        }

        if (!reinicioHabilitado)
            return;

        if (!presionandoR)
        {
            relojDeReinico.restart();
            presionandoR = true;
            return;
        }

        if (relojDeReinico.getElapsedTime().asSeconds() >= tiempoDeReinicio)
        {

            reinicioHabilitado = false;

            wchar_t *ruta = nullptr;

            if (_get_wpgmptr(&ruta) != 0 || ruta == nullptr)
                return;

            _wexecl(ruta, L"juego.exe", static_cast<const wchar_t *>(nullptr));

            std::perror("Error al reiniciar la partida");
        }
    }

public:
    Jugador(const std::string &nombre, short int vida, const std::pair<short int, short int> &coordenadas) : Personaje::Personaje(nombre, vida, coordenadas), espacioDeArmadura(nullptr), espacioDeArma(nullptr), espacioDeEscudo(nullptr), inventarioAbierto(false), objetoSeleccionado(0), tiempoacumulado(0.0f), presionandoR(false), reinicioHabilitado(false)
    {
        for (short int i = 0; i < TamannoDelInventario; i++)
        {
            inventario[i] = nullptr;
        }
        victoria = false;
    }

    inline const Objetos *getArmaEquipada() const { return espacioDeArma; }
    inline const Objetos *getArmaduraEquipada() const { return espacioDeArmadura; }
    inline const Objetos *getEscudoEquipado() const { return espacioDeEscudo; }

    inline bool getVictoria() const { return victoria; }

    inline bool JugadorEstaVivo() { return getVida() > 0; }

    void cambiarPosicion(Mapa &mapa, Grafo &grafo) override
    {

        reiniciarPartida();

        if (victoria || !JugadorEstaVivo())
            return;

        if (victoria || !JugadorEstaVivo())
            return;

        tiempoacumulado += relojDeMovimiento.restart().asSeconds();

        if (inventarioAbierto)
        {
            tiempoacumulado = 0.0f;
            return;
        }

        if (tiempoacumulado < tiempoEntreMovimientos)
            return;

        tiempoacumulado -= tiempoEntreMovimientos;

        short int dx = 0, dy = 0;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            dy--;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            dx--;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            dy++;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            dx++;

        if (dx == 0 && dy == 0)
            return;

        short int nuevaDX = coordenadas.first + dx;
        short int nuevaDY = coordenadas.second + dy;

        if (mapa.getDestinoPuerta(habitacionActual, nuevaDX, nuevaDY) != -1)
        {
            if (dx != 0 && dy != 0)
                return;

            cambiarHabitacion(mapa, grafo, nuevaDX, nuevaDY);
            return;
        }

        if (puedeDesplazarseEnElMapa(mapa, dx, dy))
        {
            coordenadas.first = nuevaDX;
            coordenadas.second = nuevaDY;
        }
    }

    short int atacar() override
    {
        if (inventarioAbierto)
            return 0;

        if ((sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) ||
             sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X)) &&
            !(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C) ||
              sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)))
        {
            if (relojDeAtaque.getElapsedTime().asSeconds() < tiempoEntreAtaques)
                return 0;

            relojDeAtaque.restart();

            if (espacioDeArma == nullptr)
            {
                return 1;
            }
            return 1 + espacioDeArma->getDannoArma();
        }
        return 0;
    }

    void recibirDanno(short int dannoRecibido)
    {
        if (!inventarioAbierto && espacioDeEscudo != nullptr && (!espacioDeEscudo->getEstaRoto()) && (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C) || sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) && !(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X)))
        {
            short int absorcion = espacioDeEscudo->calcularAbsorcionDeDanno(dannoRecibido);
            espacioDeEscudo->PerderDurabilidad(dannoRecibido);
            dannoRecibido -= absorcion;
        }

        if (espacioDeArmadura != nullptr)
        {
            dannoRecibido -= espacioDeArmadura->calcularAbsorcionDeDanno(dannoRecibido);
        }

        PerderVidaPersonaje(dannoRecibido);
    }

    bool interactuarConPuertasSecretas(short int casilla)
    {
        if (inventarioAbierto)
        {
            return false;
        }
        if (casilla == 4 && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
            return true;
        return false;
    }

    bool interactuarConPuertasCerradas(Grafo& grafo, short int destino){

    if(inventarioAbierto || !JugadorEstaVivo() || !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
        return false;

    if(!grafo.EstaBloqueada(habitacionActual, destino))
        return false;

    short int menor = std::min(habitacionActual, destino);
    short int mayor = std::max(habitacionActual, destino);
    short int idLlave;

    if(menor == 0 && mayor == 1)
        idLlave = 101; // Salida principal

    else if(menor == 1 && mayor == 5)
        idLlave = 102; // Billar

    else if(menor == 1 && mayor == 8)
        idLlave = 103; // Sotano

    else if(menor == 13 && mayor == 18)
        idLlave = 104; // Biblioteca

    else
        return false;

    for(short int i = 0; i < TamannoDelInventario; i++){

        Objetos* llave = inventario[i];

        if(llave == nullptr || !llave->EsLlave() || llave->getCantidadObjetos() <= 0)
            continue;

        if(llave->getIdObjetos() != idLlave)
            continue;

        grafo.DesbloquearConexion(habitacionActual, destino);

        if(grafo.EstaBloqueada(habitacionActual, destino))
            return false;

        llave->setCantidadObjetos(0);
        inventario[i] = nullptr;
        reubicarInventario(i);

        return true;
    }

    return false;
}

    void abrirElInventario()
    {
        inventarioAbierto = !inventarioAbierto;
    }

    bool estaAbiertoElInventario() const
    {
        return inventarioAbierto;
    }

    const Objetos *getObjetoDelInventario(int indice) const
    {
        if (indice < 0 || indice >= TamannoDelInventario)
        {
            return nullptr;
        }

        return inventario[indice];
    }

    bool RecogerObjeto(Objetos &ObjetoARecoger)
    {
        if (inventarioAbierto || ObjetoARecoger.getCantidadObjetos() == 0)
            return false;

        if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E) || tieneObjeto(ObjetoARecoger))
        {
            return false;
        }

        if (ObjetoARecoger.getEsEspada() && espacioDeArma == nullptr)
        {
            espacioDeArma = &ObjetoARecoger;
            return true;
        }

        if (ObjetoARecoger.getEsArmadura() && espacioDeArmadura == nullptr)
        {
            espacioDeArmadura = &ObjetoARecoger;
            return true;
        }

        if (ObjetoARecoger.getEsEscudo() && espacioDeEscudo == nullptr)
        {
            espacioDeEscudo = &ObjetoARecoger;
            return true;
        }

        if (ObjetoARecoger.EsApilable())
        {
            short int indice = buscarPilaDisponible(ObjetoARecoger);
            while (indice != -1)
            {
                short int espacioDisponible = inventario[indice]->CantidadMaxima() - inventario[indice]->getCantidadObjetos();
                short int cantidadRecogida = std::min(espacioDisponible, ObjetoARecoger.getCantidadObjetos());

                inventario[indice]->setCantidadObjetos(inventario[indice]->getCantidadObjetos() + cantidadRecogida);

                ObjetoARecoger.setCantidadObjetos(ObjetoARecoger.getCantidadObjetos() - cantidadRecogida);

                if (ObjetoARecoger.getCantidadObjetos() == 0)
                    return true;

                indice = buscarPilaDisponible(ObjetoARecoger);
            }
        }

        short int i;
        for (i = 0; i < TamannoDelInventario; ++i)
        {
            if (inventario[i] == nullptr)
            {
                inventario[i] = &ObjetoARecoger;
                return true;
            }
        }
        return false;
    }

    void cambiarPosicionDelInventario(short int A, short int B)
    {
        if ((A >= TamannoDelInventario || A < 0) || (B >= TamannoDelInventario || B < 0))
            return;
        Objetos *auxiliar = nullptr;
        auxiliar = inventario[A];
        inventario[A] = inventario[B];
        inventario[B] = auxiliar;
    }

    void reubicarInventario(short int indice)
    {
        if (indice >= TamannoDelInventario - 1 || indice < 0)
            return;
        for (short int i = indice; i < TamannoDelInventario - 1; i++)
            cambiarPosicionDelInventario(i, i + 1);
    }

    bool consumirPosion()
    {
        if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
            return false;

        short int i = 0;
        while (i < TamannoDelInventario)
        {
            if (inventario[i] != nullptr && inventario[i]->esPocion() && inventario[i]->getCantidadObjetos() > 0)
            {
                SumarVidaPersonaje(inventario[i]->getCantidadDeCuracion());
                inventario[i]->setCantidadObjetos(
                    inventario[i]->getCantidadObjetos() - 1);

                if (inventario[i]->getCantidadObjetos() == 0)
                {
                    inventario[i] = nullptr;
                    reubicarInventario(i);
                }

                return true;
            }
            i++;
        }
        return false;
    }

    /*GRAFOS*/
    bool cambiarHabitacion(Mapa &mapa, Grafo &grafo, short int x, short int y)
    {
        short int destino = mapa.getDestinoPuerta(habitacionActual, x, y);

        if (destino == -1)
            return false;

        if (grafo.EsSecreta(habitacionActual, destino) && !grafo.EstaDescubierta(habitacionActual, destino))
        {
            if (!interactuarConPuertasSecretas(mapa.getCelda(habitacionActual, x, y)))
                return false;

            grafo.DescubrirConexion(habitacionActual, destino);
        }

        if (destino == 0)
        {

            if (victoria || !JugadorEstaVivo() || inventarioAbierto)
                return false;

            if (grafo.EstaBloqueada(habitacionActual, destino))
                interactuarConPuertasCerradas(grafo, destino);

            victoria = grafo.PuedePasar(habitacionActual, destino);

            return victoria;
        }

        short int NuevaX, NuevaY;

        if (!mapa.getPosicionLlegada(destino, habitacionActual, NuevaX, NuevaY))
            return false;

        if (grafo.EstaBloqueada(habitacionActual, destino))
            interactuarConPuertasCerradas(grafo, destino);

        if (!grafo.PuedePasar(habitacionActual, destino))
            return false;

        habitacionActual = destino;
        setCoordenadas({NuevaX, NuevaY});

        return true;
    }
};

#endif