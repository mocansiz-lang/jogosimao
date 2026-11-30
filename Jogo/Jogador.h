
#pragma once
#include "Personagem.h"
#include <SFML/Graphics.hpp>
#include <iostream>

class Inimigo;

class Jogador : public Personagem
{
protected:
    int pontos;

private:
    sf::CircleShape circulo;

    float velocidade;
    float velocidadeBase;
    float forcaPulo;

    bool espacoAnterior;
    bool segundoJogador;

    bool olhandoDireita;
    bool ataqueAnterior;
    bool ataqueSolicitado;

    int quadrosInvulneravel;
    sf::Color corBase;

    void atualizarInvulnerabilidade();

public:
    Jogador(bool jogador2 = false);

    void mover();
    void executar();
    void salvar();
    void salvarDataBuffer();
    void reiniciar();

    void tomarDano(int dano);

    void colidir(Inimigo* pIn);

    void salvarEstado(std::ostream& arquivo);
    bool carregarEstado(std::istream& arquivo);

    int getPontos() const { return pontos; }
    void setPontos(int p) { pontos = p; }
    void adicionarPontos(int p) { pontos += p; }

    bool consumirAtaque()
    {
        if (ataqueSolicitado)
        {
            ataqueSolicitado = false;
            return true;
        }

        return false;
    }

    sf::FloatRect getAreaAtaque();

    bool getOlhandoDireita() const
    {
        return olhandoDireita;
    } 

    void setVelocidade(float v) { velocidade = v; }
    float getVelocidade() const { return velocidade; }
    float getVelocidadeBase() const { return velocidadeBase; }
    void restaurarVelocidade() { velocidade = velocidadeBase; }

    void setPoint(float x, float y)
    {
        Entidade::setPoint(x, y);

        sf::FloatRect caixa = circulo.getGlobalBounds();
        sf::Vector2f pos = circulo.getPosition();

        circulo.setPosition(x - (caixa.left - pos.x), y - (caixa.top - pos.y));
    }
    sf::FloatRect getLados()
    {
        return circulo.getGlobalBounds();
    }

    sf::CircleShape& getCirculo() { return circulo; }
};
