#pragma once
#include "Personagem.h"
#include "Projetil.h"
#include <vector>

class Jogador :
    public Personagem
{
private:
    sf::CircleShape circulo;
    int cooldownDano;
    sf::Vector2f ultimaDirecao;
    sf::Clock clockDisparo;
    std::vector<Projetil*> projeteis;

public:
    Jogador();
    ~Jogador();
    void mover();
    void atirar();
    void limparProjeteis();
    void executar();
    void salvar();
    void tomarDano(int dano);
    void setPoint(float px, float py);

    sf::FloatRect getLados()
    {
        return circulo.getGlobalBounds();
    }
    sf::CircleShape& getCirculo() { return circulo; }
    std::vector<Projetil*>& getProjeteis() { return projeteis; }
};
