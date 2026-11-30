#pragma once

#include "Ente.h"
#include "Gerenciador_Colisoes.h"
#include "ListaEntidades.h"
#include <iostream>
#include <fstream>

class Fase : public Ente
{
protected:
    ListaEntidades lista_ents;
    Gerenciador_Colisoes* GC;

    sf::Font fonte;
    sf::Text textoVidas;

    void incluirInimigo(Inimigo* inimigo);
    void incluirObstaculo(Obstaculo* obstaculo);

    virtual void criarInimFaceis() = 0;
    virtual void criarObstFaceis() = 0;
    virtual void criarInimMedios() = 0;
    virtual void criarObstMedios() = 0;
    virtual void criarInimigos() = 0;
    virtual void criarObstaculo() = 0;

    void criarCenario();

public:
    Fase(Gerenciador_Colisoes* gerenciador);
    virtual ~Fase();

    void mostrarVidas();
    virtual void executar();

    void salvarEstado(std::ostream& arquivo) const;
    bool carregarEstado(std::istream& arquivo);
};