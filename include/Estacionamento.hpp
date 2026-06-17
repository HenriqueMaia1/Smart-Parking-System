#ifndef ESTACIONAMENTO_HPP
#define ESTACIONAMENTO_HPP

#include "Vaga.hpp"
#include "Tarifa.hpp"
#include "Veiculo.hpp"

class Relatorio;

#include <vector>

/**
 * @file Estacionamento.hpp
 * @brief Declaração da classe Estacionamento.
 * @authors Andre Godoy, Felipe Atique, Henrique Bahia, Henrique Maia, Rafael Costa
 */

/**
 * @class Estacionamento
 * @brief Representa o estacionamento e gerencia suas vagas e tarifas.
 *
 * Armazena as configurações gerais do estacionamento, como número de vagas,
 * pisos e tolerância, além de controlar a ocupação das vagas e fornecer
 * dados para relatórios.
 */
class Estacionamento
{

private:
    int totalVagas;        ///< Número total de vagas do estacionamento.
    int pisos;             ///< Número de pisos do estacionamento.
    int toleranciaMinutos; ///< Tempo de tolerância em minutos sem cobrança.
    int vagasDeficiente;   ///< Número de vagas reservadas para deficientes.
    int vagasPadrao;       ///< Número de vagas padrão.
    int vagasIdoso;        ///< Número de vagas reservadas para idosos.

    std::vector<Vaga> vagas;       ///< Lista de vagas do estacionamento.
    std::vector<Tarifa> tarifas;   ///< Lista de tarifas por tipo de veículo.

public:
    /**
     * @brief Constrói um estacionamento com as configurações fornecidas.
     * @param vagas Número total de vagas.
     * @param pisos Número de pisos.
     * @param toleranciaMinutos Tempo de tolerância em minutos.
     * @param vagasDeficiente Número de vagas para deficientes.
     * @param vagasPadrao Número de vagas padrão.
     * @param vagasIdoso Número de vagas para idosos.
     */
    Estacionamento(int vagas, int pisos, int toleranciaMinutos, int vagasDeficiente, int vagasPadrao, int vagasIdoso);

    /// @brief Destrutor padrão.
    ~Estacionamento() = default;

    /// @brief Retorna o número total de vagas.
    int getTotalVagas() const;

    /// @brief Retorna o número de pisos.
    int getPisos() const;

    /// @brief Retorna o tempo de tolerância em minutos.
    int getTolerancia() const;

    /// @brief Retorna o número de vagas para deficientes.
    int getVagasDeficiente() const;

    /// @brief Retorna o número de vagas padrão.
    int getVagasPadrao() const;

    /// @brief Retorna o número de vagas para idosos.
    int getVagasIdoso() const;

    /**
     * @brief Define o número total de vagas.
     * @param vagas Novo número de vagas.
     */
    void setTotalVagas(int vagas);

    /**
     * @brief Define o número de pisos.
     * @param pisos Novo número de pisos.
     */
    void setPisos(int pisos);

    /**
     * @brief Define o tempo de tolerância.
     * @param toleranciaMinutos Novo tempo de tolerância em minutos.
     */
    void setTolerancia(int toleranciaMinutos);

    /**
     * @brief SOLUÇÃO: Configura e valida a distribuição de vagas por categoria de uma só vez.
     * Substitui os antigos setters individuais para garantir a consistência com o total de vagas.
     * @param vagasDeficiente Nova quantidade de vagas para deficientes.
     * @param vagasPadrao Nova quantidade de vagas padrão.
     * @param vagasIdoso Nova quantidade de vagas para idosos.
     * @throws std::invalid_argument Se algum valor for negativo ou se a soma diferir do totalVagas atual.
     */
    void configurarVagasPorCategoria(int vagasDeficiente, int vagasPadrao, int vagasIdoso);

    /**
     * @brief Edita a distribuição de vagas e reconstrói o vetor de vagas.
     * Só pode ser usado com todas as vagas LIVRE.
     * @throws std::invalid_argument valores negativos, total<=0 ou soma != total.
     * @throws std::logic_error se houver vaga ocupada ou reservada.
     */
    void editarVagas(int total, int vagasDeficiente, int vagasPadrao, int vagasIdoso);

    /**
     * @brief Adiciona uma tarifa à lista de tarifas do estacionamento.
     * @param tarifa Tarifa a ser adicionada.
     */
    void adicionarTarifa(const Tarifa& tarifa);

    /**
     * @brief Retorna a lista completa de tarifas.
     * @return Referência constante para o vetor de tarifas.
     */
    const std::vector<Tarifa>& getListaTarifas() const;

    /**
     * @brief Retorna a tarifa correspondente a um tipo de veículo.
     * @param tipoVeiculo Código do tipo de veículo.
     * @return Referência constante para a tarifa encontrada.
     */
    const Tarifa& getTarifaPorTipo(int tipoVeiculo) const;

    /**
     * @brief Adiciona uma vaga à lista de vagas do estacionamento.
     * @param vaga Vaga a ser adicionada.
     */
    void adicionarVaga(const Vaga& vaga);

    /**
     * @brief Consulta o número de vagas livres.
     * @return Quantidade de vagas disponíveis.
     */
    int consultarVagasLivres() const;

    /**
     * @brief Consulta o número de vagas ocupadas.
     * @return Quantidade de vagas ocupadas.
     */
    int consultarVagasOcupadas() const;

    /**
     * @brief Retorna a lista completa de vagas.
     * @return Referência constante para o vetor de vagas.
     */
    const std::vector<Vaga>& getListaVagas() const;

    /**
     * @brief Retorna uma vaga pelo índice.
     * @param indice Índice da vaga na lista.
     * @return Referência constante para a vaga.
     */
    const Vaga& getVaga(int indice) const;

    /**
     * @brief Atualiza as configurações gerais do estacionamento.
     * @param novosPisos Novo número de pisos.
     * @param novaTolerancia Nova tolerância em minutos.
     */
    void atualizarCadastro(int novosPisos, int novaTolerancia);

    /**
     * @brief Fornece os dados do estacionamento para geração de relatório.
     * @param relatorio Objeto de relatório a ser preenchido.
     */
    void fornecerDadosRelatorio(Relatorio& relatorio);

    /**
     * @brief Ocupa uma vaga com um veículo.
     * @param indice Índice da vaga a ser ocupada.
     * @param veiculo Veículo a ser alocado na vaga.
     */
    void ocuparVaga(int indice, const Veiculo& veiculo);

    /**
     * @brief Libera uma vaga, tornando-a disponível novamente.
     * @param indice Índice da vaga a ser liberada.
     */
    void liberarVaga(int indice);
};

#endif // ESTACIONAMENTO_HPP