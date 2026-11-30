#pragma once
#include "Inimigo.h"

class Jogador;
class Gerenciador_Colisoes;

class Inim_Medio : public Inimigo
{
private:
    float tempoDisparo;
    float intervaloDisparo;
    Gerenciador_Colisoes* GC;

    float velocidade;
    int direcao;

    void disparar();

public:
    Inim_Medio(Gerenciador_Colisoes* gerenciador);
    ~Inim_Medio();
    float getTempoDisparo() const { return tempoDisparo; }
    float getIntervaloDisparo() const { return intervaloDisparo; }
    float getVelocidade() const { return velocidade; }
    int getDirecao() const { return direcao; }

    void setEstadoMovimento(float tempo, float intervalo,
        float vel, int dir)
    {
        tempoDisparo = tempo;
        intervaloDisparo = intervalo;
        velocidade = vel;
        direcao = dir;
    }
    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();

    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
    void setPoint(float px, float py);
};