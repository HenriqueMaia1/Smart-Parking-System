#ifndef RELATORIO_HPP
#define RELATORIO_HPP

#include <string>
#include <iostream>

#include "Estacionamento.hpp"
#include "Vaga.hpp"
#include "TicketEstacionamento.hpp"

/**
 * @file Relatorio.hpp
 * @brief Geração de relatórios sobre o estado do estacionamento.
 *
 * Fornece visões administrativas e simplificadas (cliente) a respeito
 * das vagas, ocupação e tickets ativos do estacionamento.
 */
class Relatorio {
private:
    Estacionamento* estacionamento; ///< Estacionamento sobre o qual os relatórios são gerados.

public:
    /**
     * @brief Constrói um objeto Relatorio para o estacionamento informado.
     * @param estacionamento Ponteiro para o estacionamento a ser analisado.
     */
    Relatorio(Estacionamento* estacionamento);

    /**
     * @brief Exibe a lista completa de vagas, com seus estados e tipos.
     */
    void gerarListaDeVagas() const;

    /**
     * @brief Exibe apenas as vagas com estado @c LIVRE.
     */
    void gerarListaDeVagasVazias() const;

    /**
     * @brief Calcula e exibe a porcentagem de ocupação agrupada por tipo de veículo.
     *
     * Considera os tipos CARRO, MOTO e CAMINHAO separadamente.
     */
    void calcularPorcentagemOcupacaoPorTipo() const;

    /**
     * @brief Gera o relatório administrativo completo do estacionamento.
     *
     * Inclui lista de vagas, taxas de ocupação por tipo e
     * informações financeiras resumidas.
     */
    void gerarRelatorioAdministrador() const;

    /**
     * @brief Gera um relatório simplificado voltado ao cliente.
     *
     * Apresenta apenas as informações relevantes para o usuário do
     * estacionamento, como disponibilidade de vagas.
     */
    void gerarRelatorioCliente() const;
};

#endif // RELATORIO_HPP