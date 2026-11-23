#pragma once
#include "Jogador.h"
#include "Inimigo.h"
#include "Obstaculo.h"
#include <list>

class Gerenciador_Colisoes
{
private:
    Jogador* player1;
    std::list<Inimigo*> LIs;
    std::list<Obstaculo*> LOs;

public:
    Gerenciador_Colisoes(Jogador* Pessoa);
    ~Gerenciador_Colisoes();

    void incluirInimigo(Inimigo* pi);
    void incluirObstaculo(Obstaculo* po);
    void tratarColisoesInimgsObstacs();
    bool verificarColisao(Entidade* pe1, Entidade* pe2) const;
    void tratarColisoesJogsObstacs();
    void tratarColisoesJogsParedes();
    void tratarColisoesJogsInimgs();
    Jogador* getJogador() const { return player1; }

    void executar();
};