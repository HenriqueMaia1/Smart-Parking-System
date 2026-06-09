#include "TicketEstacionamento.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>


// ------------- FUNCOES AUXILIARES -------------

//retorna o horario atual formatado como string

static std::string horarioAtual() {
    
    auto agora = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(agora);
    std::tm* tempoLocal = std::localtime(&t);

    if (tempoLocal == nullptr) {
        throw std::runtime_error("horarioAtual: falha ao obter o horario local.");
    }

    std::ostringstream horarioFormatado;
    horarioFormatado << std::put_time(tempoLocal, "%Y-%m-%d %H:%M:%S"); //ex: 2026-05-28 12:12:12

    return horarioFormatado.str();
}

//converte o tempo formatado em time_t

static std::time_t stringParaTime(const std::string& horario) {
   
    std::tm time = {};                       
    
    std::istringstream iss(horario);
    
    iss >> std::get_time(&time, "%Y-%m-%d %H:%M:%S");

    if (iss.fail()) {
        
        throw std::invalid_argument("stringParaTime: formato invalido: " + horario);
    }
    
    time.tm_isdst = -1; // horario de verao

    std::time_t resultado = std::mktime(&time);
    
    if (resultado == -1) {
        
        throw std::runtime_error("stringParaTime: nao foi possivel converter: " + horario);
    }

    return resultado;
}

TicketEstacionamento::TicketEstacionamento(Veiculo* veiculo, Vaga* vaga) {

    if (veiculo == nullptr) {
        
        throw std::invalid_argument("TicketEstacionamento: veiculo nulo.");
    }
    
    if (vaga == nullptr) {
        
        throw std::invalid_argument("TicketEstacionamento: vaga nula.");
    }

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

    if (this->ativo == false) {
        throw std::logic_error("encerrarPermanencia: ticket ja encerrado.");
    }

    this->horarioSaida = horarioAtual();

    this->ativo = false;
}

long TicketEstacionamento::calcularTempoPermanencia() const {

    std::time_t entrada = stringParaTime(horarioEntrada);

    if (ativo == false) {
        
        std::time_t saida = stringParaTime(horarioSaida);

        double segundos = std::difftime(saida, entrada);

        if (segundos < 0) {
            
            throw std::logic_error("calcularTempoPermanencia: saida anterior a entrada.");
        }

        return static_cast<long> (segundos);
    }
    
    // retorna o tempo ate o momento da consulta

    else {

        std::time_t agora = stringParaTime(horarioAtual());

        double segundos = std::difftime(agora, entrada);

        return static_cast<long> (segundos);
    }
}