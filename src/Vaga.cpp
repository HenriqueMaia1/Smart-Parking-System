#include "Vaga.hpp"
#include <stdexcept>

Vaga::Vaga(TipoVaga _tipo, TipoVeiculo _tipoVeiculo, EstadoVaga _estado):
tipo(_tipo), tipoVeiculo(_tipoVeiculo), estado(_estado), veiculo(nullptr){}

TipoVaga Vaga::getTipoVaga() const{
    return this->tipo;
}

TipoVeiculo Vaga::getTipoVeiculo() const{
    return this->tipoVeiculo;
}

const Veiculo* Vaga::getVeiculo() const{
    return this->veiculo;
}

EstadoVaga Vaga::getEstadoVaga() const{
    return this->estado;
}

bool Vaga::temVeiculo() const{
    if(this->veiculo == nullptr){
        return false;
    }
    return true;
}

void Vaga::setVeiculo(const Veiculo* veiculoVaga){
    if(veiculoVaga == nullptr){
        throw std::invalid_argument("Erro: Uma vaga não pode ser associada a um veiculo nulo");
    }
    if (this->estado == EstadoVaga::OCUPADA){
        throw std::logic_error("Erro: Vaga já está ocupada");
    }
    this->veiculo = veiculoVaga;
    this->estado = EstadoVaga::OCUPADA;
}

void Vaga::reservarVaga(){
    if(this->estado != EstadoVaga::LIVRE) {
        throw std::logic_error("Erro: Vaga já está ocupada");
    }
    this->estado = EstadoVaga::RESERVADA;
}

void Vaga::liberarVaga(){
    if(this->estado== EstadoVaga::LIVRE){
        throw std::logic_error("Erro: Vaga já está livre");
    }
    this->estado = EstadoVaga::LIVRE;
    this->veiculo = nullptr;
}