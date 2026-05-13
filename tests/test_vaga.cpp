#include "doctest.h"
#include "../include/Vaga.hpp"
#include "../include/Tipos.hpp"

TEST_CASE("Construtor inicializa os atributos da vaga corretamente") {
    Vaga v(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    CHECK(v.getTipoVaga() == TipoVaga::PADRAO);
    CHECK(v.getTipoVeiculo() == TipoVeiculo::CARRO);
    CHECK(v.getEstadoVaga() == EstadoVaga::LIVRE);
    CHECK(v.getVeiculo() == nullptr); // vaga livre
}

TEST_CASE("Setters definem um estado ou associam algo corretamente") {
    Vaga v(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    v.setEstadoVaga(EstadoVaga::RESERVADA);
    CHECK(v.getEstadoVaga() == EstadoVaga::RESERVADA);

    v.atualizarEstado(EstadoVaga::OCUPADA);
    CHECK(v.getEstadoVaga() == EstadoVaga::OCUPADA);
}

TEST_CASE("Reservas e liberacoes de vaga retornam T/F corretamente") {
    Vaga v(TipoVaga::IDOSO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    CHECK(v.reservarVaga() == true);
    CHECK(v.getEstadoVaga() == EstadoVaga::RESERVADA);
    CHECK(v.reservarVaga() == false);
    CHECK(v.liberarVaga() == true);
    CHECK(v.getEstadoVaga() == EstadoVaga::LIVRE);
    CHECK(v.liberarVaga() == false);
}

TEST_CASE("Verifica ocupação de veículo") {
    Vaga v(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    CHECK(v.temVeiculo() == false);
    v.setEstadoVaga(EstadoVaga::OCUPADA);
    CHECK(v.getEstadoVaga() == EstadoVaga::OCUPADA);
}

TEST_CASE("Verifica tentativas invalidas de interacoes") {
    Vaga v(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    CHECK(v.liberarVaga() == false);
    CHECK(v.getEstadoVaga() == EstadoVaga::LIVRE);
    v.setEstadoVaga(EstadoVaga::OCUPADA);
    CHECK(v.reservarVaga() == false);
    CHECK(v.getEstadoVaga() == EstadoVaga::OCUPADA);
    v.setVeiculo(nullptr);
    CHECK(v.getVeiculo() == nullptr);
    CHECK(v.temVeiculo() == false);
    CHECK_THROWS(v.liberarVaga()); 
    v.atualizarEstado(EstadoVaga::OCUPADA);
    CHECK(v.getEstadoVaga() == EstadoVaga::OCUPADA);
}