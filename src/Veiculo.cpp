#include "Veiculo.hpp"

#include <stdexcept>

// ====================== CONSTRUTOR ======================

Veiculo::Veiculo(const std::string& placa, const std::string& modelo, TipoVeiculo tipoVeiculo, TipoVaga tipoVaga) {

    this->placa = placa;
    this->modelo = modelo;
    this->tipoVeiculo = tipoVeiculo;
    this->tipoVaga = tipoVaga;
}

// ====================== GETTERS ======================

    std::string Veiculo::getPlaca() const {
        return placa;
    }

    std::string Veiculo::getModelo() const {
        return modelo;
    }

    TipoVeiculo Veiculo::getTipoVeiculo() const {
        return tipoVeiculo;
    }

    TipoVaga Veiculo::getTipoVaga() const {
        return tipoVaga;
    }

// ====================== EXIBIR DE DADOS ======================
// exibe dados do veiculo

void Veiculo::exibirDados() const {
    std::cout << "=== Dados do Veiculo ===" << std::endl;
    std::cout << "Placa: " << placa << std::endl;
    std::cout << "Modelo: " << modelo << std::endl;
    
    std::cout << "Tipo de Veiculo: ";
    if (tipoVeiculo == TipoVeiculo::CARRO) std::cout << "Carro";
    else if (tipoVeiculo == TipoVeiculo::MOTO) std::cout << "Moto";
    else if (tipoVeiculo == TipoVeiculo::CAMINHAO) std::cout << "Caminhao";
    std::cout << std::endl;

    std::cout << "Tipo de Vaga: ";
    if (tipoVaga == TipoVaga::PADRAO) std::cout << "Padrao";
    else if (tipoVaga == TipoVaga::IDOSO) std::cout << "Idoso";
    else if (tipoVaga == TipoVaga::DEFICIENTE) std::cout << "Deficiente";
    std::cout << std::endl;
    std::cout << "------------------------" << std::endl;
}

// ====================== VERIFICAR PLACAS ======================
// verifica se a placa fornecida corresponde a do veiculo

bool Veiculo::placaCorresponde(const std::string& placaConsulta) const {
    return placa == placaConsulta;
}