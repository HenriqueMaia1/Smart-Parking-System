#include "doctest.h"
#include "../include/Estacionamento.hpp"

TEST_CASE("Construtor inicializa corretamente os atributos do estacionamento")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    CHECK(est.getTotalVagas() == 100);
    CHECK(est.getPisos() == 3);
    CHECK(est.getTolerancia() == 15);
    CHECK(est.getVagasDeficiente() == 10);
    CHECK(est.getVagasPadrao() == 80);
    CHECK(est.getVagasIdoso() == 10);
}

TEST_CASE("Setters e configuracao de categorias alteram corretamente os atributos")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    
    est.setTotalVagas(200); 
    est.setPisos(5);
    est.setTolerancia(20);  

    
    est.configurarVagasPorCategoria(15, 160, 25);

    
    CHECK(est.getTotalVagas() == 200);
    CHECK(est.getPisos() == 5);
    CHECK(est.getTolerancia() == 20);
    CHECK(est.getVagasDeficiente() == 15);
    CHECK(est.getVagasPadrao() == 160);
    CHECK(est.getVagasIdoso() == 25);
}

TEST_CASE("configurarVagasPorCategoria deve lancar excecao se a soma nao bater")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    // Tentar colocar uma soma de 90 vagas quando o total cadastrado exige 100 deve falhar
    CHECK_THROWS_AS(est.configurarVagasPorCategoria(10, 70, 10), std::invalid_argument);
}

TEST_CASE("Atualizar cadastro modifica pisos e tolerancia")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    est.atualizarCadastro(7, 30);

    CHECK(est.getPisos() == 7);
    CHECK(est.getTolerancia() == 30);
}

TEST_CASE("Adicionar vaga aumenta quantidade de vagas cadastradas")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);;

    est.adicionarVaga(vaga);

    CHECK(est.getListaVagas().size() == 1);
}

TEST_CASE("Adicionar tarifa aumenta quantidade de tarifas cadastradas")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    Tarifa tarifa(TipoVeiculo::CARRO, 12.50);

    est.adicionarTarifa(tarifa);

    CHECK(est.getListaTarifas().size() == 1);
}

TEST_CASE("Consultar vagas livres em estacionamento vazio")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    CHECK(est.consultarVagasLivres() == 0); //Vagas só são adicionadas por adicionar vagas
}
TEST_CASE("Consultar vagas ocupadas em estacionamento vazio")
{
    Estacionamento est(100, 3, 15, 10, 80, 10);

    CHECK(est.consultarVagasOcupadas() == 0);
}
TEST_CASE("GetVaga retorna vaga existente")
{
    Estacionamento est(10, 1, 15, 1, 8, 1);

    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);;

    est.adicionarVaga(vaga);

    CHECK_NOTHROW(est.getVaga(0));
}

TEST_CASE("GetVaga com indice invalido gera erro")
{
    Estacionamento est(10, 1, 15, 1, 8, 1);

    CHECK_THROWS(est.getVaga(100));
}

TEST_CASE("Ocupar vaga reduz vagas livres")
{
    Estacionamento est(10, 1, 15, 1, 8, 1);

    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);
    
    Veiculo veiculo(
        "ABC1D23",     
        "Civic",       
        TipoVeiculo::CARRO,
        TipoVaga::PADRAO
    );

    est.adicionarVaga(vaga);

    CHECK(est.consultarVagasLivres() == 1);

    est.ocuparVaga(0, veiculo);

    CHECK(est.consultarVagasLivres() == 0);
    CHECK(est.consultarVagasOcupadas() == 1);
}


TEST_CASE("Liberar vaga aumenta vagas livres")
{
    Estacionamento est(10, 1, 15, 1, 8, 1);

    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);;
    
    Veiculo veiculo(
        "ABC1D23",     
        "Civic",       
        TipoVeiculo::CARRO,
        TipoVaga::PADRAO
    );

    est.adicionarVaga(vaga);

    est.ocuparVaga(0, veiculo);

    CHECK(est.consultarVagasLivres() == 0);
    CHECK(est.consultarVagasOcupadas() == 1);

    est.liberarVaga(0);

    CHECK(est.consultarVagasLivres() == 1);
    CHECK(est.consultarVagasOcupadas() == 0);
}

TEST_CASE("Ocupar vaga invalida gera erro")
{
    Estacionamento est(10, 1, 15, 1, 8, 1);

    Veiculo veiculo(
        "ABC1D23",     
        "Civic",       
        TipoVeiculo::CARRO,
        TipoVaga::PADRAO
    );

    CHECK_THROWS(est.ocuparVaga(100, veiculo));
}

TEST_CASE("Liberar vaga invalida gera erro")
{
    Estacionamento est(10, 1, 15, 1, 8, 1);

    CHECK_THROWS(est.liberarVaga(100));
}

TEST_CASE("Fluxo completo de ocupacao e liberacao")
{
    Estacionamento est(5, 1, 15, 1, 3, 1);

    Vaga vaga1(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);
    Vaga vaga2(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    Veiculo veiculo(
        "ABC1D23",     
        "Civic",       
        TipoVeiculo::CARRO,
        TipoVaga::PADRAO
    );
    est.adicionarVaga(vaga1);
    est.adicionarVaga(vaga2);

    CHECK(est.consultarVagasLivres() == 2);
    CHECK(est.consultarVagasOcupadas() == 0);

    est.ocuparVaga(0, veiculo);

    CHECK(est.consultarVagasLivres() == 1);
    CHECK(est.consultarVagasOcupadas() == 1);

    est.liberarVaga(0);

    CHECK(est.consultarVagasLivres() == 2);
    CHECK(est.consultarVagasOcupadas() == 0);
}