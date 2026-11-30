
#pragma once

#include "GerenciadorGrafico.h"
#include "Jogador.h"
#include "Gerenciador_Colisoes.h"
#include "Menu.h"
#include "Grama.h"
#include "Fase1.h"
#include "Fase2.h"

#include <vector>

class Jogo
{
private:
    GerenciadorGrafico GG;

    Jogador jogador;
    Jogador jogador2;

    Gerenciador_Colisoes GC;
    Menu menu;

    bool menua;
    bool gameOver;
    bool doisJogadores;

    int faseAtual;
    Fase* fase;

    sf::Font fonteRanking;
    sf::Text textoGameOver;
    sf::Text textoPontuacao;

    int pontuacao;
    float tempoAcumulado;

    std::vector<int> ranking;

    void salvarJogo();
    bool carregarJogo(int faseSelecionada);
    void apagarSave();
    bool existeSave();

    void carregarRanking();
    void salvarRanking();
    void registrarPontuacao();

public:
    Jogo();
    ~Jogo();

    void executar();
    void iniciar(int fase, int numeroJogadores = 1);
    void menub();

    const std::vector<int>& getRanking() const;
};
