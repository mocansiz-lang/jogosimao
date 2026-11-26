#include "Gerenciador_Colisoes.h"
#include "AreiaMovedica.h"

Gerenciador_Colisoes::Gerenciador_Colisoes(Jogador* Pessoa)
    : player1(Pessoa)
{
}

Gerenciador_Colisoes::~Gerenciador_Colisoes()
{
    limpar();
}

void Gerenciador_Colisoes::limpar()
{
    // Remove as referências aos inimigos e obstáculos.
    // Eles são destruídos pela ListaEntidades da fase.
    LIs.clear();
    LOs.clear();

    // Os projéteis pertencem ao Gerenciador_Colisoes.
    for (Projetil* p : LPs)
        delete p;

    LPs.clear();
}

void Gerenciador_Colisoes::incluirProjetil(Projetil* pp)
{
    if (pp != nullptr)
        LPs.push_back(pp);
}

void Gerenciador_Colisoes::incluirInimigo(Inimigo* pi)
{
    if (pi != nullptr)
        LIs.push_back(pi);
}

void Gerenciador_Colisoes::incluirObstaculo(Obstaculo* po)
{
    if (po != nullptr)
        LOs.push_back(po);
}

void Gerenciador_Colisoes::tratarColisoesInimgsObstacs()
{
    for (Inimigo* inimigo : LIs)
    {
        for (Obstaculo* obstaculo : LOs)
        {
            sf::FloatRect inim = inimigo->getLados();
            sf::FloatRect plataforma = obstaculo->getLados();

            float inferiorAtual = inim.top + inim.height;
            float superiorAtual = inim.top;

            float inferiorAnterior =
                inferiorAtual - inimigo->getVelocidadeY();

            float superiorAnterior =
                superiorAtual - inimigo->getVelocidadeY();

            bool colisaoHorizontal =
                inim.left + inim.width > plataforma.left &&
                inim.left < plataforma.left + plataforma.width;

            if (!colisaoHorizontal)
                continue;

            if (inimigo->getVelocidadeY() >= 0.f &&
                inferiorAnterior <= plataforma.top &&
                inferiorAtual >= plataforma.top)
            {
                inimigo->setPoint(
                    inim.left,
                    plataforma.top - inim.height
                );

                inimigo->setVelocidadeY(0.f);
                inimigo->setNoChao(true);
            }

            else if (inimigo->getVelocidadeY() < 0.f &&
                superiorAnterior >= plataforma.top + plataforma.height &&
                superiorAtual <= plataforma.top + plataforma.height)
            {
                inimigo->setPoint(
                    inim.left,
                    plataforma.top + plataforma.height
                );

                inimigo->setVelocidadeY(0.f);
            }
        }
    }
}

bool Gerenciador_Colisoes::verificarColisao(
    Entidade* pe1, Entidade* pe2) const
{
    return pe1->getLados().intersects(pe2->getLados());
}

void Gerenciador_Colisoes::tratarColisoesJogsObstacs()
{
    bool naAreia = false;

    for (Obstaculo* obstaculo : LOs)
    {
        sf::FloatRect jogador = player1->getLados();
        sf::FloatRect plataforma = obstaculo->getLados();

        float inferiorAtual = jogador.top + jogador.height;
        float superiorAtual = jogador.top;

        float inferiorAnterior =
            inferiorAtual - player1->getVelocidadeY();

        float superiorAnterior =
            superiorAtual - player1->getVelocidadeY();

        bool colisaoHorizontal =
            jogador.left + jogador.width > plataforma.left &&
            jogador.left < plataforma.left + plataforma.width;

        if (!colisaoHorizontal)
            continue;

        if (player1->getVelocidadeY() >= 0.f &&
            inferiorAnterior <= plataforma.top &&
            inferiorAtual >= plataforma.top)
        {
            player1->aterrissar(
                plataforma.top - jogador.height
            );

            obstaculo->obstaculizar(player1);

            if (dynamic_cast<AreiaMovedica*>(obstaculo) != nullptr)
                naAreia = true;
        }

        else if (player1->getVelocidadeY() < 0.f &&
            superiorAnterior >= plataforma.top + plataforma.height &&
            superiorAtual <= plataforma.top + plataforma.height)
        {
            player1->setPoint(
                player1->getLados().left,
                plataforma.top + plataforma.height
            );

            player1->setVelocidadeY(0.f);
        }
    }

    if (!naAreia)
        player1->setVelocidade(5.0f);
}

void Gerenciador_Colisoes::tratarColisoesJogsParedes()
{
    sf::FloatRect lado = player1->getCirculo().getGlobalBounds();
    sf::Vector2f pos = player1->getCirculo().getPosition();

    if (lado.left < 0)
        pos.x -= lado.left;

    if (lado.left + lado.width > W_LARGURA)
        pos.x -= (lado.left + lado.width - W_LARGURA);

    if (lado.top < 0)
        pos.y -= lado.top;

    if (lado.top + lado.height > W_ALTURA)
        pos.y -= (lado.top + lado.height - W_ALTURA);

    player1->getCirculo().setPosition(pos);
}

void Gerenciador_Colisoes::tratarColisoesJogsInimgs()
{
    for (Inimigo* inimigo : LIs)
    {
        if (verificarColisao(player1, inimigo))
        {
            if (!inimigo->getColidindoJogador())
            {
                inimigo->danificar(player1);
                inimigo->setColidindoJogador(true);
            }

            sf::Vector2f pos = player1->getCirculo().getPosition();
            sf::FloatRect inim = inimigo->getLados();

            if (pos.x < inim.left)
                pos.x -= 20.f;
            else
                pos.x += 20.f;

            player1->getCirculo().setPosition(pos);
        }
        else
        {
            inimigo->setColidindoJogador(false);
        }
    }
}

void Gerenciador_Colisoes::tratarColisoesJogsProjeteis()
{
    for (auto it = LPs.begin(); it != LPs.end(); )
    {
        Projetil* p = *it;

        if (verificarColisao(player1, p))
        {
            if (player1->estaVivo())
                player1->tomarDano(p->getDano());

            p->desativar();
        }

        if (!p->getAtivo() || p->saiuDaTela())
        {
            delete p;
            it = LPs.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void Gerenciador_Colisoes::executar()
{
    tratarColisoesJogsParedes();
    tratarColisoesJogsInimgs();
    tratarColisoesJogsObstacs();
    tratarColisoesInimgsObstacs();

    for (auto it = LPs.begin(); it != LPs.end(); )
    {
        Projetil* p = *it;

        if (!p->getAtivo())
        {
            delete p;
            it = LPs.erase(it);
            continue;
        }

        p->executar();

        if (p->saiuDaTela())
        {
            delete p;
            it = LPs.erase(it);
        }
        else
        {
            p->desenhar();
            ++it;
        }
    }

    tratarColisoesJogsProjeteis();
}