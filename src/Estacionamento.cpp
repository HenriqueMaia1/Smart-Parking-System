#include "Estacionamento.hpp"
#include "Relatorio.hpp"

#include <stdexcept>

/**
 * @file Estacionamento.cpp
 * @brief Implementação da classe Estacionamento.
 * @authors Andre Godoy, Felipe Atique, Henrique Bahia, Henrique Maia, Rafael Costa
 */

// ====================== CONSTRUTOR ======================

Estacionamento::Estacionamento(int vagas, int pisos, int toleranciaMinutos, int vagasDeficiente, int vagasPadrao, int vagasIdoso)
{
    if (vagas <= 0)
    {
        throw std::invalid_argument("Total de vagas deve ser maior que zero.");
    }

    if (pisos <= 0)
    {
        throw std::invalid_argument("Quantidade de pisos deve ser maior que zero.");
    }

    if (toleranciaMinutos < 0)
    {
        throw std::invalid_argument("Tolerancia nao pode ser negativa.");
    }

    if (vagasDeficiente < 0 || vagasPadrao < 0 || vagasIdoso < 0)
    {
        throw std::invalid_argument("Quantidade de vagas nao pode ser negativa.");
    }

    if (vagasDeficiente + vagasPadrao + vagasIdoso != vagas)
    {
        throw std::invalid_argument(
            "A soma das vagas por categoria deve ser igual ao total de vagas.");
    }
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
    if (vagas <= 0)
    {
        throw std::invalid_argument("Total de vagas invalido.");
    }
    totalVagas = vagas;
}

void Estacionamento::setPisos(int pisos)
{
    if (pisos <= 0)
    {
        throw std::invalid_argument("Quantidade de pisos invalida.");
    }
    this->pisos = pisos;
}

void Estacionamento::setTolerancia(int toleranciaMinutos)
{
    if (toleranciaMinutos < 0)
    {
        throw std::invalid_argument("Tolerancia invalida.");
    }
    this->toleranciaMinutos = toleranciaMinutos;
}

void Estacionamento::configurarVagasPorCategoria(int vagasDeficiente, int vagasPadrao, int vagasIdoso)
{
    if (vagasDeficiente < 0 || vagasPadrao < 0 || vagasIdoso < 0)
    {
        throw std::invalid_argument("Quantidade de vagas nao pode ser negativa.");
    }

    if (vagasDeficiente + vagasPadrao + vagasIdoso != this->totalVagas)
    {
        throw std::invalid_argument("A soma das categorias nao bate com o total de vagas atual.");
    }

    this->vagasDeficiente = vagasDeficiente;
    this->vagasPadrao = vagasPadrao;
    this->vagasIdoso = vagasIdoso;
}

void Estacionamento::editarVagas(int total, int vagasDeficiente, int vagasPadrao, int vagasIdoso)
{
    if (total <= 0)
        
        throw std::invalid_argument("Total de vagas deve ser maior que zero.");

    if (vagasDeficiente < 0 || vagasPadrao < 0 || vagasIdoso < 0)
        
        throw std::invalid_argument("Quantidade de vagas nao pode ser negativa.");

    if (vagasDeficiente + vagasPadrao + vagasIdoso != total)
        
        throw std::invalid_argument("A soma das categorias deve ser igual ao total de vagas informado.");

    for (const auto &vaga : vagas)
    {
        if (vaga.getEstadoVaga() != EstadoVaga::LIVRE)
           
            throw std::logic_error(
                "Nao e possivel editar as vagas: existem vagas ocupadas ou reservadas. "
                "Libere todas antes de reconfigurar.");
    }

    this->totalVagas = total;
    this->vagasDeficiente = vagasDeficiente;
    this->vagasPadrao = vagasPadrao;
    this->vagasIdoso = vagasIdoso;

    vagas.clear();
    for (int i = 0; i < vagasDeficiente; i++)
        vagas.push_back(Vaga(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO));
    for (int i = 0; i < vagasPadrao; i++)
        vagas.push_back(Vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO));
    for (int i = 0; i < vagasIdoso; i++)
        vagas.push_back(Vaga(TipoVaga::IDOSO, TipoVeiculo::CARRO));
}

// ====================== TARIFAS ======================

void Estacionamento::adicionarTarifa(const Tarifa &tarifa)
{
    tarifas.push_back(tarifa);
}

const std::vector<Tarifa> &Estacionamento::getListaTarifas() const
{
    return tarifas;
}

const Tarifa &Estacionamento::getTarifaPorTipo(int tipoVeiculo) const
{
    for (const auto &tarifa : tarifas)
    {
        if (static_cast<int>(tarifa.getTipoVeiculo()) == tipoVeiculo) // Usei cast pra nao dar warning
        {
            return tarifa;
        }
    }

    throw std::runtime_error("Tarifa nao encontrada.");
}

// ====================== VAGAS ======================

void Estacionamento::adicionarVaga(const Vaga &vaga)

{
    if (vagas.size() >= static_cast<size_t>(totalVagas))
    {
        throw std::runtime_error(
            "Nao e possivel adicionar mais vagas. Capacidade maxima atingida.");
    }
    vagas.push_back(vaga);
}

int Estacionamento::consultarVagasLivres() const
{
    int livres = 0;

    for (const auto &vaga : vagas)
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

    for (const auto &vaga : vagas)
    {
        if (vaga.getEstadoVaga() == EstadoVaga::OCUPADA)
        {
            ocupadas++;
        }
    }

    return ocupadas;
}

const std::vector<Vaga> &Estacionamento::getListaVagas() const
{
    return vagas;
}

const Vaga &Estacionamento::getVaga(int indice) const
{
    if (indice < 0 || indice >= static_cast<int>(vagas.size())) // Usei cast pra nao dar warning
    {
        throw std::out_of_range("Indice de vaga invalido.");
    }

    return vagas[indice];
}

// ====================== ATUALIZAÇÃO ======================

void Estacionamento::atualizarCadastro(int novosPisos, int novaTolerancia)
{
    if (novosPisos <= 0)
    {
        throw std::invalid_argument("Quantidade de pisos invalida.");
    }

    if (novaTolerancia < 0)
    {
        throw std::invalid_argument("Tolerancia invalida.");
    }
    pisos = novosPisos;
    toleranciaMinutos = novaTolerancia;
}

// ====================== RELATÓRIOS ======================

void Estacionamento::fornecerDadosRelatorio(Relatorio &relatorio)
{
    relatorio.gerarRelatorioAdministrador();
}

// ====================== CONTROLE DE VAGAS ======================

void Estacionamento::ocuparVaga(int indice, const Veiculo &veiculo)
{
    if (indice < 0 || indice >= static_cast<int>(vagas.size())) // Usei cast pra nao dar warning
    {
        throw std::out_of_range("Indice de vaga invalido.");
    }

    if (vagas[indice].getEstadoVaga() == EstadoVaga::OCUPADA)
    {
        throw std::runtime_error("A vaga ja esta ocupada.");
    }

    vagas[indice].setVeiculo(&veiculo);
}

void Estacionamento::liberarVaga(int indice)
{
    if (indice < 0 || indice >= static_cast<int>(vagas.size())) // Usei cast pra nao dar warning
    {
        throw std::out_of_range("Indice de vaga invalido.");
    }

    if (vagas[indice].getEstadoVaga() == EstadoVaga::LIVRE)
    {
        throw std::runtime_error("A vaga ja esta livre.");
    }

    
    vagas[indice].liberarVaga();
}