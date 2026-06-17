#ifndef TIPOS_HPP
#define TIPOS_HPP

/**
 * @file Tipos.hpp
 * @brief Definições de enumerações utilizadas em todo o sistema de estacionamento.
 */

/**
 * @brief Estado atual de uma vaga de estacionamento.
 */
enum class EstadoVaga {
    LIVRE,    ///< Vaga disponível para uso.
    OCUPADA,  ///< Vaga com veículo estacionado.
    RESERVADA ///< Vaga reservada e temporariamente indisponível.
};

/**
 * @brief Categoria especial de uma vaga de estacionamento.
 */
enum class TipoVaga {
    PADRAO,     ///< Vaga padrão sem restrição de uso.
    DEFICIENTE, ///< Vaga reservada para pessoas com deficiência.
    IDOSO       ///< Vaga reservada para idosos.
};

/**
 * @brief Tipo de veículo suportado pelo estacionamento.
 */
enum class TipoVeiculo {
    CARRO,    ///< Automóvel de passeio.
    MOTO,     ///< Motocicleta.
    CAMINHAO  ///< Veículo de grande porte.
};

#endif