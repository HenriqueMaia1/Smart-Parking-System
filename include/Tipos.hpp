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

/**
 * @brief Retorna o nome do tipo de veículo.
 * @param tipo Tipo de veículo.
 * @return Texto correspondente ("Carro", "Moto", "Caminhao") ou "desconhecido".
 */

 std::string nomeTipoVeiculo(TipoVeiculo tipo);

/**
 * @brief Retorna o nome de um tipo de vaga.
 * @param tipo Tipo de vaga.
 * @return Texto correspondente ("Padrao", "deficiente", "idoso") ou "desconhecido".
 */

 std::string nomeTipoVaga(TipoVaga tipo);


#endif