
#include "Fase1.h"
#include "Inim_Facil.h"
#include "Inim_Medio.h"
#include "Grama.h"
#include "AreiaMovedica.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>
#include <vector>

Fase1::Fase1(Gerenciador_Colisoes* gerenciador, bool gerarCenario)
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

    if (gerarCenario)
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
    Grama* chao = new Grama(0.f, 1030.f, 1920.f, 50.f);
    incluirObstaculo(chao);

    std::vector<sf::Vector2f> posicoes =
    {
        {100.f, 850.f},
        {450.f, 700.f},
        {800.f, 850.f},
        {1150.f, 700.f},
        {1500.f, 850.f},
        {250.f, 500.f},
        {700.f, 500.f},
        {1200.f, 500.f},
        {1650.f, 650.f},
        {950.f, 300.f}
    };

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(posicoes.begin(), posicoes.end(), gen);

    int quantidade = 3 + rand() % 5;

    std::vector<sf::Vector2f> selecionadas;

    for (const sf::Vector2f& posicao : posicoes)
    {
        if (selecionadas.size() >= quantidade)
            break;

        // Mantém pelo menos 100 pixels até o chão.
        if (posicao.y + 50.f > 930.f)
            continue;

        bool posicaoValida = true;

        for (const sf::Vector2f& existente : selecionadas)
        {
            // Verifica sobreposição horizontal.
            bool sobrepoeHorizontal =
                posicao.x < existente.x + 300.f &&
                posicao.x + 300.f > existente.x;

            // Verifica se existe espaço vertical suficiente.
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

void Fase1::criarObstMedios()
{
    std::vector<sf::Vector2f> posicoes =
    {
        {100.f, 950.f},
        {400.f, 900.f},
        {700.f, 850.f},
        {1100.f, 950.f},
        {1500.f, 900.f},
        {250.f, 400.f},
        {800.f, 650.f},
        {1300.f, 500.f}
    };

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(posicoes.begin(), posicoes.end(), gen);

    int quantidade = 3 + rand() % 3;

    for (int i = 0; i < quantidade; i++)
    {
        AreiaMovedica* areia =
            new AreiaMovedica(300.f, posicoes[i].x, posicoes[i].y);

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
    