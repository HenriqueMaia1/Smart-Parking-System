#include "doctest.h"
#include "../include/Pagamento.hpp"
#include "../include/Veiculo.hpp"
#include "../include/Vaga.hpp"
#include "../include/TicketEstacionamento.hpp"
#include "../include/Tarifa.hpp"

TEST_CASE("Construtor inicializa pagamento corretamente")
{
    Tarifa tarifa(TipoVeiculo::CARRO, 12.50);

    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    Pagamento pagamento(&ticket, &tarifa);

    CHECK(pagamento.isPago() == false);
    CHECK(pagamento.valorAteAgora() >= 0.0);
}

TEST_CASE("Pagamento - Calculo de permanencia muito curta")
{
    Tarifa tarifaCarro(TipoVeiculo::CARRO, 10.0);

    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    Pagamento pagamento(&ticket, &tarifaCarro);

    double valor = pagamento.calcularValorTotal();
    CHECK(valor >= 0.0);
    CHECK(valor < 0.1);
}

TEST_CASE("Pagamento - Mudanca de estado interno depois do calculo")
{
    Tarifa tarifaCarro(TipoVeiculo::CARRO, 10.0);

    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    Pagamento pagamento(&ticket, &tarifaCarro);

    CHECK(pagamento.isPago() == false);
    pagamento.calcularValorTotal();
    CHECK(pagamento.isPago() == true);
}

TEST_CASE("Pagamento - Impedir cobrar duas vezes")
{
    Tarifa tarifaCarro(TipoVeiculo::CARRO, 10.0);

    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    Pagamento pagamento(&ticket, &tarifaCarro);

    double primeiraCobranca = pagamento.calcularValorTotal();
    double segundaCobranca = pagamento.calcularValorTotal();

    CHECK(primeiraCobranca == segundaCobranca);
}

TEST_CASE("Pagamento - Consulta do valor parcial (valorAteAgora)")
{
    Tarifa tarifaCarro(TipoVeiculo::CARRO, 10.0);

    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    Pagamento pagamento(&ticket, &tarifaCarro);

    double parcial1 = pagamento.valorAteAgora();

    CHECK(parcial1 >= 0.0);
    CHECK(pagamento.isPago() == false);

    double parcial2 = pagamento.valorAteAgora();
    CHECK(parcial2 >= parcial1);
    CHECK(pagamento.isPago() == false);
}

TEST_CASE("Pagamento - O valor parcial e congelado depois do pagamento da conta")
{
    Tarifa tarifaCarro(TipoVeiculo::CARRO, 10.0);

    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    Pagamento pagamento(&ticket, &tarifaCarro);

    double valorFechado = pagamento.calcularValorTotal();

    CHECK(pagamento.isPago() == true);

    double valorConsultadoDepois = pagamento.valorAteAgora();

    CHECK(valorConsultadoDepois == valorFechado);
}