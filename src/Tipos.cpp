#include "Tipos.hpp"
#include <string>

/**
 * @file Tipos.cpp
 * @brief Conversão dos enums de tipo para texto legível.
 */

std::string nomeTipoVeiculo(TipoVeiculo tipo)
{
    if (tipo == TipoVeiculo::CARRO)
    {
        return "Carro";
    }
    else if (tipo == TipoVeiculo::CAMINHAO)
    {
        return "Caminhao";
    }
    else if (tipo == TipoVeiculo::MOTO)
    {
        return "Moto";
    }

    return "desconhecido";
}

std::string nomeTipoVaga(TipoVaga tipo)
{
    if (tipo == TipoVaga::DEFICIENTE)
    {
        return "deficiente";
    }
    else if (tipo == TipoVaga::IDOSO)
    {
        return "idoso";
    }
    else if (tipo == TipoVaga::PADRAO)
    {
        return "Padrao";
    }

    return "desconhecido";
}