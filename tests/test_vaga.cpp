#include "doctest.h"
#include "../include/Vaga.hpp"
#include "../include/Veiculo.hpp"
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
    Veiculo carro("ABC-1234", "Civic", TipoVeiculo::CARRO, TipoVaga::PADRAO);

    v.reservarVaga();
    CHECK(v.getEstadoVaga() == EstadoVaga::RESERVADA);

    v.setVeiculo(&carro);
    CHECK(v.getEstadoVaga() == EstadoVaga::OCUPADA);
    CHECK(v.getVeiculo() == &carro);
}

TEST_CASE("Reservas e liberacoes de vaga alteram o estado corretamente") {
    Vaga v(TipoVaga::IDOSO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    CHECK_NOTHROW(v.reservarVaga());
    CHECK(v.getEstadoVaga() == EstadoVaga::RESERVADA);
    CHECK_THROWS(v.reservarVaga()); // ja reservada, nao pode reservar de novo
    CHECK_NOTHROW(v.liberarVaga());
    CHECK(v.getEstadoVaga() == EstadoVaga::LIVRE);
    CHECK_THROWS(v.liberarVaga()); // ja livre, nao pode liberar de novo
}

TEST_CASE("Verifica ocupação de veículo") {
    Vaga v(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);
    Veiculo carro("ABC-1234", "Civic", TipoVeiculo::CARRO, TipoVaga::PADRAO);

    CHECK(v.temVeiculo() == false);
    v.setVeiculo(&carro);
    CHECK(v.getEstadoVaga() == EstadoVaga::OCUPADA);
    CHECK(v.temVeiculo() == true);
}

TEST_CASE("Verifica tentativas invalidas de interacoes") {
    Vaga v(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);
    Veiculo carro("ABC-1234", "Civic", TipoVeiculo::CARRO, TipoVaga::PADRAO);

    CHECK_THROWS(v.liberarVaga()); // vaga livre nao pode ser liberada
    CHECK(v.getEstadoVaga() == EstadoVaga::LIVRE);
    v.setVeiculo(&carro); // ocupa a vaga
    CHECK_THROWS(v.reservarVaga()); // vaga ocupada nao pode ser reservada
    CHECK(v.getEstadoVaga() == EstadoVaga::OCUPADA);
    CHECK_THROWS(v.setVeiculo(nullptr)); // veiculo nulo nao e permitido
    CHECK_THROWS(v.setVeiculo(&carro)); // vaga ja esta ocupada
    CHECK(v.temVeiculo() == true);
}