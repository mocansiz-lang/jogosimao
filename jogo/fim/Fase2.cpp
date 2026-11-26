
#include "Fase2.h"
#include "Inim_Medio.h"
#include "Inim_Dificil.h"
#include "Grama.h"
#include "AreiaMovedica.h"
#include "Espinho.h"
#include <cstdlib>

Fase2::Fase2(Gerenciador_Colisoes* gerenciador)
    : Fase(gerenciador),
    maxInimMedios(7),
    maxChefes(5),
    maxObstMedios(7),
    maxObstDificeis(7)
{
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
        Inim_Medio* inimigo = new Inim_Medio(GC);

        float x = static_cast<float>(rand() % 1700);
        float y = static_cast<float>(200 + rand() % 500);

        inimigo->setPoint(x, y);
        incluirInimigo(inimigo);
    }
}

void Fase2::criarObstFaceis()
{
    // Chao fixo
    Grama* chao = new Grama(0.f, 1030.f, 1920.f, 50.f);
    incluirObstaculo(chao);
}

void Fase2::criarObstMedios()
{
    int quantidade = 3 + rand() % (maxObstMedios - 2);

    for (int i = 0; i < quantidade; i++)
    {
        float largura = 200.f;
        float x = static_cast<float>(rand() % 1720);
        float y = static_cast<float>(750 + rand() % 251);

        AreiaMovedica* areia = new AreiaMovedica(largura, x, y);
        incluirObstaculo(areia);
    }
}

void Fase2::criarInimigos()
{
    // Inimigos medios
    criarInimMedios();

    // Chefes
    int quantidade = 3 + rand() % (maxChefes - 2);

    for (int i = 0; i < quantidade; i++)
    {
        Inim_Dificil* inimigo = new Inim_Dificil(GC->getJogador());

        float x = static_cast<float>(rand() % 1700);
        float y = static_cast<float>(200 + rand() % 500);

        inimigo->setPoint(x, y);
        incluirInimigo(inimigo);
    }
}
void Fase2::criarObstaculo()
{
    // Areias movedicas
    criarObstMedios();

    // Espinhos na altura do chao
    int quantidade = 3 + rand() % (maxObstDificeis - 2);

    for (int i = 0; i < quantidade; i++)
    {
        float x = static_cast<float>(rand() % 1820);
        float y = 1030.f;

        Espinho* espinho = new Espinho(x, y);

        incluirObstaculo(espinho);
    }
}