#include "Gerenciador_Colisoes.h"

#include <string>
#include <fstream>
#include <iostream>

Gerenciador_Colisoes::Gerenciador_Colisoes(
    Jogador* p1, Jogador* p2)
    : player1(p1),
    player2(p2),
    doisJogadores(false)
{
}

Gerenciador_Colisoes::~Gerenciador_Colisoes()
{
    limpar();
}

void Gerenciador_Colisoes::limpar()
{
    LIs.clear();
    LOs.clear();

    for (Projetil* p : LPs)
        delete p;

    LPs.clear();
}

void Gerenciador_Colisoes::incluirProjetil(Projetil* pp)
{
    if (pp != nullptr)
        LPs.insert(pp);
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

bool Gerenciador_Colisoes::verificarColisao(
    Entidade* pe1, Entidade* pe2) const
{
    if (pe1 == nullptr || pe2 == nullptr)
        return false;

    return pe1->getLados().intersects(pe2->getLados());
}

bool Gerenciador_Colisoes::temPlataformaAbaixo(float x, float y) const
{
    for (Obstaculo* obstaculo : LOs)
    {
        if (obstaculo == nullptr)
            continue;

        if (obstaculo->getDanoso())
            continue;

        sf::FloatRect plataforma = obstaculo->getLados();

        if (x >= plataforma.left &&
            x <= plataforma.left + plataforma.width &&
            y >= plataforma.top - 2.f &&
            y <= plataforma.top + 6.f)
        {
            return true;
        }
    }

    return false;
}

Jogador* Gerenciador_Colisoes::getJogadorAlvo(float x, float y) const
{
    Jogador* alvo = nullptr;
    float menorDistancia = 0.f;

    if (player1 != nullptr && player1->estaVivo())
    {
        sf::Vector2f pos = player1->getCirculo().getPosition();

        float dx = pos.x + 35.f - x;
        float dy = pos.y + 35.f - y;

        menorDistancia = dx * dx + dy * dy;
        alvo = player1;
    }

    if (doisJogadores && player2 != nullptr && player2->estaVivo())
    {
        sf::Vector2f pos = player2->getCirculo().getPosition();

        float dx = pos.x + 35.f - x;
        float dy = pos.y + 35.f - y;

        float distancia = dx * dx + dy * dy;

        if (alvo == nullptr || distancia < menorDistancia)
        {
            menorDistancia = distancia;
            alvo = player2;
        }
    }

    return alvo;
}

void Gerenciador_Colisoes::tratarColisoesJogsParedes(
    Jogador* jogador)
{
    if (jogador == nullptr || !jogador->estaVivo())
        return;

    sf::FloatRect lado = jogador->getLados();

    float dx = 0.f;
    float dy = 0.f;

    if (lado.left < 0.f)
        dx = -lado.left;

    if (lado.left + lado.width > W_LARGURA)
        dx = W_LARGURA - (lado.left + lado.width);

    if (lado.top < 0.f)
    {
        dy = -lado.top;

        if (jogador->getVelocidadeY() < 0.f)
            jogador->setVelocidadeY(0.f);
    }

    if (lado.top + lado.height > W_ALTURA)
    {
        dy = W_ALTURA - (lado.top + lado.height);

        jogador->setVelocidadeY(0.f);
        jogador->setNoChao(true);
    }

    if (dx != 0.f || dy != 0.f)
        jogador->empurrar(dx, dy);
}


void Gerenciador_Colisoes::tratarColisoesJogsObstacs(
    Jogador* jogador)
{
    if (jogador == nullptr || !jogador->estaVivo())
        return;

    jogador->setNoChao(false);
    jogador->restaurarVelocidade();

    for (Obstaculo* obstaculo : LOs)
    {
        if (obstaculo != nullptr && verificarColisao(jogador, obstaculo))
            obstaculo->obstaculizar(jogador);
    }
}

void Gerenciador_Colisoes::tratarColisoesInimgsObstacs()
{
    for (Inimigo* inimigo : LIs)
    {
        if (inimigo == nullptr || !inimigo->estaVivo())
            continue;

        inimigo->setNoChao(false);

        for (Obstaculo* obstaculo : LOs)
        {
            if (obstaculo != nullptr && verificarColisao(inimigo, obstaculo))
                obstaculo->obstaculizar(inimigo);
        }
    }
}

void Gerenciador_Colisoes::tratarColisoesJogsProjeteis()
{
    for (auto it = LPs.begin(); it != LPs.end();)
    {
        Projetil* p = *it;

        if (p->getAtivo())
        {
            if (player1 != nullptr && player1->estaVivo() &&
                verificarColisao(player1, p))
            {
                player1->tomarDano(p->getDano());
                p->desativar();
            }
            else if (doisJogadores &&
                player2 != nullptr && player2->estaVivo() &&
                verificarColisao(player2, p))
            {
                player2->tomarDano(p->getDano());
                p->desativar();
            }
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

void Gerenciador_Colisoes::tratarColisoesJogsInimgs(
    Jogador* jogador)
{
    if (jogador == nullptr || !jogador->estaVivo())
        return;

    for (Inimigo* inimigo : LIs)
    {
        if (inimigo == nullptr || !inimigo->estaVivo())
            continue;

        if (verificarColisao(jogador, inimigo))
            jogador->colidir(inimigo);
    }
}

void Gerenciador_Colisoes::executar()
{
    tratarAtaquesJogadores();

    tratarColisoesJogsInimgs(player1);

    if (doisJogadores)
        tratarColisoesJogsInimgs(player2);

    tratarColisoesJogsObstacs(player1);

    if (doisJogadores)
        tratarColisoesJogsObstacs(player2);

    tratarColisoesJogsParedes(player1);

    if (doisJogadores)
        tratarColisoesJogsParedes(player2);

    tratarColisoesInimgsObstacs();

    for (auto it = LPs.begin(); it != LPs.end();)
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

void Gerenciador_Colisoes::salvarProjeteis(
    std::ostream& arquivo) const
{
    arquivo << "PROJETEIS\n";

    for (Projetil* projetil : LPs)
    {
        if (projetil != nullptr)
            projetil->salvarEstado(arquivo);
    }

    arquivo << "FIM_PROJETEIS\n";
}

bool Gerenciador_Colisoes::carregarProjeteis(
    std::istream& arquivo)
{
    std::string marcador;

    if (!(arquivo >> marcador) || marcador != "PROJETEIS")
        return false;

    std::set<Projetil*> novosProjeteis;

    while (arquivo >> marcador)
    {
        if (marcador == "FIM_PROJETEIS")
        {
            for (Projetil* p : LPs)
                delete p;

            LPs.clear();
            LPs.swap(novosProjeteis);

            return true;
        }

        if (marcador != "PROJETIL")
        {
            for (Projetil* p : novosProjeteis)
                delete p;

            return false;
        }

        float x, y, vx, vy;
        int dano;
        bool ativo;

        if (!(arquivo >> x >> y >> vx >> vy >> dano >> ativo))
        {
            for (Projetil* p : novosProjeteis)
                delete p;

            return false;
        }

        Projetil* projetil = new Projetil(x, y, 0.f, 0.f);

        projetil->carregarEstado(
            x, y, vx, vy, dano, ativo
        );

        novosProjeteis.insert(projetil);
    }

    for (Projetil* p : novosProjeteis)
        delete p;

    return false;
}

void Gerenciador_Colisoes::tratarAtaquesJogadores()
{
    Jogador* jogadores[2] = { player1, player2 };

    int quantidade = doisJogadores ? 2 : 1;

    for (int i = 0; i < quantidade; i++)
    {
        Jogador* jogador = jogadores[i];

        if (jogador == nullptr || !jogador->estaVivo())
            continue;

        if (!jogador->consumirAtaque())
            continue;

        sf::FloatRect areaAtaque = jogador->getAreaAtaque();

        for (Inimigo* inimigo : LIs)
        {
            if (inimigo == nullptr || !inimigo->estaVivo())
                continue;

            if (!areaAtaque.intersects(inimigo->getLados()))
                continue;

            inimigo->tomarDano(1);

            if (!inimigo->estaVivo())
                jogador->adicionarPontos(inimigo->getPontos());
        }
    }
}

bool Gerenciador_Colisoes::todosInimigosDerrotados() const
{
    for (Inimigo* inimigo : LIs)
    {
        if (inimigo != nullptr && inimigo->estaVivo())
            return false;
    }

    return true;
}
