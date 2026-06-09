#include "doctest.h"
#include "../include/Tarifa.hpp"
#include "../include/Veiculo.hpp"

#include <stdexcept>

TEST_CASE("Construtor inicializa os valores corretamente") {
    Tarifa t(TipoVeiculo::CARRO, 12.50);

    CHECK(t.getValorPorHora() == 12.50);
    CHECK_THROWS_AS(Tarifa(TipoVeiculo::CARRO, -10.0), std::invalid_argument);
}

TEST_CASE("Alterar tarifa modifica o valor por hora") {
    Tarifa t(TipoVeiculo::MOTO, 5.0);

    CHECK(t.getValorPorHora() == 5.0);
    t.alterarTarifa(8.75);
    CHECK(t.getValorPorHora() == 8.75);
}

TEST_CASE("Verifica entradas invalidas") {
    Tarifa t(TipoVeiculo::CARRO, 10.0);

    t.alterarTarifa(0.0);
    CHECK(t.getValorPorHora() == 0.0);
    CHECK_THROWS(t.alterarTarifa(-5.0));
}