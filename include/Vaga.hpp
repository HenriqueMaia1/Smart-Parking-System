#ifndef VAGA_HPP
#define VAGA_HPP

#include <iostream>
#include <string>
#include "Veiculo.hpp"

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
        Veiculo* veiculo; //Veiculo que ocupa a vaga
        EstadoVaga estado; //Livre, ocupada
    
    public:
        //Construtor
        Vaga(TipoVaga _tipo, TipoVeiculo _tipoVeiculo, 
        EstadoVaga _estado);

        //Getters
        TipoVaga getTipoVaga() const;
        TipoVeiculo getTipoVeiculo() const;
        Veiculo* getVeiculo() const;
        EstadoVaga getEstadoVaga() const;
        bool temVeiculo() const;
        
        //Setters
        void setEstadoVaga(EstadoVaga novoEstado);
        void setVeiculo(Veiculo* veiculoVaga);
        

        //Responsabilidades
        bool reservarVaga();
        bool liberarVaga();
        void atualizarEstado(EstadoVaga novoEstado);
    
};

#endif