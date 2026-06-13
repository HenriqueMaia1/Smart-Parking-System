#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <limits>
#include <iomanip>
#include <cstdlib>

#include "Estacionamento.hpp"
#include "Vaga.hpp"
#include "Veiculo.hpp"
#include "Tarifa.hpp"
#include "TicketEstacionamento.hpp"
#include "Pagamento.hpp"
#include "Relatorio.hpp"

/**
 * @file main.cpp
 * @brief Interface do Sistema de Estacionamento Inteligente - Grupo 17.
 */

struct Sessao
{
    int indiceVaga;
    std::unique_ptr<Veiculo> veiculo;
    std::unique_ptr<TicketEstacionamento> ticket;
};


static void limparTela()
{
    system("cls || clear");
}

static void pausar() // espera o usuario para continuar
{
    std::cout << "\nPressione ENTER para continuar...";
    std::string a;
    std::getline(std::cin, a);
}

// -------------------- funcoes de leitura ---------------------------

static int lerInt(const std::string &mensagem)
{
    int valor;
    while (true)
    {
        std::cout << mensagem;
        if (!(std::cin >> valor))
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada invalida. Tente novamente.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');
        return valor;
    }
}

static double lerDouble(const std::string &mensagem)
{
    double valor;
    while (true)
    {
        std::cout << mensagem;
        if (!(std::cin >> valor))
        {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada invalida. Tente novamente.\n";
            continue;
        }

        std::cin.ignore(10000, '\n');
        return valor;
    }
}

static std::string lerLinha(const std::string &mensagem)
{
    std::cout << mensagem;
    std::string linha;
    std::getline(std::cin, linha);
    return linha;
}

static TipoVeiculo lerTipoVeiculo()
{
    while(true){

    
    int comando = lerInt("Tipo de veiculo (0=Carro, 1=Moto, 2=Caminhao): ");
    if (comando == 0)
    {
        return TipoVeiculo::CARRO;
    }
    else if (comando == 1)
    {
        return TipoVeiculo::MOTO;
    }
    else if (comando == 2)
    {
        return TipoVeiculo::CAMINHAO;
    }
    std::cout << "Esse tipo nao e valido. Tende de novo.\n";
}
}

static TipoVaga lerTipoVaga()
{
    while(true){
    int comando = lerInt("Tipo de vaga (0=Padrao/Comum, 1=Deficiente, 2=Idoso): ");
    if (comando == 0)
    {
        return TipoVaga::PADRAO;
    }
    else if (comando == 1)
    {
        return TipoVaga::DEFICIENTE;
    }
    else if (comando == 2)
    {
        return TipoVaga::IDOSO;
    }

    std::cout << " Esse tipo nao e valido. Tente de novo.\n";
}
}

//--------------------Funções que pegam strings que correspondem aos enums de tipos
static std::string nomeTipoVeiculo(TipoVeiculo tipo)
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

static std::string nomeTipoVaga(TipoVaga tipo)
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


static void criarVagas(Estacionamento &estacionamento)
{
    for (int i = 0; i < estacionamento.getVagasDeficiente(); i++)
        estacionamento.adicionarVaga(Vaga(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO));
    for (int i = 0; i < estacionamento.getVagasPadrao(); i++)
        estacionamento.adicionarVaga(Vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO));
    for (int i = 0; i < estacionamento.getVagasIdoso(); i++)
        estacionamento.adicionarVaga(Vaga(TipoVaga::IDOSO, TipoVeiculo::CARRO));
}

//Dado o tipo da vaga, encontra a primeira vaga livre desse tipo
static int encontrarVagaLivrePorTipo(const Estacionamento &estacionamento, TipoVaga tipo)
{
    const std::vector<Vaga> &vagas = estacionamento.getListaVagas();
    for (size_t i = 0; i < vagas.size(); i++)
    {
        if (vagas[i].getEstadoVaga() == EstadoVaga::LIVRE && vagas[i].getTipoVaga() == tipo)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}


static Tarifa *encontrarTarifa(std::vector<Tarifa> &tarifas, TipoVeiculo tipo)
{
    for (Tarifa &t : tarifas)
    {
        if (t.getTipoVeiculo() == tipo)
        {
            return &t;
        }
    }
    return nullptr;
}

//Edita configurações do estacionamento de acordo com a nova entrada do usuário
static void editarConfiguracoes(Estacionamento &est)
{
    int pisos = lerInt("Novo numero de pisos: ");
    int tol = lerInt("Nova tolerancia para saida (minutos): ");
    try
    {
        est.atualizarCadastro(pisos, tol);
        std::cout << "Configuracoes atualizadas (pisos=" << est.getPisos()
                  << ", tolerancia para saida=" << est.getTolerancia() << " min).\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

static void cadastrarOuAlterarTarifa(std::vector<Tarifa> &tarifas)
{
    TipoVeiculo tipo = lerTipoVeiculo();
    double valor = lerDouble("Valor por hora (R$): ");
    try
    {
        Tarifa *existente = encontrarTarifa(tarifas, tipo);
        if (existente != nullptr)
        {
            existente->alterarTarifa(valor);
            std::cout << "Tarifa de " << nomeTipoVeiculo(tipo) << " alterada.\n";
        }
        else
        {
            tarifas.push_back(Tarifa(tipo, valor));
            std::cout << "Tarifa de " << nomeTipoVeiculo(tipo) << " cadastrada.\n";
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

static void listarTarifas(const std::vector<Tarifa> &tarifas)
{
    std::cout << "Tarifas cadastradas (R$/hora):\n";
    for (const Tarifa &t : tarifas)
    {
        std::cout << "  " << nomeTipoVeiculo(t.getTipoVeiculo()) << ": R$ "
                  << std::fixed << std::setprecision(2) << t.getValorPorHora() << "\n";
    }
}