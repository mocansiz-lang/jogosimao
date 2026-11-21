#pragma once
#include "Entidade.h"

class Projetil : public Entidade
{
private:
    sf::CircleShape circulo;
    sf::Vector2f direcao;
    float velocidade;
    int dano;
    bool ativo;

public:
    Projetil(float px, float py, sf::Vector2f dir, int danoProj = 1, float vel = 6.0f);
    ~Projetil();

    void setPoint(float px, float py);
    void executar();
    void salvar();

    sf::FloatRect getLados()
    {
        return circulo.getGlobalBounds();
    }

    bool isAtivo() const { return ativo; }
    void desativar() { ativo = false; }
    int getDano() const { return dano; }
};
