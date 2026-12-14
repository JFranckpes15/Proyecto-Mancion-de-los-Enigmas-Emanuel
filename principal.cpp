#include <iostream>
#include <cmath>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "mapa.h"
#include "grafos.h"
#include "personaje.h"
#include "administradorDeObjetos.h"
#include "enemigos.h"

// Busca una celda libre cercana a la posicion deseada.
bool buscarCelda(Mapa &mapa, int h, short int &x, short int &y)
{
    int mejor = 999999;
    short int px = x, py = y;
    for(int f=0; f<mapa.getAltoHabitacion(h)*SUBDIVISION; f++)
    {
        for(int c=0; c<mapa.getAnchoHabitacion(h)*SUBDIVISION; c++)
        {
            if(mapa.getCelda(h,c,f)==0)
            {
                int d=std :: abs(c-px)+std :: abs(f-py);
                if(d<mejor)
                {
                    mejor=d;
                    x=c;
                    y=f;
                }
            }
        }
    }
    return mejor!=999999;
}

struct ObjetoVisible
{
    Objetos *objeto;
    short int h,x,y;
    sf :: Color color;
};

void colocar(AdministradorDeObjetos &admin, Mapa &mapa,std :: vector<ObjetoVisible> &objetos, Objetos *obj,short int h, short int x, short int y, sf :: Color color)
{
    if(buscarCelda(mapa,h,x,y) && admin.registrarObjeto(obj,h,x,y,mapa))
        objetos.push_back({obj,h,x,y,color});
    else
    {
        std :: cerr << "No se pudo colocar objeto\n";
        delete obj;
    }
}

// Dibuja una textura centrada sin deformarla.
void dibujarSprite(sf :: RenderWindow &ventana, const sf :: Texture &textura,float x, float y, float ancho, float alto)
{
    if(textura.getSize().x==0 || textura.getSize().y==0) return;
    sf :: Sprite sprite(textura);
    float escala=std :: min(ancho/textura.getSize().x,alto/textura.getSize().y);
    sprite.setScale({escala,escala});
    sprite.setPosition({x-textura.getSize().x*escala/2,y-textura.getSize().y*escala/2});
    ventana.draw(sprite);
}

int tipoObjeto(const Objetos *o)
{
    if(!o) return -1;
    if(o->getEsEspada()) return 0;
    if(o->getEsEscudo()) return 1;
    if(o->getEsArmadura()) return 2;
    if(o->esPocion()) return 3;
    if(o->EsLlave()) return 4;
    return -1;
}

std :: string nombreLlave(int id)
{
    switch(id)
    {
        case 101: return "Llave de la salida";
        case 102: return "Llave del billar";
        case 103: return "Llave del sotano";
        case 104: return "Llave de la biblioteca";
    }
    return "Llave";
}

int llavePuerta(int h,int destino)
{
    int a=std :: min(h,destino), b=std :: max(h,destino);
    if(a==0 && b==1) return 101;
    if(a==1 && b==5) return 102;
    if(a==1 && b==8) return 103;
    if(a==13 && b==18) return 104;
    return -1;
}

bool partida()
{
    Mapa mapa;
    Grafo grafo;
    AdministradorDeObjetos admin;
    Jugador jugador("Jugador",100,{mapa.getPosicionInicialX(),mapa.getPosicionInicialY()});
    jugador.setHabitacionActual(mapa.getHabitacionInicial());
    std :: vector<ObjetoVisible> objetos;
    colocar(admin,mapa,objetos,new armas(1,"Espada",1,49),16,11,10,sf :: Color :: White);
    colocar(admin,mapa,objetos,new Posion(2,"Pocion",1,50),14,11,9,sf :: Color :: Green);
    colocar(admin,mapa,objetos,new Posion(2,"Pocion",1,50),2,18,8,sf :: Color :: Green);
    colocar(admin,mapa,objetos,new Posion(2,"Pocion",1,50),10,12,9,sf :: Color :: Green);
    colocar(admin,mapa,objetos,new escudo(3,"Escudo",1,0.8f,150),19,13,5,sf :: Color :: Cyan);
    colocar(admin,mapa,objetos,new armadura(4,"Armadura",1,0.5f),7,9,5,sf :: Color :: Blue);
    guardarDatosEnemigos();
    int habitaciones[7]={15,17,3,9,5,8,18};
    int llaves[7]={102,0,0,0,103,104,101};
    Enemigos *enemigos[7]={};
    for(int i=0;i<7;i++)
    {
        short int x=mapa.getAnchoHabitacion(habitaciones[i]), y=mapa.getAltoHabitacion(habitaciones[i]);
        if(!buscarCelda(mapa,habitaciones[i],x,y)) continue;
        int px=x*TAM_CELDA, py=y*TAM_CELDA;
        switch(i)
        {
            case 0: case 2: enemigos[i]=new Sombra(px,py);
            break;
            case 1: enemigos[i]=new Espectro(px,py);
            break;
            case 3: case 4: enemigos[i]=new Acechador(px,py);
            break;
            case 5: enemigos[i]=new EnteOscuro(px,py);
            break;
            case 6: enemigos[i]=new SombraSuprema(px,py);
            break;
        }
    }
    sf :: RenderWindow ventana(sf :: VideoMode({1100,900}),"Mansion de los Enigmas");
    ventana.setFramerateLimit(60);
    // Pantalla de inicio: se muestra antes de ejecutar la partida.
    sf :: Texture texturaInicio;
    if(!texturaInicio.loadFromFile("accesorios/Fondos/inicio.png"))
    {
        std :: cerr << "No se pudo cargar inicio.png\n";
        for(int i=0;i<7;i++) delete enemigos[i];
        return false;
    }
    sf :: Sprite imagenInicio(texturaInicio);
    imagenInicio.setScale({1100.f/texturaInicio.getSize().x,900.f/texturaInicio.getSize().y});
    sf :: Texture sprites[6];
    const char *rutas[6]={"accesorios/Objetos/espada.png","accesorios/Objetos/escudo.png","accesorios/Objetos/armadura.png","accesorios/Objetos/pocion.png","accesorios/Objetos/llave.png","accesorios/Personajes/Protagonista/jugador.png"};
    for(int i=0;i<6;i++) if(!sprites[i].loadFromFile(rutas[i])) std :: cerr << "Falta: " << rutas[i] << '\n';
    sf :: Font fuente;
    bool hayFuente=fuente.openFromFile("C:/Windows/Fonts/arial.ttf");
    bool reiniciar=false;
    bool iniciado=false;
    ventana.setKeyRepeatEnabled(false);
    sf :: Texture fondo;
    sf :: Sprite imagen(fondo);
    sf :: Texture inventario;
    bool hayInventario=inventario.loadFromFile("accesorios/Fondos/UI Inventario.png");
    sf :: Clock relojEnemigo, relojGolpe;
    int anterior=-1;
    bool zAnterior=false, eAnterior=false;
    std :: string aviso;
    sf :: Clock relojAviso;
    while(ventana.isOpen())
    {
        while(const auto evento=ventana.pollEvent())
        {
            if(evento->is<sf :: Event :: Closed>()) ventana.close();
            if(const auto *tecla=evento->getIf<sf :: Event :: KeyPressed>())
            {
                if(tecla->code==sf :: Keyboard :: Key :: Escape) ventana.close();
                if(tecla->code==sf :: Keyboard :: Key :: R && iniciado)
                {
                    reiniciar=true;
                    ventana.close();
                }
                if(tecla->code==sf :: Keyboard :: Key :: I)
                {
                    if(!iniciado) iniciado=true;
                    else jugador.abrirElInventario();
                }
            }
        }
        if(!ventana.isOpen()) break;
        if(!iniciado)
        {
            ventana.setView(ventana.getDefaultView());
            ventana.clear();
            ventana.draw(imagenInicio);
            ventana.display();
            continue;
        }
        bool e=sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: E);
        bool z=sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: Z);
        bool puedeActuar=jugador.JugadorEstaVivo() && !jugador.getVictoria() && !jugador.estaAbiertoElInventario();
        bool cruzo=false;
        if(puedeActuar && e && !eAnterior)
        {
            auto posicion=jugador.getCoordenadas();
            int actual=jugador.getHabitacionActual();
            int dx[4]={0,0,-1,1},dy[4]={-1,1,0,0};
            for(int i=0;i<4;i++)
            {
                short int x=posicion.first+dx[i],y=posicion.second+dy[i];
                int destino=mapa.getDestinoPuerta(actual,x,y);
                if(destino<0) continue;
                if(!grafo.EstaBloqueada(actual,destino) && !(grafo.EsSecreta(actual,destino) && !grafo.EstaDescubierta(actual,destino))) continue;
                bool secreta=grafo.EsSecreta(actual,destino) && !grafo.EstaDescubierta(actual,destino);
                if(secreta) grafo.DescubrirConexion(actual,destino);
                cruzo=jugador.cambiarHabitacion(mapa,grafo,x,y);
                if(cruzo) aviso=secreta?"Pasadizo secreto descubierto":"Puerta abierta";
                else if(grafo.EstaBloqueada(actual,destino)) aviso="Puerta cerrada: necesitas "+nombreLlave(llavePuerta(actual,destino));
                else aviso="No se pudo cruzar la puerta";
                relojAviso.restart();
                break;
            }
        }
        eAnterior=e;
        if(puedeActuar && !cruzo) jugador.cambiarPosicion(mapa,grafo);
        int h=jugador.getHabitacionActual();
        auto pos=jugador.getCoordenadas();
        if(h!=anterior)
        {
            if(!fondo.loadFromFile(mapa.getRutaImagenHabitacion(h))) break;
            imagen.setTexture(fondo,true);
            imagen.setScale({float(mapa.getAnchoHabitacion(h)*TAM_UNIDAD)/fondo.getSize().x,float(mapa.getAltoHabitacion(h)*TAM_UNIDAD)/fondo.getSize().y});
            anterior=h;
            relojGolpe.restart();
        }
        bool activo=jugador.JugadorEstaVivo() && !jugador.getVictoria() && !jugador.estaAbiertoElInventario();
        if(activo)
        {
            Objetos *recogido=admin.buscarObjetoEnMapa(h,pos.first,pos.second);
            if(recogido && admin.recogerObjetoDelMapa(jugador,mapa))
            {
                aviso=recogido->getNombreObjeto()+" obtenido";
                relojAviso.restart();
            }
            if(z && !zAnterior)
            {
                int vida=jugador.getVida();
                if(vida>=100) aviso="Ya tienes la vida completa";
                else if(jugador.consumirPosion()) aviso="Pocion utilizada: +"+std :: to_string(jugador.getVida()-vida)+" de vida";
                else aviso="No tienes pociones";
                relojAviso.restart();
            }
            int golpe=jugador.atacar();
            for(int i=0;i<7;i++)
            {
                Enemigos *e=enemigos[i];
                if(!e||!e->estaVivo()||habitaciones[i]!=h) continue;
                int ex=e->getPosicionX()/TAM_CELDA, ey=e->getPosicionY()/TAM_CELDA;
                int distancia=std :: abs(ex-pos.first)+std :: abs(ey-pos.second);
                if(distancia<=3 && golpe>0)
                {
                    e->recibirDanio(golpe);
                    if(!e->estaVivo() && llaves[i]) colocar(admin,mapa,objetos,new Llave(llaves[i],nombreLlave(llaves[i])),h,ex,ey,sf :: Color :: Yellow);
                }
                if(e->estaVivo() && distancia<=1 && relojGolpe.getElapsedTime().asSeconds()>=1.5f)
                {
                    e->atacarE(jugador);
                    relojGolpe.restart();
                }
                if(e->estaVivo() && distancia>1 && relojEnemigo.getElapsedTime().asSeconds()>=0.35f)
                {
                    int dx=(pos.first>ex)-(pos.first<ex), dy=(pos.second>ey)-(pos.second<ey);
                    if(dx && mapa.getCelda(h,ex+dx,ey)==0) e->mover(dx*TAM_CELDA,0);
                    else if(dy && mapa.getCelda(h,ex,ey+dy)==0) e->mover(0,dy*TAM_CELDA);
                }
            }
            if(relojEnemigo.getElapsedTime().asSeconds()>=0.35f) relojEnemigo.restart();
        }
        zAnterior=z;
        float ancho=mapa.getAnchoHabitacion(h)*TAM_UNIDAD, alto=mapa.getAltoHabitacion(h)*TAM_UNIDAD;
        sf :: View vista(sf :: FloatRect({0.f,0.f},{ancho,alto}));
        float relacion=float(ventana.getSize().x)/ventana.getSize().y, cuarto=ancho/alto;
        if(cuarto>relacion)
        {
            float v=relacion/cuarto;
            vista.setViewport(sf :: FloatRect({0.f,(1-v)/2},{1.f,v}));
        }
        else
        {
            float v=cuarto/relacion;
            vista.setViewport(sf :: FloatRect({(1-v)/2,0.f},{v,1.f}));
        }
        ventana.clear();
        ventana.setView(vista);
        ventana.draw(imagen);
        for(auto &o:objetos) if(o.h==h && admin.objetoEnEscenario(o.objeto))
        {
            int tipo=tipoObjeto(o.objeto);
            if(tipo>=0) dibujarSprite(ventana,sprites[tipo],o.x*32.f+16,o.y*32.f+16,32,32);
        }
        for(int i=0;i<7;i++) if(enemigos[i]&&enemigos[i]->estaVivo()&&habitaciones[i]==h) enemigos[i]->dibujar(ventana);
        float escalaVista=std :: min(ventana.getSize().x/ancho,ventana.getSize().y/alto);
        float altoJugador=std :: max(64.f,40.f/escalaVista);
        dibujarSprite(ventana,sprites[5],pos.first*32.f+16,pos.second*32.f+32-altoJugador/2,altoJugador*.75f,altoJugador);
        ventana.setView(ventana.getDefaultView());
        sf :: RectangleShape base({200.f,18.f});
        base.setPosition({20.f,20.f});
        base.setFillColor(sf :: Color :: Red);
        ventana.draw(base);
        base.setSize({2.f*jugador.getVida(),18.f});
        base.setFillColor(sf :: Color :: Green);
        ventana.draw(base);
        if(hayFuente && !aviso.empty() && relojAviso.getElapsedTime().asSeconds()<3.f)
        {
            sf :: Text texto(fuente,aviso,24);
            texto.setPosition({20.f,50.f});
            sf :: RectangleShape fondoAviso({texto.getLocalBounds().size.x+20.f,38.f});
            fondoAviso.setPosition({10.f,47.f});
            fondoAviso.setFillColor(sf :: Color(0,0,0,210));
            ventana.draw(fondoAviso);
            ventana.draw(texto);
        }
        if(jugador.estaAbiertoElInventario())
        {
            sf :: RectangleShape sombra({1100.f,900.f});
            sombra.setFillColor(sf :: Color(0,0,0,210));
            ventana.draw(sombra);
            // Coordenadas relativas al panel observado en la prueba anterior.
            float x=175,y=150,w=750,altoPanel=575;
            if(hayInventario)
            {
                sf :: Sprite panel(inventario);
                panel.setScale({w/inventario.getSize().x,altoPanel/inventario.getSize().y});
                panel.setPosition({x,y});
                ventana.draw(panel);
            }
            dibujarSprite(ventana,sprites[5],x+w*.49f,y+altoPanel*.25f,150,200);
            const Objetos *equipo[3]={jugador.getArmaEquipada(),jugador.getEscudoEquipado(),jugador.getArmaduraEquipada()};
            float cx[3]={.12f,.12f,.87f},cy[3]={.14f,.37f,.26f};
            for(int i=0;i<3;i++)
            {
                int tipo=tipoObjeto(equipo[i]);
                if(tipo>=0) dibujarSprite(ventana,sprites[tipo],x+w*cx[i],y+altoPanel*cy[i],85,75);
            }
            for(int i=0;i<TamannoDelInventario;i++)
            {
                const Objetos *o=jugador.getObjetoDelInventario(i);
                int tipo=tipoObjeto(o);
                float px=x+w*(.16f+(i%5)*.17f),py=y+altoPanel*(.65f+(i/5)*.16f);
                if(tipo>=0)
                {
                    dibujarSprite(ventana,sprites[tipo],px,py,80,65);
                    if(hayFuente && o->EsLlave())
                    {
                        sf :: Text nombre(fuente,nombreLlave(o->getIdObjetos()),12);
                        nombre.setPosition({px-nombre.getLocalBounds().size.x/2,py+30});
                        ventana.draw(nombre);
                    }
                    if(hayFuente && o->getCantidadObjetos()>1)
                    {
                        sf :: Text cantidad(fuente,std :: to_string(o->getCantidadObjetos()),18);
                        cantidad.setPosition({px+20,py+15});
                        ventana.draw(cantidad);
                    }
                }
            }
        }
        if(jugador.getVictoria() || !jugador.JugadorEstaVivo())
        {
            ventana.setTitle(jugador.getVictoria()?"Victoria - R para reiniciar":"Derrota - R para reiniciar");
            sf :: RectangleShape sombra({1100.f,900.f});
            sombra.setFillColor(sf :: Color(0,0,0,190));
            ventana.draw(sombra);
            if(hayFuente)
            {
                sf :: Text mensaje(fuente,jugador.getVictoria()?"VICTORIA":"DERROTA",64);
                mensaje.setPosition({550.f-mensaje.getLocalBounds().size.x/2,340.f});
                ventana.draw(mensaje);
                sf :: Text ayuda(fuente,"R para reiniciar | ESC para salir",28);
                ayuda.setPosition({550.f-ayuda.getLocalBounds().size.x/2,450.f});
                ventana.draw(ayuda);
            }
        }
        ventana.display();
    }
    for(int i=0;i<7;i++) delete enemigos[i];
    return reiniciar;
}

int main()
{
    while(partida())
    {
    }
    return 0;
}