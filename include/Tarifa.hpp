#ifndef TARIFA_HPP
#define TARIFA_HPP

#include "Veiculo.hpp"

/**
 * @file Tarifa.hpp
 * @brief Define a tarifa de cobrança por hora para um tipo de veículo.
 */
class Tarifa {

private:
    TipoVeiculo tipoVeiculo; ///< Tipo de veículo ao qual esta tarifa se aplica.
    double valorPorHora;     ///< Valor cobrado por hora de permanência (em reais).

public:
    /**
     * @brief Constrói uma Tarifa para um tipo de veículo com o valor por hora especificado.
     * @param tipoVeiculo Tipo de veículo (CARRO, MOTO ou CAMINHAO).
     * @param valorPorHora Valor por hora em reais.
     */
    Tarifa(TipoVeiculo tipoVeiculo, double valorPorHora);

    /**
     * @brief Retorna o tipo de veículo desta tarifa.
     * @return TipoVeiculo associado à tarifa.
     */
    TipoVeiculo getTipoVeiculo() const;

    /**
     * @brief Atualiza o valor por hora desta tarifa.
     * @param novoValor Novo valor por hora em reais.
     */
    void alterarTarifa(double novoValor);

    /**
     * @brief Retorna o valor por hora da tarifa.
     * @return Valor por hora em reais.
     */
    double getValorPorHora() const;
};

#endif
