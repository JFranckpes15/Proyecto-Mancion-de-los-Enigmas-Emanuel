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

    /*METODOS VIRTUALES DE FUNCIONES DERIVADAS*/

    //ARMAS
    virtual inline void setDannoArma(short int danno){return;}
    virtual inline short int getDannoArma() const {return 0;}
    virtual inline bool getEsEspada() const{return false;}

    //ARMADURAS
    virtual inline void setAbsorcionDeDanno(float AbsorcionDeDanno){return;}
    virtual inline float getAbsorcionDeDanno() const {return 0;}
    virtual inline bool getEsArmadura() const {return false;}
    virtual inline short int calcularAbsorcionDeDanno(short int dannoRecibido) const{return 0;}

    //ESCUDO
    virtual inline void setDurabilidad(short int durabilidad){return;}
    virtual inline short int getDurabilidad() const {return 0;}
    virtual inline void setEstaRoto(bool EstaRoto){return;}
    virtual inline bool getEstaRoto() const {return false;}
    virtual inline void PerderDurabilidad(short int dannoRecibido){return;}
    virtual inline bool getEsEscudo() const {return false;}

    //POSION
    virtual void setCantidadDeCuracion(short int cantidadDeCuracion){return;}
    virtual short int getCantidadDeCuracion() const {return 0;}

    //NOTAS
    virtual const std::string& getTextoDeNota() const {
    static const std::string textoVacio;
    return textoVacio;
}

    //Destructor
    virtual ~Objetos() = default;

};

class armas : public Objetos{
    private:
    short int danno;
    bool EsEspada;

    public:
    armas(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, short int danno) : Objetos :: Objetos(IdObjeto, nombreObjeto, CantidadObjetos), danno(danno), EsEspada(true){}

    inline void setDannoArma(short int danno) override {this->danno = danno;}
    inline short int getDannoArma() const override {return danno;}
    inline bool getEsEspada() const override {return true;}
};

class armadura : public Objetos{
    private:
    float AbsorcionDeDanno;
    bool EsArmadura;

    public:
    armadura(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, float AbsorcionDeDanno) : Objetos :: Objetos(IdObjeto, nombreObjeto, CantidadObjetos), AbsorcionDeDanno(AbsorcionDeDanno), EsArmadura(true){}

    inline void setAbsorcionDeDanno(float AbsorcionDeDanno) override {this->AbsorcionDeDanno = (AbsorcionDeDanno >= 0.0 && AbsorcionDeDanno <= 1.0 ? AbsorcionDeDanno : 0.0);}
    inline float getAbsorcionDeDanno() const override {return AbsorcionDeDanno;}

    inline bool getEsArmadura() const override {return true;}

    inline short int calcularAbsorcionDeDanno(short int dannoRecibido) const override {return static_cast<short int>(AbsorcionDeDanno * dannoRecibido + 0.50);}
};

class escudo : public armadura{
    private:
    short int durabilidad;
    bool EstaRoto;
    bool EsEscudo;

    public:
    escudo(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, float AbsorcionDeDanno, short int durabilidad, bool EstaRoto) : armadura :: armadura(IdObjeto, nombreObjeto, CantidadObjetos, AbsorcionDeDanno), durabilidad(durabilidad), EstaRoto(EstaRoto){}

    inline void setDurabilidad(short int durabilidad) override {this->durabilidad = durabilidad;}
    inline short int getDurabilidad() const override {return durabilidad;}

    inline void setEstaRoto(bool EstaRoto) override {this->EstaRoto = EstaRoto;}
    inline bool getEstaRoto() const override {return EstaRoto;}

    inline bool getEsEscudo() const override {return true;}

    inline void PerderDurabilidad(short int dannoRecibido) override {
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

    void setCantidadDeCuracion(short int cantidadDeCuracion) override {this->cantidadDeCuracion = cantidadDeCuracion;}
    short int getCantidadDeCuracion() const override {return cantidadDeCuracion;}
};

class Nota : public Objetos{
    private:
    std :: string texto;

    public:
    Nota(short int IdObjeto, const std::string& nombreObjeto, short int CantidadObjetos, const std::string& texto) : Objetos::Objetos(IdObjeto, nombreObjeto, CantidadObjetos), texto(texto){}

    const std::string& getTextoDeNota() const override {return texto;}
};

#endif