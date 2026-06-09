#include "Tarifa.hpp"

#include <stdexcept>

Tarifa::Tarifa(TipoVeiculo tipoVeiculo, double valorPorHora) {

    if (valorPorHora < 0) {
        
        throw std::invalid_argument("Tarifa: valor por hora nao pode ser negativo.");
    }

    this->tipoVeiculo = tipoVeiculo;
    this->valorPorHora = valorPorHora;
}

TipoVeiculo Tarifa::getTipoVeiculo() const {

    return this->tipoVeiculo;
}

void Tarifa::alterarTarifa(double novoValor) {

    if (novoValor < 0) {
        
        throw std::invalid_argument("alterarTarifa: novo valor nao pode ser negativo.");
    }

    this->valorPorHora = novoValor;
}

double Tarifa::getValorPorHora() const {

    return this->valorPorHora;
}