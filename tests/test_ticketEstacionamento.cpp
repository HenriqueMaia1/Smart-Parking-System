#include "doctest.h"
#include "../include/TicketEstacionamento.hpp"
#include "../include/Veiculo.hpp"
#include "../include/Vaga.hpp"

TEST_CASE("Construtor inicializa ticket corretamente")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket(&veiculo, &vaga);

    CHECK(ticket.getHorarioEntrada() != ""); // horario gerado automaticamente
    CHECK(ticket.getHorarioSaida() == "");
    CHECK(ticket.isAtivo() == true);
    CHECK(ticket.getVeiculo() == &veiculo);
    CHECK(ticket.getVaga() == &vaga);
}

TEST_CASE("Encerrar permanencia altera estado do ticket")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket(&veiculo, &vaga);

    CHECK(ticket.isAtivo() == true);
    CHECK(ticket.getHorarioSaida() == "");

    ticket.encerrarPermanencia();

    CHECK(ticket.isAtivo() == false);
    CHECK(ticket.getHorarioSaida() != "");
}

TEST_CASE("Encerrar permanencia duas vezes lanca excecao")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket(&veiculo, &vaga);

    ticket.encerrarPermanencia();

    CHECK_THROWS(ticket.encerrarPermanencia()); // ticket ja encerrado
}

TEST_CASE("Calcular tempo de permanencia de ticket ativo")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket(&veiculo, &vaga);

    CHECK(ticket.calcularTempoPermanencia() >= 0);
}

TEST_CASE("Calcular tempo de permanencia depois de encerrar")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    TicketEstacionamento ticket(&veiculo, &vaga);

    ticket.encerrarPermanencia();

    CHECK(ticket.calcularTempoPermanencia() >= 0);
    CHECK(ticket.isAtivo() == false);
}

TEST_CASE("Ticket rejeita veiculo e vaga nulos")
{
    Veiculo veiculo("123MG", "Corola", TipoVeiculo::CARRO, TipoVaga::PADRAO);
    Vaga vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO, EstadoVaga::LIVRE);

    CHECK_THROWS(TicketEstacionamento(nullptr, &vaga));  // veiculo nulo
    CHECK_THROWS(TicketEstacionamento(&veiculo, nullptr)); // vaga nula
}