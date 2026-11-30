
#pragma once
#include "Obstaculo.h"

class Grama : public Obstaculo
{
private:
    sf::RectangleShape Chao;

public:
    Grama(float x = 500.f, float y = 300.f,
        float largura = 300.f, float altura = 50.f);

    ~Grama();

    void executar();
    void salvar();
    void salvarDataBuffer();
    void obstaculizar(Jogador* p);
    using Obstaculo::obstaculizar;

    sf::FloatRect getLados()
    {
        return Chao.getGlobalBounds();
    }

    sf::RectangleShape& getRetangulo()
    {
        return Chao;
    }
};
