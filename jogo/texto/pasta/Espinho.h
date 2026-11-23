#pragma once
#include "Obstaculo.h"
#include "Jogador.h"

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
    void obstaculizar(Jogador* p);

    sf::FloatRect getLados();
};