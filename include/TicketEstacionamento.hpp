#ifndef TICKET_ESTACIONAMENTO_HPP
#define TICKET_ESTACIONAMENTO_HPP

#include <string>

class Veiculo;
class Vaga;

/**
 * @file TicketEstacionamento.hpp
 * @brief Representa o ticket emitido na entrada de um veículo no estacionamento.
 *
 * Registra os horários de entrada e saída, o veículo e a vaga associados,
 * e oferece utilitários para calcular o tempo de permanência.
 */
class TicketEstacionamento {
private:
    std::string horarioEntrada; ///< Horário de entrada no formato ISO 8601.
    std::string horarioSaida;   ///< Horário de saída; vazio enquanto o ticket estiver ativo.
    bool ativo;                 ///< @c true enquanto o veículo ainda estiver no estacionamento.
    Veiculo* veiculo;           ///< Veículo ao qual este ticket pertence.
    Vaga* vaga;                 ///< Vaga ocupada pelo veículo.

public:
    /**
     * @brief Constrói um ticket de estacionamento na entrada do veículo.
     * @param horarioEntrada String com o horário de entrada.
     * @param veiculo        Ponteiro para o veículo que está entrando.
     * @param vaga           Ponteiro para a vaga alocada ao veículo.
     */
    TicketEstacionamento(std::string horarioEntrada, Veiculo* veiculo, Vaga* vaga);

    /** @brief Retorna o horário de entrada registrado no ticket. */
    std::string getHorarioEntrada() const;

    /** @brief Retorna o horário de saída; string vazia se o ticket ainda estiver ativo. */
    std::string getHorarioSaida() const;

    /** @brief Retorna @c true se o veículo ainda está no estacionamento. */
    bool isAtivo() const;

    /** @brief Retorna o ponteiro para o veículo associado ao ticket. */
    Veiculo* getVeiculo() const;

    /** @brief Retorna o ponteiro para a vaga associada ao ticket. */
    Vaga* getVaga() const;

    /**
     * @brief Encerra a permanência do veículo, registrando o horário de saída.
     *
     * Define @c horarioSaida com o instante atual e marca o ticket como inativo.
     */
    void encerrarPermanencia();

    /**
     * @brief Calcula o tempo total de permanência em segundos.
     *
     * Se o ticket ainda estiver ativo, calcula o tempo até o momento atual.
     *
     * @return Tempo de permanência em segundos.
     */
    long calcularTempoPermanencia() const;
};

#endif