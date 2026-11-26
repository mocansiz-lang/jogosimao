
#pragma once
#include "Personagem.h"

class Jogador : public Personagem
{
private:
    sf::CircleShape circulo;
    float velocidade;

    float velocidadeY;
    float gravidade;
    float forcaPulo;

    bool noChao;
    bool espacoAnterior;

public:
    Jogador();

    void mover();
    void executar();
    void salvar();
    void reiniciar();

    void setVelocidade(float v) { velocidade = v; }
    float getVelocidade() const { return velocidade; }

    void setVelocidadeY(float v) { velocidadeY = v; }
    float getVelocidadeY() const { return velocidadeY; }

    bool getNoChao() const { return noChao; }
    void setNoChao(bool estado) { noChao = estado; }

    void setPoint(float x, float y)
    {
        circulo.setPosition(x, y);
    }

    void aterrissar(float y);

    sf::FloatRect getLados()
    {
        return circulo.getGlobalBounds();
    }

    sf::CircleShape& getCirculo() { return circulo; }
};
