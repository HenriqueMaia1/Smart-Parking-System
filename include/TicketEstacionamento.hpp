#ifndef TICKET_ESTACIONAMENTO_HPP
#define TICKET_ESTACIONAMENTO_HPP

#include <string>

class Veiculo;
class Vaga;

class TicketEstacionamento {
    private:
        std::string horarioEntrada;
        std::string horarioSaida;
        bool ativo;
        Veiculo* veiculo;
        Vaga* vaga;

    public:
        //Construtor
        TicketEstacionamento(std::string horarioEntrada, Veiculo* veiculo, Vaga* vaga);

        //Getters
        std::string getHorarioEntrada() const;
        std::string getHorarioSaida() const;
        bool isAtivo() const;
        Veiculo* getVeiculo() const;
        Vaga* getVaga() const;

        void encerrarPermanencia();
        long calcularTempoPermanencia() const; //Em Segundos
};

#endif