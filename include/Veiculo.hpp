#ifndef VEICULO_HPP
#define VEICULO_HPP

#include <string>
#include <iostream>
#include "Vaga.hpp"
#include "TicketEstacionamento.hpp"


enum TipoVeiculo {
    CARRO,
    MOTO,
    CAMINHAO
};

class Veiculo {
private:
    std::string placa;
    std::string modelo;
    TipoVeiculo tipoVeiculo;
    TipoVaga tipoVaga;
    Vaga* vagaAtual;
    TicketEstacionamento* ticket;

public:
    // Construtor
    Veiculo(const std::string& placa,
            const std::string& modelo,
            TipoVeiculo tipoVeiculo,
            TipoVaga tipoVaga);

    // Getters
    std::string getPlaca() const;
    std::string getModelo() const;
    TipoVeiculo getTipoVeiculo() const;
    TipoVaga getTipoVaga() const;
    Vaga* getVagaAtual() const;
    TicketEstacionamento* getTicket() const;

    // Métodos principais
    void alocarVaga(Vaga* vaga);
    void liberarVaga();
    
    void associarTicket(TicketEstacionamento* ticket);
    // Associa um ticket de estacionamento ao veículo,
    // registrando sua entrada e permanência no estacionamento

    // Exibição e consulta
    void exibirDados() const;
    bool placaCorresponde(const std::string& placaConsulta) const;
};

#endif // VEICULO_HPP
