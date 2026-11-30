
#include "Jogo.h"

#include <string>
#include <fstream>
#include <cstdio>
#include <algorithm>

Jogo::Jogo()
    : GG(),
    jogador(false),
    jogador2(true),
    GC(&jogador, &jogador2),
    menu(this),
    menua(true),
    gameOver(false),
    doisJogadores(false),
    faseAtual(1),
    fase(nullptr),
    pontuacao(0),
    tempoAcumulado(0.f)
{
    Ente::setGG(&GG);

    // Permite que o gerenciador de colisões altere a pontuação.
    GC.setPontuacao(&pontuacao);

    fonteRanking.loadFromFile("C:/Windows/Fonts/arial.ttf");

    textoGameOver.setFont(fonteRanking);
    textoGameOver.setCharacterSize(50);
    textoGameOver.setFillColor(sf::Color::Red);
    textoGameOver.setPosition(550.f, 350.f);

    textoPontuacao.setFont(fonteRanking);
    textoPontuacao.setCharacterSize(30);
    textoPontuacao.setFillColor(sf::Color::White);
    textoPontuacao.setPosition(20.f, 60.f);
    carregarRanking();
}

Jogo::~Jogo()
{
    if (!menua && !gameOver)
        salvarJogo();

    GC.limpar();

    delete fase;
    fase = nullptr;
}

// --------------------------------------------------
// SAVE DA PARTIDA
// --------------------------------------------------

bool Jogo::existeSave()
{
    std::ifstream arquivo("save.txt");
    return arquivo.good();
}

void Jogo::salvarJogo()
{
    if (menua || gameOver || fase == nullptr)
        return;

    std::ofstream arquivo("save.txt");

    if (!arquivo.is_open())
        return;

    arquivo << "JOGO 1\n";

    arquivo << faseAtual << '\n';
    arquivo << pontuacao << '\n';
    arquivo << tempoAcumulado << '\n';
    arquivo << doisJogadores << '\n';

    jogador.salvarEstado(arquivo);
    jogador2.salvarEstado(arquivo);

    fase->salvarEstado(arquivo);

    GC.salvarProjeteis(arquivo);
}

bool Jogo::carregarJogo(int faseSelecionada)
{
    std::ifstream arquivo("save.txt");

    if (!arquivo.is_open())
        return false;

    std::string identificador;
    int versao;
    int faseSalva;
    int pontuacaoSalva;
    float tempoSalvo;
    bool doisJogadoresSalvo;

    if (!(arquivo >> identificador >> versao))
        return false;

    if (identificador != "JOGO" || versao != 1)
        return false;

    if (!(arquivo >> faseSalva
        >> pontuacaoSalva
        >> tempoSalvo
        >> doisJogadoresSalvo))
        return false;

    if (faseSalva != faseSelecionada)
        return false;

    if (faseSalva != 1 && faseSalva != 2)
        return false;

    GC.limpar();

    delete fase;
    fase = nullptr;

    faseAtual = faseSalva;
    pontuacao = pontuacaoSalva;
    tempoAcumulado = tempoSalvo;
    doisJogadores = doisJogadoresSalvo;

    GC.setDoisJogadores(doisJogadores);

    if (faseAtual == 1)
        fase = new Fase1(&GC, false);
    else
        fase = new Fase2(&GC, false);

    if (!jogador.carregarEstado(arquivo))
        return false;

    if (!jogador2.carregarEstado(arquivo))
        return false;

    if (!fase->carregarEstado(arquivo))
        return false;

    if (!GC.carregarProjeteis(arquivo))
        return false;

    gameOver = false;
    menua = false;

    return true;
}

void Jogo::apagarSave()
{
    std::remove("save.txt");
}

// --------------------------------------------------
// RANKING
// --------------------------------------------------

void Jogo::carregarRanking()
{
    ranking.clear();

    std::ifstream arquivo("ranking.txt");

    if (!arquivo.is_open())
        return;

    int valor;

    while (arquivo >> valor)
        ranking.push_back(valor);

    std::sort(ranking.begin(), ranking.end(),
        [](int a, int b)
        {
            return a > b;
        });

    if (ranking.size() > 10)
        ranking.resize(10);
}

void Jogo::salvarRanking()
{
    std::ofstream arquivo("ranking.txt");

    if (!arquivo.is_open())
        return;

    for (int valor : ranking)
        arquivo << valor << '\n';
}

void Jogo::registrarPontuacao()
{
    ranking.push_back(pontuacao);

    std::sort(ranking.begin(), ranking.end(),
        [](int a, int b)
        {
            return a > b;
        });

    if (ranking.size() > 10)
        ranking.resize(10);

    salvarRanking();
}

const std::vector<int>& Jogo::getRanking() const
{
    return ranking;
}

// --------------------------------------------------
// INICIAR PARTIDA
// --------------------------------------------------

void Jogo::iniciar(int faseSelecionada, int numeroJogadores)
{
    if (existeSave() && carregarJogo(faseSelecionada))
        return;

    GC.limpar();

    delete fase;
    fase = nullptr;

    faseAtual = faseSelecionada;
    doisJogadores = (numeroJogadores == 2);

    GC.setDoisJogadores(doisJogadores);

    jogador.reiniciar();
    jogador2.reiniciar();

    if (faseAtual == 1)
        fase = new Fase1(&GC);
    else if (faseAtual == 2)
        fase = new Fase2(&GC);
    else
        return;

    pontuacao = 0;
    tempoAcumulado = 0.f;

    gameOver = false;
    menua = false;

    apagarSave();
}

// --------------------------------------------------
// MENU
// --------------------------------------------------

void Jogo::menub()
{
    salvarJogo();

    GC.limpar();

    delete fase;
    fase = nullptr;

    gameOver = false;
    menua = true;
}

// --------------------------------------------------
// EXECUÇÃO
// --------------------------------------------------

void Jogo::executar()
{
    sf::Clock relogio;

    while (GG.getWindow()->isOpen())
    {
        if (menua)
        {
            menu.executar();
            relogio.restart();
        }
        else if (gameOver)
        {
            sf::Event event;

            while (GG.getWindow()->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    GG.getWindow()->close();

                if (event.type == sf::Event::KeyPressed)
                {
                    if (event.key.code == sf::Keyboard::Enter ||
                        event.key.code == sf::Keyboard::Escape)
                    {
                        menub();
                    }
                }
            }

            if (menua)
                continue;

            GG.getWindow()->clear(sf::Color::Black);

            textoGameOver.setString(
                "GAME OVER\n\nPontuacao: " +
                std::to_string(pontuacao) +
                "\n\nENTER ou ESC - Menu"
            );

            GG.getWindow()->draw(textoGameOver);
            GG.getWindow()->display();
        }
        else
        {
            sf::Event event;

            while (GG.getWindow()->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                {
                    salvarJogo();
                    GG.getWindow()->close();
                }

                if (event.type == sf::Event::KeyPressed &&
                    event.key.code == sf::Keyboard::Escape)
                {
                    menub();
                }
            }

            if (menua)
                continue;

            float deltaTime = relogio.restart().asSeconds();

            bool jogadorVivo = jogador.estaVivo();

            bool jogador2Vivo =
                doisJogadores && jogador2.estaVivo();

            // Pontuação por tempo de sobrevivência.
            if (jogadorVivo || jogador2Vivo)
            {
                tempoAcumulado += deltaTime;

                while (tempoAcumulado >= 1.f)
                {
                    pontuacao++;
                    tempoAcumulado -= 1.f;
                }
            }

            jogador.executar();

            if (doisJogadores)
                jogador2.executar();

            // GAME OVER

            if (!jogador.estaVivo() &&
                (!doisJogadores || !jogador2.estaVivo()))
            {
                registrarPontuacao();

                apagarSave();

                gameOver = true;
                continue;
            }

            // DESENHO DA PARTIDA

            GG.getWindow()->clear(sf::Color::Black);

            if (jogador.estaVivo())
                jogador.desenhar();

            if (doisJogadores && jogador2.estaVivo())
                jogador2.desenhar();

            if (fase != nullptr)
                fase->executar();

            // VERIFICA SE TODOS OS INIMIGOS FORAM DERROTADOS
            if (GC.todosInimigosDerrotados())
            {
                apagarSave();

                GC.limpar();

                delete fase;
                fase = nullptr;

                gameOver = false;
                menua = true;

                continue;
            }

            // Atualiza e desenha a pontuação por cima da partida.
            textoPontuacao.setString(
                "Pontuacao: " + std::to_string(pontuacao)
            );

            GG.getWindow()->draw(textoPontuacao);

            GG.getWindow()->display();
        }
    }
}
