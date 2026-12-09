#ifndef OBJETOS_H
#define OBJETOS_H

#include <string>

class Objetos{
    private:
    short int IdObjeto;
    std :: string  nombreObjeto;
    short int CantidadObjetos;

    public:
    Objetos(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos): IdObjeto(IdObjeto), nombreObjeto(nombreObjeto), CantidadObjetos(CantidadObjetos){}

    inline void setIdObjetos(short int IdObjeto){this->IdObjeto = IdObjeto;}
    inline short int getIdObjetos() const {return IdObjeto;}

    inline void setNombreObjeto(const std::string& nombreObjeto){this->nombreObjeto = nombreObjeto;}
    inline const std :: string& getNombreObjeto() const {return nombreObjeto;}

    inline void setCantidadObjetos(short int CantidadObjetos){this->CantidadObjetos = CantidadObjetos;}
    inline short int getCantidadObjetos() const {return CantidadObjetos;}

    virtual ~Objetos() = default;

};

class armas : public Objetos{
    private:
    short int danno;

    public:
    armas(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, short int danno) : Objetos :: Objetos(IdObjeto, nombreObjeto, CantidadObjetos), danno(danno){}

    inline void setDannoArma(short int danno){this->danno = danno;}
    inline short int getDannoArma() const {return danno;}
};

class armadura : public Objetos{
    private:
    float AbsorcionDeDanno;

    public:
    armadura(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, float AbsorcionDeDanno) : Objetos :: Objetos(IdObjeto, nombreObjeto, CantidadObjetos), AbsorcionDeDanno(AbsorcionDeDanno){}

    inline void setAbsorcionDeDanno(float AbsorcionDeDanno){this->AbsorcionDeDanno = (AbsorcionDeDanno >= 0.0 && AbsorcionDeDanno <= 1.0 ? AbsorcionDeDanno : 0.0);}
    inline float getAbsorcionDeDanno() const {return AbsorcionDeDanno;}

    inline short int calcularAbsorcionDeDanno(short int dannoRecibido) const{return static_cast<short int>(AbsorcionDeDanno * dannoRecibido + 0.50);}

    virtual ~armadura() = default;
};

class escudo : public armadura{
    private:
    short int durabilidad;
    bool EstaRoto;

    public:
    escudo(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, float AbsorcionDeDanno, short int durabilidad, bool EstaRoto) : armadura :: armadura(IdObjeto, nombreObjeto, CantidadObjetos, AbsorcionDeDanno), durabilidad(durabilidad), EstaRoto(EstaRoto){}

    inline void setDurabilidad(short int durabilidad){this->durabilidad = durabilidad;}
    inline short int getDurabilidad() const {return durabilidad;}

    inline void setEstaRoto(bool EstaRoto){this->EstaRoto = EstaRoto;}
    inline bool getEstaRoto() const {return EstaRoto;}

    inline void PerderDurabilidad(short int dannoRecibido){
        if(EstaRoto)
            return;
        durabilidad -= calcularAbsorcionDeDanno(dannoRecibido);

        if(durabilidad <= 0)
            EstaRoto = true;
    }
};

class Posion : public Objetos{
    private:
    short int cantidadDeCuracion;

    public:
    Posion(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, short int CantidadDECuracion) : Objetos :: Objetos(IdObjeto, nombreObjeto, CantidadObjetos), cantidadDeCuracion(CantidadDECuracion){}

    void setCantidadDeCuracion(short int cantidadDeCuracion){this->cantidadDeCuracion = cantidadDeCuracion;}
    short int getCantidadDeCuracion() const {return cantidadDeCuracion;}
};

#endif