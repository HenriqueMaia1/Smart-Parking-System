#ifndef PAGAMENTO_HPP
#define PAGAMENTO_HPP

#include "TicketEstacionamento.hpp"
#include "Tarifa.hpp"

/**
 * @file Pagamento.hpp
 * @brief Gerencia o pagamento de uma permanência no estacionamento.
 *
 * Associa um ticket de estacionamento a uma tarifa e
 * calcula o valor a ser cobrado pelo tempo de permanência.
 */
class Pagamento {

private:
    TicketEstacionamento* ticket; ///< Ticket vinculado a este pagamento.
    Tarifa* tarifa;               ///< Tarifa aplicada ao tipo de veículo.
    double valorTotal = 0.0;      ///< Valor total calculado após o encerramento.
    bool pago = false;            ///< Indica se o pagamento já foi efetuado.

public:
    /**
     * @brief Constrói um objeto Pagamento.
     * @param ticket Ponteiro para o ticket de estacionamento associado.
     * @param tarifa Ponteiro para a tarifa a ser aplicada.
     */
    Pagamento(TicketEstacionamento* ticket, Tarifa* tarifa);

    /**
     * @brief Calcula e armazena o valor total do pagamento.
     *
     * Utiliza o tempo de permanência registrado no ticket e o
     * valor por hora da tarifa para obter o montante final.
     *
     * @return Valor total a ser pago (em reais).
     */
    double calcularValorTotal();

    /**
     * @brief Retorna o valor acumulado até o momento atual.
     *
     * Diferentemente de calcularValorTotal(), este método não
     * encerra a permanência; serve para consultas em tempo real.
     *
     * @return Valor parcial calculado com base no tempo corrente (em reais).
     */
    double valorAteAgora();

    /**
     * @brief Verifica se o pagamento já foi efetuado.
     * @return @c true se pago, @c false caso contrário.
     */
    bool isPago() const;
};

#endif