
#include "Fase1.h"
#include "Inim_Facil.h"
#include "Inim_Medio.h"
#include "Grama.h"
#include "AreiaMovedica.h"
#include <cstdlib>
#include <ctime>

Fase1::Fase1(Gerenciador_Colisoes* gerenciador)
    : Fase(gerenciador),
    maxInimFaceis(7),
    maxInimMedios(7)
{
    static bool sorteioInicializado = false;

    if (!sorteioInicializado)
    {
        srand(static_cast<unsigned int>(time(nullptr)));
        sorteioInicializado = true;
    }

    criarCenario();
}

Fase1::~Fase1()
{
}

void Fase1::criarInimFaceis()
{
    int quantidade = 3 + rand() % (maxInimFaceis - 2);

    for (int i = 0; i < quantidade; i++)
    {
        Inim_Facil* inimigo = new Inim_Facil();

        float x = (1920.f / (quantidade + 1)) * (i + 1);

        inimigo->setPoint(x, 100.f);

        incluirInimigo(inimigo);
    }
}

void Fase1::criarInimMedios()
{
    int quantidade = 3 + rand() % (maxInimMedios - 2);

    for (int i = 0; i < quantidade; i++)
    {
        Inim_Medio* inimigo = new Inim_Medio(GC);

        float x = (1920.f / (quantidade + 1)) * (i + 1);

        inimigo->setPoint(x, 250.f);

        incluirInimigo(inimigo);
    }
}
void Fase1::criarObstFaceis()
{
    // Chão contínuo
    Grama* chao = new Grama(0.f, 1030.f, 1920.f, 50.f);
    incluirObstaculo(chao);

    // Plataformas suspensas aleatórias
    int quantidade = 3 + rand() % 5;

    for (int i = 0; i < quantidade; i++)
    {
        float x = static_cast<float>(rand() % 1620);
        float y = static_cast<float>(650 + rand() % 251);

        Grama* grama = new Grama(x, y, 300.f, 50.f);

        incluirObstaculo(grama);
    }
}

void Fase1::criarObstMedios()
{
    int quantidade = 3 + rand() % 5;

    for (int i = 0; i < quantidade; i++)
    {
        float x = static_cast<float>(rand() % 890);
        float y = (rand() % 2 == 0) ? 400.f : 900.f;

        AreiaMovedica* areia =
            new AreiaMovedica(x, y, 1030.f);

        incluirObstaculo(areia);
    }
}

void Fase1::criarInimigos()
{
    criarInimMedios();
}

void Fase1::criarObstaculo()
{
    criarObstMedios();
}
