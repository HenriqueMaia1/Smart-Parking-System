#include "doctest.h"
#include "../include/TicketEstacionamento.hpp"
#include "../include/Veiculo.hpp"
#include "../include/Vaga.hpp"

TEST_CASE("Construtor inicializa ticket corretamente")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    CHECK(ticket.getHorarioEntrada() == "2026-05-13T10:00:00");
    CHECK(ticket.getHorarioSaida() == "");
    CHECK(ticket.isAtivo() == true);
    CHECK(ticket.getVeiculo() == &veiculo);
    CHECK(ticket.getVaga() == &vaga);
}

TEST_CASE("Encerrar permanencia altera estado do ticket")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    CHECK(ticket.isAtivo() == true);
    CHECK(ticket.getHorarioSaida() == "");

    ticket.encerrarPermanencia();

    CHECK(ticket.isAtivo() == false);
    CHECK(ticket.getHorarioSaida() != "");
}

TEST_CASE("Calcular tempo de permanencia de ticket ativo")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    CHECK(ticket.calcularTempoPermanencia() >= 0);
}

TEST_CASE("Calcular tempo de permanencia depois de encerrar")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket("2026-05-13T10:00:00", &veiculo, &vaga);

    ticket.encerrarPermanencia();

    CHECK(ticket.calcularTempoPermanencia() >= 0);
    CHECK(ticket.isAtivo() == false);
}

TEST_CASE("Ticket aceita veiculo e vaga nulos")
{
    TicketEstacionamento ticket("2026-05-13T10:00:00", nullptr, nullptr);

    CHECK(ticket.getHorarioEntrada() == "2026-05-13T10:00:00");
    CHECK(ticket.getVeiculo() == nullptr);
    CHECK(ticket.getVaga() == nullptr);
    CHECK(ticket.isAtivo() == true);
}