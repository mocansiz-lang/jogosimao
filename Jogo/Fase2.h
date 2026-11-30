
#pragma once
#include "Fase.h"

class Fase2 : public Fase
{
private:
    const int maxInimMedios;
    const int maxChefes;
    const int maxObstMedios;
    const int maxObstDificeis;

protected:
    void criarInimFaceis();
    void criarInimMedios();

    void criarObstFaceis();
    void criarObstMedios();

    void criarInimigos();
    void criarObstaculo();

public:
    Fase2(Gerenciador_Colisoes* gerenciador, bool gerarCenario = true);
    ~Fase2();
};
