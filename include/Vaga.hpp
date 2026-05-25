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
     * @param _estado      Estado inicial da vaga.
     */
    Vaga(TipoVaga _tipo, TipoVeiculo _tipoVeiculo, EstadoVaga _estado);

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
     * @brief Define o estado da vaga.
     * @param novoEstado Novo estado a ser atribuído.
     */
    void setEstadoVaga(EstadoVaga novoEstado);

    /**
     * @brief Associa um veículo à vaga.
     * @param veiculoVaga Ponteiro para o veículo a ser alocado; passe @c nullptr para liberar.
     */
    void setVeiculo(const Veiculo* veiculoVaga);

    /**
     * @brief Tenta reservar a vaga.
     * @return @c true se a reserva foi bem-sucedida; @c false se a vaga não estava livre.
     */
    bool reservarVaga();

    /**
     * @brief Tenta liberar a vaga, tornando-a disponível novamente.
     * @return @c true se a liberação foi bem-sucedida; @c false se a vaga já estava livre.
     */
    bool liberarVaga();

    /**
     * @brief Atualiza diretamente o estado da vaga para o valor informado.
     * @param novoEstado Estado desejado.
     */
    void atualizarEstado(EstadoVaga novoEstado);
};

#endif