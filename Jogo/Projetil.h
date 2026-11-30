#pragma once
#include "Entidade.h"
#include <iostream>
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
    void salvarEstado(std::ostream& arquivo);

    void carregarEstado(
        float x,
        float y,
        float vx,
        float vy,
        int dano,
        bool estadoAtivo);
    void executar();
    void salvar();
    void salvarDataBuffer();
    sf::FloatRect getLados();

    bool saiuDaTela();
    int getDano() const;

    bool getAtivo() const { return ativo; }
    void desativar() { ativo = false; }
};