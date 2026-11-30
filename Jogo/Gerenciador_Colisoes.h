#pragma once

#include "Jogador.h"
#include "Inimigo.h"
#include "Obstaculo.h"
#include "Projetil.h"

#include <vector>
#include <list>
#include <set>
#include <iostream>

class Gerenciador_Colisoes
{
private:
    Jogador* player1;
    Jogador* player2;

    bool doisJogadores;

    std::vector<Inimigo*> LIs;
    std::list<Obstaculo*> LOs;
    std::set<Projetil*> LPs;

    void tratarAtaquesJogadores();
    void tratarColisoesJogsObstacs(Jogador* jogador);
    void tratarColisoesJogsParedes(Jogador* jogador);
    void tratarColisoesJogsInimgs(Jogador* jogador);
    void tratarColisoesJogsProjeteis();
    void tratarColisoesInimgsObstacs();

public:
    Gerenciador_Colisoes(Jogador* p1, Jogador* p2);
    ~Gerenciador_Colisoes();

    void salvarProjeteis(std::ostream& arquivo) const;
    bool carregarProjeteis(std::istream& arquivo);

    void incluirInimigo(Inimigo* pi);
    void incluirObstaculo(Obstaculo* po);
    void incluirProjetil(Projetil* pp);

    void limpar();

    bool temPlataformaAbaixo(float x, float y) const;
    bool verificarColisao(Entidade* pe1, Entidade* pe2) const;
    bool todosInimigosDerrotados() const;
    Jogador* getJogador() const { return player1; }
    Jogador* getJogador2() const { return player2; }

    void setDoisJogadores(bool estado)
    {
        doisJogadores = estado;
    }

    bool getDoisJogadores() const
    {
        return doisJogadores;
    }

    Jogador* getJogadorAlvo(float x, float y) const;

    void executar();
};
