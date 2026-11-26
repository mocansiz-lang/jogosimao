#pragma once
#include "Entidade.h"

class Projetil : public Entidade
{
protected:
    bool ativo;

private:
    sf::CircleShape forma;
    float velocidadeX;
    float velocidadeY;
    int dano;

public:
    Projetil(float x, float y, float dx, float dy);
    ~Projetil();

    void executar();
    void salvar();
    sf::FloatRect getLados();

    bool saiuDaTela();
    int getDano() const;

    bool getAtivo() const { return ativo; }
    void desativar() { ativo = false; }
};