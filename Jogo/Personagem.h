#pragma once
#include "Entidade.h"
#include <string>

class Personagem :
    public Entidade
{
protected:
    int num_vidas;
    int max_vidas;
    std::string nome;

    float velocidadeY;
    float gravidade;
    bool noChao;

public:
    Personagem(int vidas = 1, const std::string& nomePers = "Personagem");
    virtual ~Personagem();

    int getNumVidas() const;
    int getMaxVidas() const;
    void setNumVidas(int v);
    const std::string& getNome() const;
    void setNome(const std::string& n);
    virtual void tomarDano(int dano);
    virtual void salvarDataBuffer();
    bool estaVivo() const;
    virtual bool estaAtivo() const { return estaVivo(); }

    void aplicarGravidade();
    void aterrissar(float y);
    void empurrar(float dx, float dy);

    float getVelocidadeY() const { return velocidadeY; }
    void setVelocidadeY(float v) { velocidadeY = v; }
    bool getNoChao() const { return noChao; }
    void setNoChao(bool estado) { noChao = estado; }

    virtual void mover() = 0;
};
