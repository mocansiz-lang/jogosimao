
#pragma once
#include "Obstaculo.h"

class Jogador;

class Espinho : public Obstaculo
{
private:
    short int danosidade;
    sf::RectangleShape forma;

public:
    Espinho(float x, float y);
    ~Espinho();

    void salvarDataBuffer();
    void executar();
    void salvar();

    sf::FloatRect getLados();

    void obstaculizar(Jogador* p);
    void obstaculizar(Inimigo* p);
};
