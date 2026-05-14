#include "doctest.h"
#include "../include/Veiculo.hpp"

TEST_CASE("Construtor inicializa e getters retornam os dados corretamente") {
    Veiculo v{"ABC-1234", "Civic", TipoVeiculo::CARRO, TipoVaga::PADRAO};

    CHECK(v.getPlaca() == "ABC-1234");
    CHECK(v.getModelo() == "Civic");
    CHECK(v.getTipoVeiculo() == TipoVeiculo::CARRO);
    CHECK(v.getTipoVaga() == TipoVaga::PADRAO);
}

TEST_CASE("placaCorresponde retorna true para a placa exata") {
    Veiculo v{"XYZ-9876", "Yamaha", TipoVeiculo::MOTO, TipoVaga::PADRAO};

    CHECK(v.placaCorresponde("XYZ-9876") == true);
}

TEST_CASE("placaCorresponde retorna false para placa diferente") {
    Veiculo v{"XYZ-9876", "Yamaha", TipoVeiculo::MOTO, TipoVaga::PADRAO};

    CHECK(v.placaCorresponde("ABC-1234") == false);
}

TEST_CASE("placaCorresponde retorna false para diferenca de maiusculas/minusculas") {
    Veiculo v{"XYZ-9876", "Yamaha", TipoVeiculo::MOTO, TipoVaga::PADRAO};

    CHECK(v.placaCorresponde("xyz-9876") == false);
}

TEST_CASE("placaCorresponde retorna false para placa incompleta") {
    Veiculo v{"XYZ-9876", "Yamaha", TipoVeiculo::MOTO, TipoVaga::PADRAO};

    CHECK(v.placaCorresponde("XYZ") == false);
}