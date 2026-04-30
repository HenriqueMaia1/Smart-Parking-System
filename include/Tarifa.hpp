#ifndef TARIFA_HPP
#define TARIFA_HPP

#include "Veiculo.hpp"

class Tarifa {

    private:
    
    TipoVeiculo tipoVeiculo;
    double valorPorHora;

public:

    Tarifa(TipoVeiculo tipoVeiculo, double valorPorHora);

    void cadastrarTarifa(TipoVeiculo tipo, double valorPorHora);

    void alterarTarifa(double novoValor);

    double getValorPorHora();
};

#endif

