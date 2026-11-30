
#include "Fase2.h"
#include "Bruxa.h"
#include "Demonio.h"
#include "Grama.h"
#include "AreiaMovedica.h"
#include "Espinho.h"
#include <cstdlib>
#include <algorithm>
#include <random>
#include <vector>
#include <cmath>

Fase2::Fase2(Gerenciador_Colisoes* gerenciador, bool gerarCenario)
    : Fase(gerenciador),
    maxInimMedios(7),
    maxChefes(5),
    maxObstMedios(7),
    maxObstDificeis(7)
{
    if (gerarCenario)
        criarCenario();
}

Fase2::~Fase2()
{
}

void Fase2::criarInimFaceis()
{
}

void Fase2::criarInimMedios()
{
    int quantidade = 3 + rand() % (maxInimMedios - 2);

    for (int i = 0; i < quantidade; i++)
    {
        Bruxa* inimigo = new Bruxa(GC);

        float x = static_cast<float>(rand() % 1700);
        float y = static_cast<float>(200 + rand() % 500);

        inimigo->setPoint(x, y);
        incluirInimigo(inimigo);
    }
}

void Fase2::criarObstFaceis()
{
    Grama* chao = new Grama(0.f, 1030.f, 1920.f, 50.f);
    incluirObstaculo(chao);

    std::vector<sf::Vector2f> posicoes =
    {
        {100.f, 780.f},
        {400.f, 630.f},
        {750.f, 780.f},
        {1100.f, 630.f},
        {1500.f, 780.f},
        {200.f, 430.f},
        {650.f, 430.f},
        {1150.f, 430.f},
        {1600.f, 580.f},
        {900.f, 230.f},
        {1400.f, 230.f}
    };

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(posicoes.begin(), posicoes.end(), gen);

    int quantidade = 4 + rand() % 5;

    std::vector<sf::Vector2f> selecionadas;

    for (const sf::Vector2f& posicao : posicoes)
    {
        if (static_cast<int>(selecionadas.size()) >= quantidade)
            break;

        if (posicao.y + 50.f > 930.f)
            continue;

        bool posicaoValida = true;

        for (const sf::Vector2f& existente : selecionadas)
        {
            bool sobrepoeHorizontal =
                posicao.x < existente.x + 300.f &&
                posicao.x + 300.f > existente.x;

            float diferencaVertical =
                std::abs(posicao.y - existente.y);

            if (sobrepoeHorizontal && diferencaVertical < 150.f)
            {
                posicaoValida = false;
                break;
            }
        }

        if (posicaoValida)
        {
            selecionadas.push_back(posicao);

            Grama* plataforma = new Grama(
                posicao.x,
                posicao.y,
                300.f,
                50.f
            );

            incluirObstaculo(plataforma);
        }
    }
}
void Fase2::criarObstMedios()
{
    std::vector<sf::Vector2f> posicoes =
    {
        {100.f, 850.f},
        {400.f, 800.f},
        {700.f, 750.f},
        {1100.f, 850.f},
        {1500.f, 800.f},
        {250.f, 330.f},
        {800.f, 580.f},
        {1300.f, 430.f},
        {1700.f, 680.f}
    };

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(posicoes.begin(), posicoes.end(), gen);

    int quantidade = 3 + rand() % 4;

    for (int i = 0; i < quantidade; i++)
    {
        AreiaMovedica* areia =
            new AreiaMovedica(200.f, posicoes[i].x, posicoes[i].y);

        incluirObstaculo(areia);
    }
}
void Fase2::criarInimigos()
{
    criarInimMedios();

    int quantidade = 3 + rand() % (maxChefes - 2);

    for (int i = 0; i < quantidade; i++)
    {
        Demonio* inimigo = new Demonio(GC);

        float x = static_cast<float>(rand() % 1700);
        float y = static_cast<float>(200 + rand() % 500);

        inimigo->setPoint(x, y);
        incluirInimigo(inimigo);
    }
}

void Fase2::criarObstaculo()
{
    criarObstMedios();

    std::vector<float> posicoes =
    {
        100.f,
        300.f,
        550.f,
        800.f,
        1050.f,
        1300.f,
        1550.f,
        1800.f
    };

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(posicoes.begin(), posicoes.end(), gen);

    int quantidade = 3 + rand() % 3;

    for (int i = 0; i < quantidade; i++)
    {
        Espinho* espinho = new Espinho(posicoes[i], 1020.f);

        incluirObstaculo(espinho);
    }
}
