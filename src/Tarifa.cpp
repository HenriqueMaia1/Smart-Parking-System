#include "Tarifa.hpp"

Tarifa::Tarifa(TipoVeiculo tipoVeiculo, double valorPorHora) {

    this->tipoVeiculo = tipoVeiculo;
    this->valorPorHora = valorPorHora;
}

TipoVeiculo Tarifa::getTipoVeiculo() const {

    return this->tipoVeiculo;
}

void Tarifa::alterarTarifa(double novoValor) {

    if (novoValor < 0) return;

    this->valorPorHora = novoValor;
}

double Tarifa::getValorPorHora() const {

    return this->valorPorHora;
}