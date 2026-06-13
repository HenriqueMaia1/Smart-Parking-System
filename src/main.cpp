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