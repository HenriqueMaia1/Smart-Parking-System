#include "Relatorio.hpp"
#include <iomanip>
#include <stdexcept>

Relatorio::Relatorio(Estacionamento *estacionamento) : estacionamento(estacionamento)
{
    if (estacionamento == nullptr)
    {
        throw std::invalid_argument("Erro: O ponteiro para estacionamento é nullptr");
    }
}

void Relatorio::gerarListaDeVagas() const
{
    std::cout << "Lista Completa de Vagas:" << std::endl;

    const std::vector<Vaga> &vagas = estacionamento->getListaVagas();

    for (size_t i = 0; i < vagas.size(); i++)
    {
        std::string tipo;

        if (vagas[i].getTipoVaga() == TipoVaga::DEFICIENTE)
        {
            tipo = "Deficiente";
        }
        else if (vagas[i].getTipoVaga() == TipoVaga::IDOSO)
        {
            tipo = "Idoso";
        }
        else if (vagas[i].getTipoVaga() == TipoVaga::PADRAO)
        {
            tipo = "Padrao";
        }

        std::string estado;

        if (vagas[i].getEstadoVaga() == EstadoVaga::LIVRE)
        {
            estado = "Livre";
        }
        else if (vagas[i].getEstadoVaga() == EstadoVaga::OCUPADA)
        {
            estado = "Ocupada";
        }
        else if (vagas[i].getEstadoVaga() == EstadoVaga::RESERVADA)
        {
            estado = "Reservada";
        }

        std::cout << "Vaga" << i + 1
                  << " | Tipo: " << tipo
                  << " | Estado: " << estado << std::endl;
    }
}

void Relatorio::gerarListaDeVagasVazias() const
{
    std::cout << "Vagas Livres:" << std::endl;

    const std::vector<Vaga> &vagas = estacionamento->getListaVagas();
    bool vagaLivreEncontrada = false;

    for (size_t i = 0; i < vagas.size(); i++)
    {
        if (vagas[i].getEstadoVaga() == EstadoVaga::LIVRE)
        {
            std::string tipo;

            if (vagas[i].getTipoVaga() == TipoVaga::DEFICIENTE)
            {
                tipo = "Deficiente";
            }
            else if (vagas[i].getTipoVaga() == TipoVaga::IDOSO)
            {
                tipo = "Idoso";
            }
            else if (vagas[i].getTipoVaga() == TipoVaga::PADRAO)
            {
                tipo = "Padrao";
            }

            std::cout << "Vaga " << i + 1
                      << " | Tipo:" << tipo << std::endl;
            vagaLivreEncontrada = true;
        }
    }
    if (!vagaLivreEncontrada)
    {
        std::cout << "Nenhuma vaga disponível no momento." << std::endl;
    }
}

void Relatorio::calcularPorcentagemOcupacaoPorTipo() const
{
    int totalVagasCarro = 0, ocupadasCarro = 0;
    int totalVagasMoto = 0, ocupadasMoto = 0;
    int totalVagasCaminhao = 0, ocupadasCaminhao = 0;

    const std::vector<Vaga> &vagas = estacionamento->getListaVagas();

    for (size_t i = 0; i < vagas.size(); i++)
    {
        TipoVeiculo tipo = vagas[i].getTipoVeiculo();
        bool ocupada = (vagas[i].getEstadoVaga() == EstadoVaga::OCUPADA);

        if (tipo == TipoVeiculo::CARRO)
        {
            totalVagasCarro++;
            if (ocupada)
            {
                ocupadasCarro++;
            }
        }
        else if (tipo == TipoVeiculo::MOTO)
        {
            totalVagasMoto++;
            if (ocupada)
            {
                ocupadasMoto++;
            }
        }
        else if (tipo == TipoVeiculo::CAMINHAO)
        {
            totalVagasCaminhao++;
            if (ocupada)
            {
                ocupadasCaminhao++;
            }
        }
    }

    std::cout << "Taxa de Ocupacao Por Tipo De Veiculo:" << std::endl
              << std::fixed << std::setprecision(2)
              << "Carro:       " << (totalVagasCarro > 0 ? (100.0 * ocupadasCarro / totalVagasCarro) : 0.0) << "%" << std::endl
              << "Moto:        " << (totalVagasMoto > 0 ? (100.0 * ocupadasMoto / totalVagasMoto) : 0.0) << "%" << std::endl
              << "Caminhao:    " << (totalVagasCaminhao > 0 ? (100.0 * ocupadasCaminhao / totalVagasCaminhao) : 0.0) << "%" << std::endl;
}

void Relatorio::gerarRelatorioAdministrador() const
{
    std::cout << "Relatorio Administrativo: " << std::endl
              << "Total de Vagas: " << estacionamento->getTotalVagas() << std::endl
              << "Vagas Livres: " << estacionamento->consultarVagasLivres() << std::endl
              << "Vagas Ocupadas: " << estacionamento->consultarVagasOcupadas() << std::endl;

    gerarListaDeVagas();
    std::cout << std::endl;
    calcularPorcentagemOcupacaoPorTipo();
    std::cout << std::endl;
}

void Relatorio::gerarRelatorioCliente() const
{
    std::cout << "Relatorio do Cliente: " << std::endl;
    std::cout << "Vagas Livres Atualmente: " << estacionamento->consultarVagasLivres() << std::endl;

    gerarListaDeVagasVazias();
    std::cout << std::endl;
}