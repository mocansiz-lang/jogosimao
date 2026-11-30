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
    float getLargura() const { return largura; }
    void executar();
    void salvar();
    void salvarDataBuffer();
    void obstaculizar(Jogador* p);
    using Obstaculo::obstaculizar;

    sf::FloatRect getLados();
};