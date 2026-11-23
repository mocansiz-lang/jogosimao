#pragma once
#include "Personagem.h"

class Jogador;

class Inimigo : public Personagem
{
protected:
    int nivel_maldade;

    float velocidadeY;
    float gravidade;
    bool noChao;
    bool colidindoJogador;
    sf::RectangleShape Retangulo;

public:
    void aplicarGravidade();
    float getVelocidadeY() const { return velocidadeY; }
    void setVelocidadeY(float v) { velocidadeY = v; }
    void setNoChao(bool estado) { noChao = estado; }
    Inimigo(int vidas = 1, const std::string& nome = "Inimigo", int maldade = 1);
    virtual ~Inimigo();

    int getNivelMaldade() const;
    void setNivelMaldade(int n);
    bool getColidindoJogador() const { return colidindoJogador; }
    void setColidindoJogador(bool estado) { colidindoJogador = estado; }
    virtual void danificar(Jogador* p) = 0;
    virtual sf::FloatRect getLados() = 0;
};