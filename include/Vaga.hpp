#ifndef VAGA_HPP
#define VAGA_HPP

#include <string>
#include "Tipos.hpp"

class Veiculo;

/**
 * @file Vaga.hpp
 * @brief Representa uma vaga individual do estacionamento.
 *
 * Controla o tipo, o estado (livre/ocupada/reservada) e
 * o veículo atualmente alocado à vaga.
 */
class Vaga {
private:
    TipoVaga tipo;        ///< Categoria da vaga (padrão, deficiente ou idoso).
    TipoVeiculo tipoVeiculo; ///< Tipo de veículo compatível com esta vaga.
    const Veiculo* veiculo;     ///< Ponteiro para o veículo que ocupa a vaga; @c nullptr se livre.
    EstadoVaga estado;    ///< Estado atual da vaga.

public:
    /**
     * @brief Constrói uma Vaga com tipo, tipo de veículo e estado iniciais.
     * @param _tipo        Categoria da vaga.
     * @param _tipoVeiculo Tipo de veículo compatível.
     */
    Vaga(TipoVaga _tipo, TipoVeiculo _tipoVeiculo, EstadoVaga _estado = EstadoVaga::LIVRE);

    /** @brief Retorna a categoria da vaga. */
    TipoVaga getTipoVaga() const;

    /** @brief Retorna o tipo de veículo compatível com esta vaga. */
    TipoVeiculo getTipoVeiculo() const;

    /** @brief Retorna o ponteiro para o veículo alocado; @c nullptr se a vaga estiver livre. */
    const Veiculo* getVeiculo() const;

    /** @brief Retorna o estado atual da vaga. */
    EstadoVaga getEstadoVaga() const;

    /**
     * @brief Verifica se há um veículo alocado na vaga.
     * @return @c true se a vaga estiver ocupada por algum veículo.
     */
    bool temVeiculo() const;

    /**
     * @brief Associa um veículo à vaga e muda seu estado para ocupada.
     * @param veiculoVaga Ponteiro para o veículo a ser alocado.
     * @throw std::invalid_argument se o ponteiro for nulo.
     * @throw std::logic_error se a vaga já estiver ocupada.
     */
    void setVeiculo(const Veiculo* veiculoVaga);

    /**
     * @brief Tenta reservar a vaga.
     * @throw std::logic_error se a vaga não estiver livre.
     */
    void reservarVaga();

    /**
     * @brief Tenta liberar a vaga, tornando-a disponível novamente.
     * @throw std::logic_error se a vaga já estiver livre.
     */
    void liberarVaga();

};

#endif