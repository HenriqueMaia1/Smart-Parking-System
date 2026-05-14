#include "doctest.h"
#include "../include/Relatorio.hpp"
#include "../include/Estacionamento.hpp"
#include "../include/Vaga.hpp"

TEST_CASE("Construtor inicializa relatorio corretamente")
{
    Estacionamento estacionamento(100, 3, 15, 10, 80, 10);

    CHECK_NOTHROW(Relatorio{&estacionamento});
}

TEST_CASE("Construtor da erro caso receba um estacionamento nulo")
{
    CHECK_THROWS(Relatorio(nullptr));
}

TEST_CASE("gerarListadeVagas executa sem dar erro de memoria")
{
    Estacionamento estacionamento(100, 3, 15, 10, 80, 10);

    Vaga vaga1(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);
    Vaga vaga2(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO, EstadoVaga::OCUPADA);

    estacionamento.adicionarVaga(vaga1);
    estacionamento.adicionarVaga(vaga2);

    Relatorio relatorio(&estacionamento);

    CHECK_NOTHROW(relatorio.gerarListaDeVagas());
}

TEST_CASE("gerarListadeVagasVazias executa sem dar erro de memoria")
{
    Estacionamento estacionamento(100, 3, 15, 10, 80, 10);

    Vaga vaga1(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);
    Vaga vaga2(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO, EstadoVaga::OCUPADA);

    estacionamento.adicionarVaga(vaga1);
    estacionamento.adicionarVaga(vaga2);

    Relatorio relatorio(&estacionamento);

    CHECK_NOTHROW(relatorio.gerarListaDeVagasVazias());
}

TEST_CASE("calcularPorcentagemOcupacaoPorTipo nao falha quando nao tem vagas ")
{
    Estacionamento estacionamento(100, 3, 15, 10, 80, 10);
    Relatorio relatorio(&estacionamento);

    CHECK_NOTHROW(relatorio.calcularPorcentagemOcupacaoPorTipo());
}

TEST_CASE("calcularPorcentagemOcupacaoPorTipo executa sem dar erros de memoria")
{
    Estacionamento estacionamento(100, 3, 15, 10, 80, 10);

    Vaga vagaCarro(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::OCUPADA);
    Vaga vagaMoto(TipoVaga::PADRAO, TipoVeiculo::MOTO, EstadoVaga::LIVRE);
    Vaga vagaCaminhao(TipoVaga::PADRAO, TipoVeiculo::CAMINHAO, EstadoVaga::OCUPADA);

    estacionamento.adicionarVaga(vagaCarro);
    estacionamento.adicionarVaga(vagaMoto);
    estacionamento.adicionarVaga(vagaCaminhao);

    Relatorio relatorio(&estacionamento);

    CHECK_NOTHROW(relatorio.calcularPorcentagemOcupacaoPorTipo());
}

TEST_CASE("gerarRelatorioAdministrador executa sem dar erros de memoria")
{
    Estacionamento estacionamento(100, 3, 15, 10, 80, 10);
    Vaga vaga(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO, EstadoVaga::OCUPADA);

    estacionamento.adicionarVaga(vaga);

    Relatorio relatorio(&estacionamento);

    CHECK_NOTHROW(relatorio.gerarRelatorioAdministrador());
}

TEST_CASE("gerarRelatorioCliente executa sem dar erros de memoria")
{
    Estacionamento estacionamento(100, 3, 15, 10, 80, 10);
    Vaga vaga(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO, EstadoVaga::OCUPADA);

    estacionamento.adicionarVaga(vaga);

    Relatorio relatorio(&estacionamento);

    CHECK_NOTHROW(relatorio.gerarRelatorioCliente());
}