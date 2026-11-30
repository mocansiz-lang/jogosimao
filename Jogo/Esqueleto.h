#pragma once
#include "Inimigo.h"

class Jogador;

class Esqueleto : public Inimigo
{
private:
    float velocidadeMovimento;
    int direcao;

public:
    Esqueleto();
    ~Esqueleto();

    float getVelocidadeMovimento() const
    {
        return velocidadeMovimento;
    }

    int getDirecao() const
    {
        return direcao;
    }

    void setEstadoMovimento(float velocidade, int dir)
    {
        velocidadeMovimento = velocidade;
        direcao = dir;
    }

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();
    void setPoint(float px, float py);
    void mover();
    void executar();
    void salvar();
    void salvarDataBuffer();
    void danificar(Jogador* p);

    int getPontos() const
    {
        return 10;
    }
};