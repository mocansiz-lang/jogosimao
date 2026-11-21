#include "Jogador.h"
#include <cmath>

Jogador::Jogador() :
    Personagem(10, "Jogador"),
    cooldownDano(0),
    ultimaDirecao(1.f, 0.f)
{
    circulo.setRadius(50.f);
    circulo.setFillColor(sf::Color::Green);
    setPoint(375.f, 620.f);
    pFig = &circulo;
}

Jogador::~Jogador()
{
    limparProjeteis();
}

void Jogador::limparProjeteis()
{
    for (Projetil* p : projeteis)
    {
        delete p;
    }
    projeteis.clear();
}

void Jogador::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    circulo.setPosition(sf::Vector2f(px, py));
}

void Jogador::tomarDano(int dano)
{
    if (cooldownDano <= 0)
    {
        Personagem::tomarDano(dano);
        cooldownDano = 30;
    }
}

void Jogador::mover()
{
    sf::Vector2f dirMov(0.f, 0.f);

#if SFML_VERSION_MAJOR >= 3
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) dirMov.x += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) dirMov.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) dirMov.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) dirMov.y += 1.f;
#else
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) dirMov.x += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) dirMov.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) dirMov.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) dirMov.y += 1.f;
#endif

    if (dirMov.x != 0.f || dirMov.y != 0.f)
    {
        float mag = std::sqrt(dirMov.x * dirMov.x + dirMov.y * dirMov.y);
        ultimaDirecao = sf::Vector2f(dirMov.x / mag, dirMov.y / mag);
        circulo.move(sf::Vector2f(dirMov.x * 2.0f, dirMov.y * 2.0f));
    }

    sf::Vector2f pos = circulo.getPosition();
    Entidade::setPoint(pos.x, pos.y);
}

void Jogador::atirar()
{
    if (clockDisparo.getElapsedTime().asSeconds() >= 1.0f)
    {
        sf::Vector2f pos = circulo.getPosition();
        float centroX = pos.x + circulo.getRadius() - 8.f;
        float centroY = pos.y + circulo.getRadius() - 8.f;

        projeteis.push_back(new Projetil(centroX, centroY, ultimaDirecao));
        clockDisparo.restart();
    }
}

void Jogador::executar()
{
    if (cooldownDano > 0)
    {
        cooldownDano--;
    }

    mover();
    atirar();

    for (size_t i = 0; i < projeteis.size(); )
    {
        if (projeteis[i] != nullptr)
        {
            projeteis[i]->executar();
        }
        if (projeteis[i] == nullptr || !projeteis[i]->isAtivo())
        {
            delete projeteis[i];
            projeteis.erase(projeteis.begin() + i);
        }
        else
        {
            i++;
        }
    }
}

void Jogador::salvar()
{
}
