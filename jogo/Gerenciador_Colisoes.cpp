#include "Gerenciador_Colisoes.h"
#include "AreiaMovedica.h"
#include "Espinho.h"

#include "Inim_Facil.h"
#include "Inim_Medio.h"
#include "Inim_Dificil.h"

#include <cmath>
#include <string>
#include <fstream>
#include <iostream>

Gerenciador_Colisoes::Gerenciador_Colisoes(
    Jogador* p1, Jogador* p2)
    : player1(p1),
    player2(p2),
    doisJogadores(false),
    pontuacao(nullptr)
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

        if (dynamic_cast<Espinho*>(obstaculo) != nullptr)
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
    sf::Vector2f pos = jogador->getCirculo().getPosition();

    if (lado.left < 0.f)
        pos.x -= lado.left;

    if (lado.left + lado.width > W_LARGURA)
        pos.x -= lado.left + lado.width - W_LARGURA;

    if (lado.top < 0.f)
        pos.y -= lado.top;

    if (lado.top + lado.height > W_ALTURA)
        pos.y -= lado.top + lado.height - W_ALTURA;

    jogador->getCirculo().setPosition(pos);
}

void Gerenciador_Colisoes::tratarColisoesJogsObstacs(
    Jogador* jogador)
{
    if (jogador == nullptr || !jogador->estaVivo())
        return;

    bool naAreia = false;

    jogador->setNoChao(false);

    for (Obstaculo* obstaculo : LOs)
    {
        if (obstaculo == nullptr)
            continue;

        sf::FloatRect ladoJogador = jogador->getLados();
        sf::FloatRect plataforma = obstaculo->getLados();

        if (dynamic_cast<Espinho*>(obstaculo) != nullptr)
        {
            if (ladoJogador.intersects(plataforma))
                obstaculo->obstaculizar(jogador);

            continue;
        }

        float inferiorAtual = ladoJogador.top + ladoJogador.height;
        float superiorAtual = ladoJogador.top;

        float inferiorAnterior =
            inferiorAtual - jogador->getVelocidadeY();

        float superiorAnterior =
            superiorAtual - jogador->getVelocidadeY();

        bool colisaoHorizontal =
            ladoJogador.left + ladoJogador.width > plataforma.left &&
            ladoJogador.left < plataforma.left + plataforma.width;

        if (!colisaoHorizontal)
            continue;

        if (jogador->getVelocidadeY() >= 0.f &&
            inferiorAtual >= plataforma.top &&
            ladoJogador.top < plataforma.top &&
            (inferiorAnterior <= plataforma.top ||
                inferiorAtual - plataforma.top <= jogador->getVelocidadeY()))
        {
            jogador->aterrissar(
                plataforma.top - ladoJogador.height
            );

            if (dynamic_cast<AreiaMovedica*>(obstaculo) != nullptr)
                naAreia = true;
        }
        else if (jogador->getVelocidadeY() < 0.f &&
            superiorAnterior >= plataforma.top + plataforma.height &&
            superiorAtual <= plataforma.top + plataforma.height)
        {
            jogador->setPoint(
                jogador->getCirculo().getPosition().x,
                plataforma.top + plataforma.height
            );

            jogador->setVelocidadeY(0.f);
        }
    }

    if (naAreia)
        jogador->setVelocidade(1.f);
    else
        jogador->setVelocidade(5.f);
}

void Gerenciador_Colisoes::tratarColisoesInimgsObstacs()
{
    for (Inimigo* inimigo : LIs)
    {
        if (inimigo == nullptr || !inimigo->estaVivo())
            continue;

        for (Obstaculo* obstaculo : LOs)
        {
            if (obstaculo == nullptr)
                continue;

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
        {
            inimigo->danificar(jogador);

            sf::Vector2f pos = jogador->getCirculo().getPosition();
            sf::FloatRect inim = inimigo->getLados();

            if (pos.x < inim.left)
                pos.x -= 20.f;
            else
                pos.x += 20.f;

            jogador->getCirculo().setPosition(pos);
        }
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

    std::list<Projetil*> novosProjeteis;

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

        novosProjeteis.push_back(projetil);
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

        sf::FloatRect corpo = jogador->getLados();

        const float alcance = 100.f;
        const float alturaAtaque = 100.f;

        sf::FloatRect areaAtaque;

        areaAtaque.top = corpo.top - 15.f;
        areaAtaque.width = alcance;
        areaAtaque.height = alturaAtaque;

        if (jogador->getOlhandoDireita())
            areaAtaque.left = corpo.left + corpo.width;
        else
            areaAtaque.left = corpo.left - alcance;

        for (Inimigo* inimigo : LIs)
        {
            if (inimigo == nullptr || !inimigo->estaVivo())
                continue;

            if (!areaAtaque.intersects(inimigo->getLados()))
                continue;

            int vidasAntes = inimigo->getNumVidas();

            inimigo->tomarDano(1);

            // Só pontua quando o inimigo morre.
            if (vidasAntes > 0 && !inimigo->estaVivo())
            {
                int pontos = 0;

                if (dynamic_cast<Inim_Facil*>(inimigo) != nullptr)
                    pontos = 10;
                else if (dynamic_cast<Inim_Medio*>(inimigo) != nullptr)
                    pontos = 50;
                else if (dynamic_cast<Inim_Dificil*>(inimigo) != nullptr)
                    pontos = 100;

                if (pontuacao != nullptr)
                    *pontuacao += pontos;
            }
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