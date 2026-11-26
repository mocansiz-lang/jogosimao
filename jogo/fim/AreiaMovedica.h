#pragma once
#include "Obstaculo.h"
#include "Jogador.h"

class AreiaMovedica : public Obstaculo
{
private:
    float largura;
    sf::RectangleShape forma;

public:
    AreiaMovedica(float larg, float x, float y);
    ~AreiaMovedica();

    void executar();
    void salvar();
    void obstaculizar(Jogador* p);

    sf::FloatRect getLados();
};