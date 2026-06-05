#include "Pagamento.hpp"
#include <stdexcept>

Pagamento::Pagamento(TicketEstacionamento *ticket, Tarifa *tarifa) : ticket(ticket), tarifa(tarifa), valorTotal(0.0), pago(false)
{
    if (ticket == nullptr)
    {
        throw std::invalid_argument("Erro: O ponteiro para ticket e nullptr.");
    }
    if (tarifa == nullptr)
    {
        throw std::invalid_argument("Erro: O ponteiro para tarifa e nullptr.");
    }
}

double Pagamento::calcularValorTotal()
{
    if (this->pago)
    {
        throw std::logic_error("Erro: Este ticket ja foi pago.");

        return this->valorTotal;
    }

    if (ticket->isAtivo())
    {
        ticket->encerrarPermanencia();
    }

    long tempoSegundos = ticket->calcularTempoPermanencia();

    if (tempoSegundos < 0)
    {
        throw std::domain_error("Erro: O tempo de permanencia nao pode ser negativo.");
    }
    double horas = tempoSegundos / 3600.0;

    this->valorTotal = horas * tarifa->getValorPorHora();
    this->pago = true;

    return this->valorTotal;
}

double Pagamento::valorAteAgora()
{
    long tempoSegundos = ticket->calcularTempoPermanencia();
    if (tempoSegundos < 0)
    {
        throw std::domain_error("Erro: O tempo de permanencia nao pode ser negativo.");
    }

    double horas = tempoSegundos / 3600.0;

    double valor = horas * tarifa->getValorPorHora();

    return valor;
}

bool Pagamento::isPago() const
{
    return this->pago;
}