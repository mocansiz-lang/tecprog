
#pragma once
#include "Personagem.h"
#include <SFML/Graphics.hpp>
#include <iostream>

class Jogador : public Personagem
{
private:
    sf::CircleShape circulo;

    float velocidade;
    float velocidadeY;
    float gravidade;
    float forcaPulo;

    bool noChao;
    bool espacoAnterior;
    bool segundoJogador;

    bool olhandoDireita;
    bool ataqueAnterior;
    bool ataqueSolicitado;

public:
    Jogador(bool jogador2 = false);

    void mover();
    void executar();
    void salvar();
    void reiniciar();

    void salvarEstado(std::ostream& arquivo) const;
    bool carregarEstado(std::istream& arquivo);

    bool consumirAtaque()
    {
        if (ataqueSolicitado)
        {
            ataqueSolicitado = false;
            return true;
        }

        return false;
    }

    bool getOlhandoDireita() const
    {
        return olhandoDireita;
    }

    void setVelocidade(float v) { velocidade = v; }
    float getVelocidade() const { return velocidade; }

    void setVelocidadeY(float v) { velocidadeY = v; }
    float getVelocidadeY() const { return velocidadeY; }

    bool getNoChao() const { return noChao; }
    void setNoChao(bool estado) { noChao = estado; }

    void setPoint(float x, float y)
    {
        circulo.setPosition(x, y);
    }

    void aterrissar(float y);

    sf::FloatRect getLados()
    {
        return circulo.getGlobalBounds();
    }

    sf::CircleShape& getCirculo() { return circulo; }
};
