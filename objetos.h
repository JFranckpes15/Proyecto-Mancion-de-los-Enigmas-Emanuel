#ifndef OBJETOS_H
#define OBJETOS_H

#include <string>

class Objetos
{
private:
    short int IdObjeto;
    std::string nombreObjeto;
    short int CantidadObjetos;

public:
    Objetos(short int IdObjeto, const std::string &nombreObjeto, short int CantidadObjetos) : IdObjeto(IdObjeto), nombreObjeto(nombreObjeto), CantidadObjetos(CantidadObjetos > 0 ? 1 : 0) {}

    inline void setIdObjetos(short int IdObjeto) { this->IdObjeto = IdObjeto; }
    inline short int getIdObjetos() const { return IdObjeto; }

    inline void setNombreObjeto(const std::string &nombreObjeto) { this->nombreObjeto = nombreObjeto; }
    inline const std::string &getNombreObjeto() const { return nombreObjeto; }

    inline void setCantidadObjetos(short int CantidadObjetos)
    {
        if (CantidadObjetos <= 0)
            this->CantidadObjetos = 0;
        else if (CantidadObjetos > CantidadMaxima())
            this->CantidadObjetos = CantidadMaxima();
        else
            this->CantidadObjetos = CantidadObjetos;
    }
    inline short int getCantidadObjetos() const { return CantidadObjetos; }

    /*METODOS VIRTUALES DE FUNCIONES DERIVADAS*/

    // ARMAS
    virtual inline void setDannoArma(short int) { return; }
    virtual inline short int getDannoArma() const { return 0; }
    virtual inline bool getEsEspada() const { return false; }

    // ARMADURAS
    virtual inline void setAbsorcionDeDanno(float) { return; }
    virtual inline float getAbsorcionDeDanno() const { return 0; }
    virtual inline bool getEsArmadura() const { return false; }
    virtual inline short int calcularAbsorcionDeDanno(short int) const { return 0; }

    // ESCUDO
    virtual inline void setDurabilidad(short int) { return; }
    virtual inline short int getDurabilidad() const { return 0; }
    virtual inline bool getEstaRoto() const { return false; }
    virtual inline void PerderDurabilidad(short int) { return; }
    virtual inline bool getEsEscudo() const { return false; }

    // POSION
    virtual inline bool EsPocion() const { return false; }
    virtual inline bool EsApilable() const { return false; }
    virtual inline short int CantidadMaxima() const { return 1; }
    virtual void setCantidadDeCuracion(short int) { return; }
    virtual short int getCantidadDeCuracion() const { return 0; }
    virtual bool esPocion() const { return false; }

    // NOTAS
    virtual const std::string &getTextoDeNota() const
    {
        static const std::string textoVacio;
        return textoVacio;
    }

    // LLAVES
    virtual bool EsLlave() const { return false; }

    // Destructor
    virtual ~Objetos() = default;
};

class armas : public Objetos
{
private:
    short int danno;

public:
    armas(short int IdObjeto, const std::string &nombreObjeto, short int CantidadObjetos, short int danno) : Objetos::Objetos(IdObjeto, nombreObjeto, CantidadObjetos), danno(danno > 0 ? danno : 0) {}

    inline void setDannoArma(short int danno) override { this->danno = (danno > 0 ? danno : 0); }
    inline short int getDannoArma() const override { return danno; }
    inline bool getEsEspada() const override { return true; }
};

class armadura : public Objetos
{
private:
    float AbsorcionDeDanno;

public:
    armadura(short int IdObjeto, const std::string &nombreObjeto, short int CantidadObjetos, float AbsorcionDeDanno) : Objetos::Objetos(IdObjeto, nombreObjeto, CantidadObjetos)
    {
        setAbsorcionDeDanno(AbsorcionDeDanno);
    }

    inline void setAbsorcionDeDanno(float AbsorcionDeDanno) override { this->AbsorcionDeDanno = (AbsorcionDeDanno >= 0.0 && AbsorcionDeDanno <= 1.0 ? AbsorcionDeDanno : 0.0); }
    inline float getAbsorcionDeDanno() const override { return AbsorcionDeDanno; }

    inline bool getEsArmadura() const override { return true; }

    inline short int calcularAbsorcionDeDanno(short int dannoRecibido) const override
    {
        if (dannoRecibido <= 0)
            return 0;
        return static_cast<short int>(AbsorcionDeDanno * dannoRecibido + 0.50f);
    }
};

class escudo : public armadura
{
private:
    short int durabilidad;
    bool EstaRoto;

public:
    escudo(short int IdObjeto, const std::string &nombreObjeto, short int CantidadObjetos, float AbsorcionDeDanno, short int durabilidad) : armadura::armadura(IdObjeto, nombreObjeto, CantidadObjetos, AbsorcionDeDanno)
    {
        setDurabilidad(durabilidad);
    }

    inline void setDurabilidad(short int durabilidad) override
    {
        this->durabilidad = (durabilidad > 0 ? durabilidad : 0);
        EstaRoto = (this->durabilidad == 0);
    }
    inline short int getDurabilidad() const override { return durabilidad; }

    inline bool getEstaRoto() const override { return EstaRoto; }

    inline bool getEsArmadura() const override { return false; }
    inline bool getEsEscudo() const override { return true; }

    inline short int calcularAbsorcionDeDanno(short int dannoRecibido) const override
    {
        if (getEstaRoto() || dannoRecibido <= 0)
            return 0;
        return armadura::calcularAbsorcionDeDanno(dannoRecibido);
    }

    inline void PerderDurabilidad(short int dannoRecibido) override
    {
        if (EstaRoto || dannoRecibido <= 0)
            return;
        setDurabilidad(durabilidad - dannoRecibido);
    }
};

class Posion : public Objetos
{
private:
    short int cantidadDeCuracion;

public:
    Posion(short int IdObjeto, const std::string &nombreObjeto, short int CantidadObjetos, short int CantidadDECuracion) : Objetos::Objetos(IdObjeto, nombreObjeto, CantidadObjetos), cantidadDeCuracion(CantidadDECuracion <= 0 ? 0 : CantidadDECuracion)
    {
        setCantidadObjetos(CantidadObjetos);
    }

    inline bool EsPocion() const override { return true; }
    inline bool EsApilable() const override { return true; }
    inline short int CantidadMaxima() const override { return 5; }

    void setCantidadDeCuracion(short int cantidadDeCuracion) override { this->cantidadDeCuracion = (cantidadDeCuracion <= 0 ? 0 : cantidadDeCuracion); }
    short int getCantidadDeCuracion() const override { return cantidadDeCuracion; }

    bool esPocion() const override { return true; }
};

class Nota : public Objetos
{
private:
    std::string texto;

public:
    Nota(short int IdObjeto, const std::string &nombreObjeto, short int CantidadObjetos, const std::string &texto) : Objetos::Objetos(IdObjeto, nombreObjeto, CantidadObjetos), texto(texto) {}

    const std::string &getTextoDeNota() const override { return texto; }
};

class Llave : public Objetos
{
public:
    Llave(short int Id, const std::string &Nombre) : Objetos::Objetos(Id, Nombre, 1) {}

    bool EsLlave() const override { return true; }
};

#endif