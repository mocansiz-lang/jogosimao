#include "Jogador.h"

Jogador::Jogador()
    : Personagem(10, "Jogador"),
    velocidade(8.0f),
    velocidadeY(0.f),
    gravidade(0.5f),
    forcaPulo(16.f),
    noChao(false),
    espacoAnterior(false)
{
    circulo.setRadius(35.f);
    circulo.setFillColor(sf::Color::Blue);
    circulo.setPosition(375.f, 620.f);

    pFig = &circulo;
}
void Jogador::mover()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        circulo.move(velocidade, 0.f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        circulo.move(-velocidade, 0.f);

    bool espacoAtual =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Space);

    if (espacoAtual && !espacoAnterior && noChao)
    {
        velocidadeY = -forcaPulo;
        noChao = false;
    }

    espacoAnterior = espacoAtual;

    velocidadeY += gravidade;
    circulo.move(0.f, velocidadeY);
}
void Jogador::aterrissar(float y)
{
    circulo.setPosition(circulo.getPosition().x, y);

    velocidadeY = 0.f;
    noChao = true;
}
void Jogador::executar()
{
    if (estaVivo())
        mover();
}
void Jogador::salvar()
{
}
void Jogador::reiniciar()
{
    // Restaura as vidas
    num_vidas = 10;

    // Restaura a posição
    circulo.setPosition(375.f, 620.f);

    // Restaura a física
    velocidadeY = 0.f;
    velocidade = 8.f;

    noChao = false;
    espacoAnterior = false;
}