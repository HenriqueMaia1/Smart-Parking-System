#ifndef VEICULO_HPP
#define VEICULO_HPP

#include <string>
#include <iostream>
#include "Tipos.hpp"

/**
 * @file Veiculo.hpp
 * @brief Representa um veículo que utiliza o estacionamento.
 *
 * Armazena os dados de identificação do veículo
 */
class Veiculo {
private:
    std::string placa;           ///< Placa de identificação do veículo.
    std::string modelo;          ///< Modelo do veículo (ex.: "Civic", "CG 160").
    TipoVeiculo tipoVeiculo;     ///< Categoria do veículo (CARRO, MOTO ou CAMINHAO).
    TipoVaga tipoVaga;           ///< Tipo de vaga ao qual o veículo tem direito.

public:
    /**
     * @brief Constrói um Veiculo com seus dados de identificação.
     * @param placa       Placa do veículo.
     * @param modelo      Modelo do veículo.
     * @param tipoVeiculo Tipo do veículo.
     * @param tipoVaga    Tipo de vaga ao qual o veículo tem direito.
     */
    Veiculo(const std::string& placa,
            const std::string& modelo,
            TipoVeiculo tipoVeiculo,
            TipoVaga tipoVaga);

    /** @brief Retorna a placa do veículo. */
    std::string getPlaca() const;

    /** @brief Retorna o modelo do veículo. */
    std::string getModelo() const;

    /** @brief Retorna o tipo do veículo. */
    TipoVeiculo getTipoVeiculo() const;

    /** @brief Retorna o tipo de vaga ao qual o veículo tem direito. */
    TipoVaga getTipoVaga() const;

    /**
     * @brief Exibe os dados do veículo na saída padrão.
     *
     * Imprime placa, modelo, tipo e estado atual.
     */
    void exibirDados() const;

    /**
     * @brief Verifica se a placa fornecida corresponde à deste veículo.
     * @param placaConsulta Placa a ser comparada.
     * @return @c true se as placas forem iguais (case-sensitive).
     */
    bool placaCorresponde(const std::string& placaConsulta) const;
};

#endif