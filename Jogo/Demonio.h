#pragma once
#include "Inimigo.h"

class Gerenciador_Colisoes;
class Jogador;

class Demonio : public Inimigo
{
private:
    Gerenciador_Colisoes* GC;
    float velocidadePerseguicao;
    float alcanceVisao;

public:
    Demonio(Gerenciador_Colisoes* pGC);
    ~Demonio();

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();

    float getVelocidadePerseguicao() const { return velocidadePerseguicao; }
    float getAlcanceVisao() const { return alcanceVisao; }

    void setEstadoPerseguicao(float velocidade, float alcance)
    {
        velocidadePerseguicao = velocidade;
        alcanceVisao = alcance;
    }

    void setPoint(float px, float py);
    void mover();
    void executar();
    void salvar();
    void salvarDataBuffer();

    int getPontos() const { return 100; }

    void danificar(Jogador* p);
};