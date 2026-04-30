#ifndef PAGAMENTO_HPP
#define PAGAMENTO_HPP

#include "TicketEstacionamento.hpp"
#include "Tarifa.hpp"

class Pagamento {

private:

    TicketEstacionamento* ticket;
    Tarifa* tarifa;
    double valorTotal = 0.0;
    bool pago = false;

public:

    Pagamento(TicketEstacionamento* ticket, Tarifa* tarifa);

    double calcularValorTotal();

    double valorAteAgora();

    bool isPago() const;
};

#endif