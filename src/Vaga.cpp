#include "Vaga.hpp"

Vaga::Vaga(TipoVaga _tipo, TipoVeiculo _tipoVeiculo, EstadoVaga _estado): 
tipo(_tipo), tipoVeiculo(_tipoVeiculo), estado(_estado), veiculo(nullptr){}

TipoVaga Vaga::getTipoVaga() const{
    return this->tipo;
}

TipoVeiculo Vaga::getTipoVeiculo() const{
    return this->tipoVeiculo;
}

const Veiculo* Vaga::getVeiculo() const{
    return this->veiculo;
}

EstadoVaga Vaga::getEstadoVaga() const{
    return this->estado;
}

bool Vaga::temVeiculo() const{
    if(this->veiculo == nullptr){
        return false;
    }
    return true;
}

void Vaga::setEstadoVaga(EstadoVaga novoEstado){
    this->estado = novoEstado;
}

void Vaga::setVeiculo(const Veiculo* veiculoVaga){
    this->veiculo = veiculoVaga;
}

    /**
     * @brief Tenta reservar a vaga.
     * @return @c true se a reserva foi bem-sucedida; @c false se a vaga não estava livre.
     */
bool Vaga::reservarVaga(){
    if(this->estado == EstadoVaga::LIVRE){
        this->estado = EstadoVaga::RESERVADA;
        return true;
    }
    return false;
}

    /**
     * @brief Tenta liberar a vaga, tornando-a disponível novamente.
     * @return @c true se a liberação foi bem-sucedida; @c false se a vaga já estava livre.
     */
bool Vaga::liberarVaga(){
    if(this->estado!= EstadoVaga::LIVRE){
        this->estado = EstadoVaga::LIVRE;
        this->veiculo = nullptr;
        return true;
    }
    return false;
}

    /**
     * @brief Atualiza diretamente o estado da vaga para o valor informado.
     * @param novoEstado Estado desejado.
     */
void Vaga::atualizarEstado(EstadoVaga novoEstado){
    this->estado = novoEstado;
}