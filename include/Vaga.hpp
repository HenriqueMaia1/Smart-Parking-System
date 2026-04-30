#ifndef VAGA_H
#define VAGA_H

#include <iostream>
#include <string>
#include "Estacionamento.h"
#include "Veiculo.h"

enum class EstadoVaga {
    LIVRE,
    OCUPADA,
    RESERVADA
};

enum class TipoVaga{
    PADRAO,
    DEFICIENTE,
    IDOSO
};

class Vaga {
    private:
        TipoVaga tipo; //Padrao, deficiente
        TipoVeiculo tipoVeiculo; //Caminhao, carro, moto
        Veiculo veiculo; //Veiculo que ocupa a vaga
        EstadoVaga estado; //Livre, ocupada
    
    public:
        //Construtor
        Vaga(tipoVaga _tipo, tipoVeiculo _veiculo, 
        EstadoVaga _estado, std::string localizacao);

        //Getters
        TipoVaga getTipoVaga();
        TipoVeiculo getTipoVeiculo();
        Veiculo getVeiculo();
        EstadoVaga getEstadoVaga();
        bool temVeiculo();
        
        //Setters
        void setEstadoVaga();
        void setVeiculo();
        

        //Responsabilidades
        bool reservarVaga();
        bool liberarVaga();
        void atualizarEstado(EstadoVaga novoEstado);
    
};

#endif VAGA_H