#ifndef RELATORIO_HPP
#define RELATORIO_HPP

#include <string>
#include <iostream>

#include "Estacionamento.hpp"
#include "Vaga.hpp"
#include "TicketEstacionamento.hpp"

class Relatorio {
private:
    Estacionamento* estacionamento;

public:
    // Construtor
    Relatorio(Estacionamento* estacionamento);

    // Exibe lista com todas as vagas
    void gerarListaDeVagas() const;

    // Exibe lista apenas com vagas vazias
    void gerarListaDeVagasVazias() const;

    // Calcula e exibe porcentagem de ocupação por tipo de veículo
    void calcularPorcentagemOcupacaoPorTipo() const;

    // Gera relatório administrativo completo
    void gerarRelatorioAdministrador() const;

    // Gera relatório simplificado para cliente
    void gerarRelatorioCliente() const;
};

#endif // RELATORIO_HPP