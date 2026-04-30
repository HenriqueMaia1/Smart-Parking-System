#ifndef TICKET_ESTACIONAMENTO_H
#define TICKET_ESTACIONAMENTO_H

#include <string>
#include <Veiculo.h>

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
        std::string getHorarioEntrada();
        std::string getHorarioSaida;
        bool isAtivo();
        Veiculo* getVeiculo();
        Vaga* getVaga();

        void encerrarPermanencia();
        long calcularTempoPermanencia(); //Em Segundos
};

#endif