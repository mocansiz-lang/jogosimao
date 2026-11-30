
#pragma once
#include "Fase.h"

class Fase1 : public Fase
{
private:
    const int maxInimMedios;
    const int maxInimFaceis;

protected:
    void criarInimFaceis();
    void criarInimMedios();

    void criarObstFaceis();
    void criarObstMedios();

    void criarInimigos();
    void criarObstaculo();

public:
    Fase1(Gerenciador_Colisoes* gerenciador, bool gerarCenario = true);
    ~Fase1();
};
