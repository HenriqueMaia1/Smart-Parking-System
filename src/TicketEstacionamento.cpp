#include "TicketEstacionamento.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>


// ------------- FUNCOES AUXILIARES -------------

//retorna o horario atual formatado como string

static std::string horarioAtual() {
    auto agora = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(agora);
    std::tm* tempoLocal = std::localtime(&t);

    std::ostringstream horarioFormatado;
    horarioFormatado << std::put_time(tempoLocal, "%Y-%m-%d %H:%M:%S"); //ex: 2026-05-28 12:12:12

    return horarioFormatado.str();
}

//converte o tempo formatado em time_t

static std::time_t stringParaTime(const std::string& horario) {
   
    std::tm time = {};                       
    
    std::istringstream iss(horario);
    
    iss >> std::get_time(&time, "%Y-%m-%d %H:%M:%S");
    
    time.tm_isdst = -1; // horario de verao
    
    return std::mktime(&time);
}

TicketEstacionamento::TicketEstacionamento(Veiculo* veiculo, Vaga* vaga) {

    this->horarioEntrada = horarioAtual();
    this->horarioSaida = "";
    this->ativo = true;
    this->veiculo = veiculo;
    this->vaga = vaga;
}

std::string TicketEstacionamento::getHorarioEntrada() const {

    return this->horarioEntrada;
}

std::string TicketEstacionamento::getHorarioSaida() const {

    return this->horarioSaida;
}

bool TicketEstacionamento::isAtivo() const {

    return this->ativo;
}

Veiculo* TicketEstacionamento::getVeiculo() const {

    return this->veiculo;
}

Vaga* TicketEstacionamento::getVaga() const {

    return this->vaga;
}

void TicketEstacionamento::encerrarPermanencia() {

    

    this->horarioSaida = horarioAtual();

    this->ativo = false;
}

long TicketEstacionamento::calcularTempoPermanencia() const {

    std::time_t entrada = stringParaTime(horarioEntrada);

    if (ativo == false) {
        
        std::time_t saida = stringParaTime(horarioSaida);

        double segundos = std::difftime(saida, entrada);

        return static_cast<long> (segundos);
    }
    
    // retorna o tempo ate o momento da consulta

    else {

        std::time_t agora = stringParaTime(horarioAtual());

        double segundos = std::difftime(agora, entrada);

        return static_cast<long> (segundos);
    }
}