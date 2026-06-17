#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <limits>
#include <iomanip>
#include <cstdlib>

#include "Estacionamento.hpp"
#include "Vaga.hpp"
#include "Veiculo.hpp"
#include "Tarifa.hpp"
#include "TicketEstacionamento.hpp"
#include "Pagamento.hpp"
#include "Relatorio.hpp"

/**
 * @file main.cpp
 * @brief Interface do Sistema de Estacionamento Inteligente - Grupo 17.
 */

struct Sessao
{
    int indiceVaga;
    std::unique_ptr<Veiculo> veiculo;
    std::unique_ptr<TicketEstacionamento> ticket;
};

static void limparTela()
{
    system("cls || clear");
}

static void pausar() // espera o usuario para continuar
{
    std::cout << "\nPressione ENTER para continuar...";
    std::string a;
    std::getline(std::cin, a);
}

// -------------------- funcoes de leitura ---------------------------

static int lerInt(const std::string &mensagem)
{
    int valor;
    while (true)
    {
        std::cout << mensagem;
        if (!(std::cin >> valor))
        {
            if (std::cin.eof())
            {
                std::cout << "\nEntrada encerrada. Saindo do sistema.\n";
                std::exit(0);
            }

            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada invalida. Tente novamente.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');
        return valor;
    }
}

static double lerDouble(const std::string &mensagem)
{
    double valor;
    while (true)
    {
        std::cout << mensagem;
        if (!(std::cin >> valor))
        {
            if (std::cin.eof())
            {
                std::cout << "\nEntrada encerrada. Saindo do sistema.\n";
                std::exit(0);
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrada invalida. Tente novamente.\n";
            continue;
        }

        std::cin.ignore(10000, '\n');
        return valor;
    }
}

static std::string lerLinha(const std::string &mensagem)
{
    std::string linha;
    while (true)
    {
        std::cout << mensagem;
        if (!std::getline(std::cin, linha))
        {
            std::cout << "\nEntrada encerrada. Saindo do sistema.\n";
            std::exit(0);
        }

        if (!linha.empty())
        {
            return linha;
        }

        std::cout << "Entrada invalida. O texto nao pode ser vazio. Tente novamente.\n";
    }
}

static TipoVeiculo lerTipoVeiculo()
{
    while (true)
    {

        int comando = lerInt("Tipo de veiculo (0=Carro, 1=Moto, 2=Caminhao): ");
        if (comando == 0)
        {
            return TipoVeiculo::CARRO;
        }
        else if (comando == 1)
        {
            return TipoVeiculo::MOTO;
        }
        else if (comando == 2)
        {
            return TipoVeiculo::CAMINHAO;
        }
        std::cout << "Esse tipo nao e valido. Tende de novo.\n";
    }
}

static TipoVaga lerTipoVaga()
{
    while (true)
    {
        int comando = lerInt("Tipo de vaga (0=Padrao/Comum, 1=Deficiente, 2=Idoso): ");
        if (comando == 0)
        {
            return TipoVaga::PADRAO;
        }
        else if (comando == 1)
        {
            return TipoVaga::DEFICIENTE;
        }
        else if (comando == 2)
        {
            return TipoVaga::IDOSO;
        }

        std::cout << " Esse tipo nao e valido. Tente de novo.\n";
    }
}

//--------------------Funções que pegam strings que correspondem aos enums de tipos
static std::string nomeTipoVeiculo(TipoVeiculo tipo)
{

    if (tipo == TipoVeiculo::CARRO)
    {
        return "Carro";
    }
    else if (tipo == TipoVeiculo::CAMINHAO)
    {
        return "Caminhao";
    }
    else if (tipo == TipoVeiculo::MOTO)
    {
        return "Moto";
    }

    return "desconhecido";
}

static std::string nomeTipoVaga(TipoVaga tipo)
{
    if (tipo == TipoVaga::DEFICIENTE)
    {
        return "deficiente";
    }
    else if (tipo == TipoVaga::IDOSO)
    {
        return "idoso";
    }
    else if (tipo == TipoVaga::PADRAO)
    {
        return "Padrao";
    }

    return "desconhecido";
}

static void criarVagas(Estacionamento &estacionamento)
{
    for (int i = 0; i < estacionamento.getVagasDeficiente(); i++)
        estacionamento.adicionarVaga(Vaga(TipoVaga::DEFICIENTE, TipoVeiculo::CARRO));
    for (int i = 0; i < estacionamento.getVagasPadrao(); i++)
        estacionamento.adicionarVaga(Vaga(TipoVaga::PADRAO, TipoVeiculo::CARRO));
    for (int i = 0; i < estacionamento.getVagasIdoso(); i++)
        estacionamento.adicionarVaga(Vaga(TipoVaga::IDOSO, TipoVeiculo::CARRO));
}

// Dado o tipo da vaga, encontra a primeira vaga livre desse tipo
static int encontrarVagaLivrePorTipo(const Estacionamento &estacionamento, TipoVaga tipo)
{
    const std::vector<Vaga> &vagas = estacionamento.getListaVagas();
    for (size_t i = 0; i < vagas.size(); i++)
    {
        if (vagas[i].getEstadoVaga() == EstadoVaga::LIVRE && vagas[i].getTipoVaga() == tipo)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static Tarifa *encontrarTarifa(std::vector<Tarifa> &tarifas, TipoVeiculo tipo)
{
    for (Tarifa &t : tarifas)
    {
        if (t.getTipoVeiculo() == tipo)
        {
            return &t;
        }
    }
    return nullptr;
}

// Edita configurações do estacionamento de acordo com a nova entrada do usuário
static void editarConfiguracoes(Estacionamento &est)
{
    int pisos = lerInt("Novo numero de pisos: ");
    int tol = lerInt("Nova tolerancia para saida (minutos): ");
    try
    {
        est.atualizarCadastro(pisos, tol);
        std::cout << "Configuracoes atualizadas (pisos=" << est.getPisos()
                  << ", tolerancia para saida=" << est.getTolerancia() << " min).\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

// Edita a quantidade de vagas por categoria e reconstroi as vagas do estacionamento.
static void editarDistribuicaoVagas(Estacionamento &est)
{
    std::cout << "Distribuicao atual -> Total: " << est.getTotalVagas()
              << " | Deficiente: " << est.getVagasDeficiente()
              << " | Padrao: " << est.getVagasPadrao()
              << " | Idoso: " << est.getVagasIdoso() << "\n\n";

    std::cout << "Atencao: so e possivel editar com TODAS as vagas livres "
              << "(sem veiculos estacionados nem reservas).\n\n";

    int vd = lerInt("Novas vagas para deficientes: ");
    int vi = lerInt("Novas vagas para idosos: ");
    int vp = lerInt("Novas vagas padrao: ");

    int total = vd + vi + vp;

    try
    {
        est.editarVagas(total, vd, vp, vi);
        std::cout << "\nVagas atualizadas -> Total: " << est.getTotalVagas()
                  << " | Deficiente: " << est.getVagasDeficiente()
                  << " | Padrao: " << est.getVagasPadrao()
                  << " | Idoso: " << est.getVagasIdoso() << "\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

static void cadastrarOuAlterarTarifa(std::vector<Tarifa> &tarifas)
{
    TipoVeiculo tipo = lerTipoVeiculo();
    double valor = lerDouble("Valor por hora (R$): ");
    try
    {
        Tarifa *existente = encontrarTarifa(tarifas, tipo);
        if (existente != nullptr)
        {
            existente->alterarTarifa(valor);
            std::cout << "Tarifa de " << nomeTipoVeiculo(tipo) << " alterada.\n";
        }
        else
        {
            tarifas.push_back(Tarifa(tipo, valor));
            std::cout << "Tarifa de " << nomeTipoVeiculo(tipo) << " cadastrada.\n";
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

static void listarTarifas(const std::vector<Tarifa> &tarifas)
{
    std::cout << "Tarifas cadastradas (R$/hora):\n";
    for (const Tarifa &t : tarifas)
    {
        std::cout << "  " << nomeTipoVeiculo(t.getTipoVeiculo()) << ": R$ "
                  << std::fixed << std::setprecision(2) << t.getValorPorHora() << "\n";
    }
}

// -------------------- registro de entrada de veiculos ---------------------------

static void registrarEntrada(Estacionamento &est, std::vector<Sessao> &sessoes)
{
    std::string placa = lerLinha("Placa: ");
    std::string modelo = lerLinha("Modelo: ");
    TipoVeiculo tv = lerTipoVeiculo();
    TipoVaga tvaga = lerTipoVaga();

    int indice = encontrarVagaLivrePorTipo(est, tvaga);
    if (indice < 0)
    {
        std::cout << "Nao ha vaga do tipo " << nomeTipoVaga(tvaga) << " disponivel.\n";
        return;
    }

    try
    {
        std::unique_ptr<Veiculo> veiculo(new Veiculo(placa, modelo, tv, tvaga));
        est.ocuparVaga(indice, *veiculo);

        Vaga *vagaPtr = const_cast<Vaga *>(&est.getVaga(indice));
        std::unique_ptr<TicketEstacionamento> ticket(
            new TicketEstacionamento(veiculo.get(), vagaPtr));

        std::cout << "Entrada registrada na vaga " << (indice + 1)
                  << " (" << nomeTipoVaga(tvaga) << ") as "
                  << ticket->getHorarioEntrada() << ".\n";

        sessoes.push_back(Sessao{indice, std::move(veiculo), std::move(ticket)});
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro ao registrar entrada: " << e.what() << "\n";
    }
}

// -------------------- registro de saida de veiculos ---------------------------

static void registrarSaida(Estacionamento &est,
                           std::vector<Sessao> &sessoes,
                           std::vector<Tarifa> &tarifas)
{
    std::string placa = lerLinha("Placa do veiculo que vai sair: ");
    if (placa.empty())
    {
        std::cout << "Placa invalida (vazia).\n";
        return;
    }

    for (size_t i = 0; i < sessoes.size(); i++)
    {
        if (!sessoes[i].veiculo->placaCorresponde(placa))
        {
            continue;
        }

        Tarifa *tarifa = encontrarTarifa(tarifas, sessoes[i].veiculo->getTipoVeiculo());
        if (tarifa == nullptr)
        {
            std::cout << "Nao ha tarifa cadastrada para esse tipo de veiculo.\n";
            return;
        }

        try
        {
            Pagamento pagamento(sessoes[i].ticket.get(), tarifa);

            long segParcial = sessoes[i].ticket->calcularTempoPermanencia();
            double parcial = pagamento.valorAteAgora();
            long tolSeg = static_cast<long>(est.getTolerancia()) * 60;
            double parcialMostrado = (segParcial <= tolSeg) ? 0.0 : parcial;

            std::cout << "Tempo ate agora: " << segParcial << " segundo(s).\n";
            std::cout << std::fixed << std::setprecision(2)
                      << "Valor a pagar: R$ " << parcialMostrado;
            if (segParcial <= tolSeg)
                std::cout << " (dentro da tolerancia para saida)";
            std::cout << "\n";

            int conf = lerInt("Confirmar pagamento e liberar saida? (1=Sim, 0=Nao): ");
            if (conf != 1)
            {
                std::cout << "Saida cancelada. Veiculo permanece estacionado.\n";
                return;
            }

            double valor = pagamento.calcularValorTotal(); // encerra o ticket
            long seg = sessoes[i].ticket->calcularTempoPermanencia();
            double valorFinal = (seg <= tolSeg) ? 0.0 : valor;

            est.liberarVaga(sessoes[i].indiceVaga);

            std::cout << std::fixed << std::setprecision(2)
                      << "Pagamento confirmado. Valor cobrado: R$ " << valorFinal << ".\n";
            std::cout << "Vaga " << (sessoes[i].indiceVaga + 1) << " liberada.\n";

            sessoes.erase(sessoes.begin() + i);
        }
        catch (const std::exception &e)
        {
            std::cout << "Erro ao registrar saida: " << e.what() << "\n";
        }
        return;
    }

    std::cout << "Nenhum veiculo com a placa '" << placa << "' esta estacionado.\n";
}

// -------------------- reserva e cancelamento de vagas ---------------------------

static void reservarVaga(Estacionamento &est)
{
    Relatorio(&est).gerarListaDeVagas();
    int num = lerInt("Numero da vaga para reservar: ");
    try
    {
        Vaga *v = const_cast<Vaga *>(&est.getVaga(num - 1));
        v->reservarVaga();
        std::cout << "Vaga " << num << " reservada.\n";
    }
    catch (const std::out_of_range &e)
    {
        std::cout << e.what() << std::endl;
    }
    catch (const std::logic_error &e)
    {
        std::cout << e.what() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

static void cancelarReserva(Estacionamento &est)
{
    int num = lerInt("Numero da vaga para cancelar a reserva: ");
    try
    {
        const Vaga &v = est.getVaga(num - 1);
        if (v.getEstadoVaga() != EstadoVaga::RESERVADA)
        {
            std::cout << "A vaga " << num << " nao esta reservada.\n";
            return;
        }
        est.liberarVaga(num - 1);
        std::cout << "Reserva da vaga " << num << " cancelada.\n";
    }
    catch (const std::out_of_range &e)
    {
        std::cout << e.what() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro: " << e.what() << "\n";
    }
}
// Funcao que consulta o veiculo pela placa
static void consultarVeiculo(std::vector<Sessao> &sessoes,
                             std::vector<Tarifa> &tarifas,
                             int toleranciaMin)
{
    std::string placa = lerLinha("Placa do veiculo: ");
    if (placa.empty())
    {
        std::cout << "Placa invalida (vazia).\n";
        return;
    }
    for (Sessao &s : sessoes)
    {
        if (s.veiculo->placaCorresponde(placa))
        {
            try
            {
                long seg = s.ticket->calcularTempoPermanencia();
                std::cout << "Veiculo " << placa << " esta na vaga " << (s.indiceVaga + 1) << ".\n";
                std::cout << "Tempo de permanencia: " << seg << " segundo(s).\n";

                Tarifa *tarifa = encontrarTarifa(tarifas, s.veiculo->getTipoVeiculo());
                if (tarifa != nullptr)
                {
                    Pagamento pagamento(s.ticket.get(), tarifa);
                    long tolSeg = static_cast<long>(toleranciaMin) * 60;
                    double mostrado = (seg <= tolSeg) ? 0.0 : pagamento.valorAteAgora();
                    std::cout << std::fixed << std::setprecision(2)
                              << "Valor parcial: R$ " << mostrado;
                    if (seg <= tolSeg)
                        std::cout << " (dentro da tolerancia para saida)";
                    std::cout << "\n";
                }
            }
            catch (const std::exception &e)
            {
                std::cout << "Nao foi possivel consultar os valores: " << e.what() << "\n";
            }

            return;
        }
    }
    std::cout << "Nenhum veiculo com a placa '" << placa << "' esta estacionado.\n";
}

// funcao auxiliar que exibe os dados do veiculo
static void exibirDadosVeiculo(std::vector<Sessao> &sessoes)
{
    std::string placa = lerLinha("Placa do veiculo: ");
    if (placa.empty())
    {
        std::cout << "Placa invalida (vazia).\n";
        return;
    }
    for (Sessao &s : sessoes)
    {
        if (s.veiculo->placaCorresponde(placa))
        {
            s.veiculo->exibirDados();
            return;
        }
    }
    std::cout << "Nenhum veiculo com a placa '" << placa << "' esta estacionado.\n";
}

// funcao auxiliar que exibe o menu de relatorios
static void menuRelatorios(Estacionamento &est,
                           std::vector<Sessao> &sessoes,
                           std::vector<Tarifa> &tarifas)
{
    bool voltar = false;
    while (!voltar)
    {
        limparTela();
        std::cout << " RELATORIOS E CONSULTAS\n"
                  << "1 - Relatorio do administrador\n"
                  << "2 - Relatorio do cliente\n"
                  << "3 - Listar todas as vagas\n"
                  << "4 - Listar vagas livres\n"
                  << "5 - Ocupacao por tipo de veiculo\n"
                  << "6 - Consultar veiculo por placa\n"
                  << "7 - Exibir dados de um veiculo\n"
                  << "0 - Voltar\n";
        int comando = lerInt("Escolha uma opcao: ");
        std::cout << "\n";

        if (comando == 1)
        {
            Relatorio(&est).gerarRelatorioAdministrador();
            pausar();
        }
        else if (comando == 2)
        {
            Relatorio(&est).gerarRelatorioCliente();
            pausar();
        }
        else if (comando == 3)
        {
            Relatorio(&est).gerarListaDeVagas();
            pausar();
        }
        else if (comando == 4)
        {
            Relatorio(&est).gerarListaDeVagasVazias();
            pausar();
        }
        else if (comando == 5)
        {
            Relatorio(&est).calcularPorcentagemOcupacaoPorTipo();
            pausar();
        }
        else if (comando == 6)
        {
            consultarVeiculo(sessoes, tarifas, est.getTolerancia());
            pausar();
        }
        else if (comando == 7)
        {
            exibirDadosVeiculo(sessoes);
            pausar();
        }
        else if (comando == 0)
        {
            voltar = true;
        }
        else
        {
            std::cout << "Opcao invalida.\n";
            pausar();
        }
    }
}
static void menuAdministrador(Estacionamento &est, std::vector<Tarifa> &tarifas)
{
    bool voltar = false;
    while (!voltar)
    {
        limparTela();
        std::cout << "--------- EDITAR ESTACIONAMENTO ---------\n"
                  << "1 - Editar pisos e tolerancia para saida\n"
                  << "2 - Editar distribuicao de vagas\n"
                  << "3 - Cadastrar/alterar tarifa\n"
                  << "4 - Listar tarifas\n"
                  << "0 - Voltar\n"
                  << "-----------------------------------------\n";
        int comando = lerInt("Escolha uma opcao: ");
        std::cout << "\n";

        if (comando == 1)
        {
            editarConfiguracoes(est);
            pausar();
        }
        else if (comando == 2)
        {
            editarDistribuicaoVagas(est);
            pausar();
        }
        else if (comando == 3)
        {
            cadastrarOuAlterarTarifa(tarifas);
            pausar();
        }
        else if (comando == 4)
        {
            listarTarifas(tarifas);
            pausar();
        }
        else if (comando == 0)
        {
            voltar = true;
        }
        else
        {
            std::cout << "Opcao invalida.\n";
            pausar();
        }
    }
}

static void imprimirMenu()
{
    std::cout << "=== Sistema de Estacionamento Inteligente - Grupo 17 ===\n\n"
              << "=============== MENU ===============\n"
              << "1 - Registrar entrada de veiculo\n"
              << "2 - Registrar saida de veiculo\n"
              << "3 - Reservar vaga\n"
              << "4 - Cancelar reserva de vaga\n"
              << "5 - Relatorios e consultas\n"
              << "6 - Editar estacionamento\n"
              << "0 - Sair\n"
              << "====================================\n";
}

int main()
{
    limparTela();
    std::cout << "=== Sistema de Estacionamento Inteligente - Grupo 17 ===\n\n";
    std::cout << "-- Cadastro inicial do estacionamento --\n";

    int total = lerInt("Numero total de vagas: ");
    while (total <= 0)
    {
        std::cout << "O numero total de vagas deve ser positivo. Tente novamente.\n";
        total = lerInt("Numero total de vagas: ");
    }

    int pisos = lerInt("Numero de pisos: ");
    while (pisos <= 0)
    {
        std::cout << "O numero de pisos deve ser positivo. Tente novamente.\n";
        pisos = lerInt("Numero de pisos: ");
    }

    int tolerancia = lerInt("Tolerancia para saida (minutos): ");
    while (tolerancia < 0)
    {
        std::cout << "A tolerancia para saida deve ser um valor positivo. Tente novamente.\n";
        tolerancia = lerInt("Tolerancia para saida (minutos): ");
    }

    int vd = lerInt("Vagas para deficientes: ");
    while (vd < 0)
    {
        std::cout << "O numero de vagas para deficientes deve ser um valor positivo. Tente novamente.\n";
        vd = lerInt("Vagas para deficientes: ");
    }
    int vi = lerInt("Vagas para idosos: ");
    while (vi < 0)
    {
        std::cout << "O numero de vagas para idosos deve ser um valor positivo. Tente novamente.\n";
        vi = lerInt("Vagas para idosos: ");
    }

    int vp = total - vd - vi;
    while (vp < 0)
    {
        std::cout << "Erro: a soma de vagas para deficientes e idosos excede o total. Tente novamente.\n";
        vd = lerInt("Vagas para deficientes: ");
        vi = lerInt("Vagas para idosos: ");
        vp = total - vd - vi;
    }

    try
    {
        Estacionamento est(total, pisos, tolerancia, vd, vp, vi);
        criarVagas(est);

        std::vector<Tarifa> tarifas;
        tarifas.push_back(Tarifa(TipoVeiculo::CARRO, 10.0));
        tarifas.push_back(Tarifa(TipoVeiculo::MOTO, 5.0));
        tarifas.push_back(Tarifa(TipoVeiculo::CAMINHAO, 20.0));

        std::vector<Sessao> sessoes;

        bool rodando = true;
        while (rodando)
        {
            limparTela();
            imprimirMenu();
            int comando = lerInt("Escolha uma opcao: ");
            std::cout << "\n";
            try
            {
                if (comando == 1)
                {
                    registrarEntrada(est, sessoes);
                    pausar();
                }
                else if (comando == 2)
                {
                    registrarSaida(est, sessoes, tarifas);
                    pausar();
                }
                else if (comando == 3)
                {
                    reservarVaga(est);
                    pausar();
                }
                else if (comando == 4)
                {
                    cancelarReserva(est);
                    pausar();
                }
                else if (comando == 5)
                {
                    menuRelatorios(est, sessoes, tarifas);
                }
                else if (comando == 6)
                {
                    menuAdministrador(est, tarifas);
                }
                else if (comando == 0)
                {
                    rodando = false;
                }
                else
                {
                    std::cout << "Opcao invalida.\n";
                    pausar();
                }
            }
            catch (const std::exception &e)
            {
                std::cout << "Ocorreu um erro inesperado: " << e.what() << "\n";
                pausar();
            }
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "Erro ao configurar o estacionamento: " << e.what() << "\n";
        return 1;
    }

    limparTela();
    std::cout << "Encerrando o sistema.\n";
    return 0;
}