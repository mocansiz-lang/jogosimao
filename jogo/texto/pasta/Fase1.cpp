#include "Fase1.h"
#include "Inim_Facil.h"
#include "Inim_Medio.h"
#include "Grama.h"
#include "AreiaMovedica.h"

Fase1::Fase1(Gerenciador_Colisoes* gerenciador)
    : Fase(gerenciador), maxInimMedios(3)
{
    criarCenario();
}

Fase1::~Fase1()
{
}

void Fase1::criarInimFaceis()
{
    Inim_Facil* inim1 = new Inim_Facil();
    inim1->setPoint(200.f, 100.f);
    incluirInimigo(inim1);

    Inim_Facil* inim2 = new Inim_Facil();
    inim2->setPoint(500.f, 100.f);
    incluirInimigo(inim2);
}

void Fase1::criarInimMedios()
{
    for (int i = 0; i < maxInimMedios; i++)
    {
        Inim_Medio* inimigo = new Inim_Medio();

        inimigo->setPoint(300.f + i * 200.f, 250.f);

        incluirInimigo(inimigo);
    }
}
void Fase1::criarObstFaceis()
{
    // Plataformas suspensas
    Grama* grama1 = new Grama(100.f, 800.f);
    Grama* grama2 = new Grama(600.f, 650.f);
    Grama* grama3 = new Grama(1100.f, 800.f);

    // Partes de grama do chão
    Grama* chao1 = new Grama(0.f, 1030.f, 400.f, 50.f);
    Grama* chao2 = new Grama(600.f, 1030.f, 300.f, 50.f);
    Grama* chao3 = new Grama(1100.f, 1030.f, 820.f, 50.f);

    incluirObstaculo(grama1);
    incluirObstaculo(grama2);
    incluirObstaculo(grama3);

    incluirObstaculo(chao1);
    incluirObstaculo(chao2);
    incluirObstaculo(chao3);
}

void Fase1::criarObstMedios()
{
    // Areias movediças no mesmo nível do chão
    AreiaMovedica* areia1 =
        new AreiaMovedica(200.f, 400.f, 1030.f);

    AreiaMovedica* areia2 =
        new AreiaMovedica(200.f, 900.f, 1030.f);

    incluirObstaculo(areia1);
    incluirObstaculo(areia2);
}
void Fase1::criarInimigos()
{
    criarInimMedios();
}

void Fase1::criarObstaculo()
{
    criarObstMedios();
}