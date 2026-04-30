#ifndef ESTACIONAMENTO_HPP
#define ESTACIONAMENTO_HPP

#include "Vaga.hpp"
#include "Tarifa.hpp"
#include "Veiculo.hpp"

class Relatorio;

#include <vector>

class Estacionamento
{

private:
    int totalVagas;
    int pisos;
    int toleranciaMinutos;
    int vagasDeficiente;
    int vagasPadrao;
    int vagasIdoso;

    std::vector<Vaga> vagas;
    std::vector<Tarifa> tarifas;

public:
    Estacionamento(int vagas, int pisos, int toleranciaMinutos, int vagasDeficiente, int vagasPadrao, int vagasIdoso);

    ~Estacionamento() = default;

    int getTotalVagas() const;
    int getPisos() const;
    int getTolerancia() const;
    int getVagasDeficiente() const;
    int getVagasPadrao() const;
    int getVagasIdoso() const;

    void setTotalVagas(int vagas);
    void setPisos(int pisos);
    void setTolerancia(int toleranciaMinutos);
    void setVagasDeficiente(int vagasDeficiente);
    void setVagasPadrao(int vagasPadrao);
    void setVagasIdoso(int vagasIdoso);

    void adicionarTarifa(const Tarifa& tarifa);

    const std::vector<Tarifa>& getListaTarifas() const;

    const Tarifa &getTarifaPorTipo(int tipoVeiculo) const;

    void adicionarVaga(const Vaga& vaga);

    int consultarVagasLivres() const;
    int consultarVagasOcupadas() const;

    const std::vector<Vaga>& getListaVagas() const;
    const Vaga &getVaga(int indice) const;

    void atualizarCadastro(int novosPisos, int novaTolerancia);

    void fornecerDadosRelatorio(Relatorio &relatorio);

    void ocuparVaga(int indice, const Veiculo& veiculo);
    void liberarVaga(int indice);


};

#endif // ESTACIONAMENTO_HPP