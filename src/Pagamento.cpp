#include "Pagamento.hpp"
#include <stdexcept>

Pagamento::Pagamento(TicketEstacionamento *ticket, Tarifa *tarifa) : ticket(ticket), tarifa(tarifa), valorTotal(0.0), pago(false)
{
    if (ticket == nullptr)
    {
        throw std::invalid_argument("Erro: O ponteiro para ticket é nullptr.");
    }
    if (tarifa == nullptr)
    {
        throw std::invalid_argument("Erro: O ponteiro para tarifa é nullptr.");
    }
}

double Pagamento::calcularValorTotal()
{
    if(this->pago){
        return this->valorTotal;
    }

    if (ticket->isAtivo())
    {
        ticket->encerrarPermanencia();
    }

    long tempoSegundos = ticket->calcularTempoPermanencia();
    double horas = tempoSegundos / 3600.0;

    this->valorTotal = horas * tarifa->getValorPorHora();
    this->pago = true;

    return this->valorTotal;
}

double Pagamento::valorAteAgora()
{
    long tempoSegundos = ticket->calcularTempoPermanencia();
    double horas = tempoSegundos / 3600.0;

    double valor = horas * tarifa->getValorPorHora();

    return valor;
}

bool Pagamento::isPago() const
{
    return this->pago;
}