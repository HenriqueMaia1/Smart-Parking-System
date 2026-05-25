#include "Estacionamento.hpp"
#include "Relatorio.hpp"

#include <stdexcept>

/**
 * @file Estacionamento.cpp
 * @brief Implementação da classe Estacionamento.
 * @authors Andre Godoy, Felipe Atique, Henrique Bahia, Henrique Maia, Rafael Costa
 */

// ====================== CONSTRUTOR ======================

Estacionamento::Estacionamento(int vagas,int pisos,int toleranciaMinutos,int vagasDeficiente,int vagasPadrao,int vagasIdoso)
{
    this->totalVagas = vagas;
    this->pisos = pisos;
    this->toleranciaMinutos = toleranciaMinutos;
    this->vagasDeficiente = vagasDeficiente;
    this->vagasPadrao = vagasPadrao;
    this->vagasIdoso = vagasIdoso;
}

// ====================== GETTERS ======================

int Estacionamento::getTotalVagas() const
{
    return totalVagas;
}

int Estacionamento::getPisos() const
{
    return pisos;
}

int Estacionamento::getTolerancia() const
{
    return toleranciaMinutos;
}

int Estacionamento::getVagasDeficiente() const
{
    return vagasDeficiente;
}

int Estacionamento::getVagasPadrao() const
{
    return vagasPadrao;
}

int Estacionamento::getVagasIdoso() const
{
    return vagasIdoso;
}

// ====================== SETTERS ======================

void Estacionamento::setTotalVagas(int vagas)
{
    totalVagas = vagas;
}

void Estacionamento::setPisos(int pisos)
{
    this->pisos = pisos;
}

void Estacionamento::setTolerancia(int toleranciaMinutos)
{
    this->toleranciaMinutos = toleranciaMinutos;
}

void Estacionamento::setVagasDeficiente(int vagasDeficiente)
{
    this->vagasDeficiente = vagasDeficiente;
}

void Estacionamento::setVagasPadrao(int vagasPadrao)
{
    this->vagasPadrao = vagasPadrao;
}

void Estacionamento::setVagasIdoso(int vagasIdoso)
{
    this->vagasIdoso = vagasIdoso;
}

// ====================== TARIFAS ======================

void Estacionamento::adicionarTarifa(const Tarifa& tarifa)
{
    tarifas.push_back(tarifa);
}

const std::vector<Tarifa>& Estacionamento::getListaTarifas() const
{
    return tarifas;
}

const Tarifa& Estacionamento::getTarifaPorTipo(int tipoVeiculo) const
{
    for (const auto& tarifa : tarifas)
    {
        if (static_cast<int>(tarifa.getTipoVeiculo()) == tipoVeiculo)//Usei cast pra nao dar warning
        {
            return tarifa;
        }
    }

    throw std::runtime_error("Tarifa nao encontrada.");
}

// ====================== VAGAS ======================

void Estacionamento::adicionarVaga(const Vaga& vaga)
{
    vagas.push_back(vaga);
}

int Estacionamento::consultarVagasLivres() const
{
    int livres = 0;

    for (const auto& vaga : vagas)
    {
        if (vaga.getEstadoVaga() == EstadoVaga::LIVRE)
        {
            livres++;
        }
    }

    return livres;
}

int Estacionamento::consultarVagasOcupadas() const
{
    int ocupadas = 0;

    for (const auto& vaga : vagas)
    {
        if (vaga.getEstadoVaga() == EstadoVaga::OCUPADA)
        {
            ocupadas++;
        }
    }

    return ocupadas;
}

const std::vector<Vaga>& Estacionamento::getListaVagas() const
{
    return vagas;
}

const Vaga& Estacionamento::getVaga(int indice) const
{
    if (indice < 0 || indice >= static_cast<int>(vagas.size()))//Usei cast pra nao dar warning
    {
        throw std::out_of_range("Indice de vaga invalido.");
    }

    return vagas[indice];
}

// ====================== ATUALIZAÇÃO ======================

void Estacionamento::atualizarCadastro(int novosPisos, int novaTolerancia)
{
    pisos = novosPisos;
    toleranciaMinutos = novaTolerancia;
}

// ====================== RELATÓRIOS ======================

void Estacionamento::fornecerDadosRelatorio(Relatorio& relatorio)
{
    //NECESSITA DE RELATORIO.CPP PRONTO <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<---------------------------------------
}

// ====================== CONTROLE DE VAGAS ======================

void Estacionamento::ocuparVaga(int indice, const Veiculo& veiculo)
{
    if (indice < 0 || indice >= static_cast<int>(vagas.size()))//Usei cast pra nao dar warning
    {
        throw std::out_of_range("Indice de vaga invalido.");
    }

    if (vagas[indice].getEstadoVaga() == EstadoVaga::OCUPADA)
    {
        throw std::runtime_error("A vaga ja esta ocupada.");
    }

    vagas[indice].setVeiculo(&veiculo);
    vagas[indice].setEstadoVaga(EstadoVaga::OCUPADA);
}

void Estacionamento::liberarVaga(int indice)
{
    if (indice < 0 || indice >= static_cast<int>(vagas.size()))//Usei cast pra nao dar warning
    {
        throw std::out_of_range("Indice de vaga invalido.");
    }

    vagas[indice].setVeiculo(nullptr);
    vagas[indice].setEstadoVaga(EstadoVaga::LIVRE);
}