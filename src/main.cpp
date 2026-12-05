// A3 - Sistema da Garagem
// Ordem: estoque (1), pesquisa (3 dentro do estoque), compradores (9),
// calculadora (4), venda (6), historico (7).
// Os comentarios ALTERADO indicam o que precisou mudar para juntar as partes.

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cmath>
#include <cctype>
#include <sstream>
#include <clocale>
#include <limits>

using namespace std;

// ALTERADO - Leitura em comum. Le uma linha por vez, aceita ponto ou virgula
// nos valores e devolve false se a entrada terminar.
bool LerInteiro(int &numero) {
    string linha;
    while (getline(cin, linha)) {
        istringstream entrada(linha);
        char sobra;
        int lido;
        if ((entrada >> lido) && !(entrada >> sobra)) {
            numero = lido;
            return true;
        }
        cout << "Digite um numero inteiro: ";
    }
    return false;
}

bool LerValor(double &valor) {
    string linha;
    while (getline(cin, linha)) {
        for (size_t i = 0; i < linha.size(); i++) {
            if (linha[i] == ',') {
                linha[i] = '.';
            }
        }
        istringstream entrada(linha);
        char sobra;
        double lido;
        if ((entrada >> lido) && !(entrada >> sobra) && isfinite(lido) && lido >= 0) {
            valor = lido;
            return true;
        }
        cout << "Digite um valor valido em reais: ";
    }
    return false;
}

// 1. Garagem e estoque - base original do grupo, A3-0911.cpp.txt
struct Carro {
    string nome;
    int marca;
    double preco;
    int quilometragem;
    double tabelaFipe;
    bool temLeilao;
    int quantidadeDonos;
};

typedef Carro TipoCarro;

//Parte do Miguel - Registro de vendas
struct Venda {
    string nomeCliente;
    string dataVenda;
    string metododePagamento;
    string modeloCarro;
    double valorVenda;
    double lucro;
    // ALTERADO - Dados do comprador e do pagamento para o recibo.
    string cpf;
    long double valorFinal;
};

typedef Venda TipoVenda;
//Fim parte do Miguel - Registro de vendas

void preencherLista(TipoCarro carros[], int &total) {
    TipoCarro base[15] = {
        {"Fiat Uno", 1, 15000.00, 85000, 18000.00, false, 2},
        {"Fiat Palio", 1, 18500.00, 72000, 21000.00, false, 1},
        {"Fiat Argo", 1, 45000.00, 48000, 49000.00, false, 1},
        {"Ford Ka", 2, 20000.00, 95000, 22000.00, true, 3},
        {"Ford Fiesta", 2, 25000.00, 68000, 27000.00, false, 2},
        {"Ford Focus", 2, 40000.00, 78000, 43000.00, false, 2},
        {"Renault Clio", 3, 12000.00, 110000, 14000.00, false, 3},
        {"Renault Sandero", 3, 22000.00, 65000, 24000.00, false, 1},
        {"Renault Duster", 3, 55000.00, 52000, 59000.00, true, 2},
        {"VW Gol", 4, 19000.00, 90000, 21000.00, false, 2},
        {"VW Polo", 4, 50000.00, 35000, 53000.00, false, 1},
        {"VW Golf", 4, 75000.00, 60000, 79000.00, true, 3},
        {"Peugeot 208", 5, 48000.00, 42000, 51000.00, false, 1},
        {"Peugeot 308", 5, 52000.00, 58000, 55000.00, false, 2},
        {"Peugeot 2008", 5, 65000.00, 39000, 68000.00, false, 1}
    };

    total = 15;

    for (int i = 0; i < total; i++) {
        carros[i] = base[i];
    }
}

TipoCarro lerCarro() {
    TipoCarro carro{};

    cout << "\nDigite o nome do carro: ";
    if (!getline(cin, carro.nome)) {
        return carro;
    }

    cout << " --- 1 - FIAT ---\n";
    cout << " --- 2 - FORD ---\n";
    cout << " --- 3 - RENAULT ---\n";
    cout << " --- 4 - VOLKSWAGEN ---\n";
    cout << " --- 5 - PEUGEOT ---\n";
    cout << " --- 6 - OUTRAS MARCAS ---\n";

    cout << "Digite a marca do carro (1-6): ";
    // ALTERADO - A marca e o preco sao conferidos antes de inserir.
    if (!LerInteiro(carro.marca)) {
        return carro;
    }
    while (carro.marca < 1 || carro.marca > 6) {
        cout << "Digite uma marca de 1 a 6: ";
        if (!LerInteiro(carro.marca)) {
            return carro;
        }
    }

    cout << "Digite o preco do carro: ";
    if (!LerValor(carro.preco)) {
        return carro;
    }

    carro.quilometragem = -1;
    carro.tabelaFipe = -1;
    carro.temLeilao = false;
    carro.quantidadeDonos = -1;

    return carro;
}

void InserirCarro(TipoCarro carros[], int &numCarros, TipoCarro carroNovo) {
    if (numCarros < 100) {
        carros[numCarros] = carroNovo;

        numCarros++;
        cout << "Carro inserido com sucesso!\n";
    } else {
        cout << "Limite de carros atingido!\n";
    }
}

void BuscarCarro(TipoCarro carros[], int numCarros) {
    string nomeBusca;
    cout << "Qual o nome exato do carro que deseja buscar? ";
    getline(cin, nomeBusca);

    bool achou = false;

    for (int i = 0; i < numCarros; i++) {
        if (carros[i].nome == nomeBusca) {
            cout << "Carro: " << carros[i].nome
                 << " | Marca: " << carros[i].marca
                 << " | Preco: " << carros[i].preco << "\n";
            achou = true;
        }
    }

    if (achou == false) {
        cout << "Carro nao encontrado na lista.\n";
    }
}

void ListarCarros(TipoCarro carros[], int numCarros) {
    cout << "\nLista de carros:\n";
    if (numCarros == 0) {
        cout << "Nenhum carro no estoque.\n";
    }

    for (int i = 0; i < numCarros; i++) {
        cout << i << " - " << carros[i].nome
             << " (Marca " << carros[i].marca << ") R$ "
             << carros[i].preco << "\n";
    }
}

void RemoverCarro(TipoCarro carros[], int &numCarros) {// Função para remover um carro da lista
    int posicao;
    if (numCarros == 0) {
        return;
    }
    cout << "Digite o numero do carro que quer remover (ou -1 para cancelar): ";
    if (!LerInteiro(posicao) || posicao == -1) {
        return;
    }

    if (posicao >= 0 && posicao < numCarros) {
        // Puxa todos os carros da frente uma casa para tras
        for (int i = posicao; i < numCarros - 1; i++) {
            carros[i] = carros[i + 1];
        }

        numCarros = numCarros - 1;
        cout << "Carro removido com sucesso!\n";
    } else {
        cout << "Posicao invalida! Nao foi possivel remover.\n";
    }
}

void AlterarPreco(TipoCarro carros[], int numCarros) {
    int posicao;
    if (numCarros == 0) {
        return;
    }
    cout << "Digite o numero do carro que deseja mudar o preco (ou -1 para cancelar): ";
    if (!LerInteiro(posicao) || posicao == -1) {
        return;
    }

    if (posicao >= 0 && posicao < numCarros) {
        cout << "O preco atual do " << carros[posicao].nome
             << " e R$ " << carros[posicao].preco << "\n";

        cout << "Digite o novo preco: ";
        if (!LerValor(carros[posicao].preco)) {
            return;
        }

        cout << "Preco atualizado com sucesso!\n";
    } else {
        cout << "Posicao invalida!\n";
    }
}

// 2. Filtros de Arthur - Parte Arthur Pesquisa.cpp
// A ficha tecnica continua no formato do A3-0911.cpp.txt.
// ALTERADO - Os dois filtros por nome e os dois filtros por preco ficam juntos.
string ParaMinusculo(string texto) {
    for (size_t i = 0; i < texto.length(); i++) {
        texto[i] = static_cast<char>(tolower(static_cast<unsigned char>(texto[i])));
    }
    return texto;
}

void PesquisarCarros(TipoCarro carros[], int totalCarros) {
    int opcao;
    int marcaBusca = 0;
    string pesquisa;
    double precoMaximo = 0;
    double precoMinimo = 0;
    bool encontrou = false;

    cout << "\n===== PESQUISAR CARROS =====\n";
    cout << "1 - Pesquisar pelo nome\n";
    cout << "2 - Pesquisar pela marca\n";
    cout << "3 - Pesquisar pelo preco maximo\n";
    cout << "4 - Pesquisar pelo nome completo\n";
    cout << "5 - Pesquisar por faixa de precos\n";
    cout << "0 - Voltar\n";
    cout << "Escolha uma opcao: ";

    if (!LerInteiro(opcao) || opcao == 0) {
        return;
    }

    if (opcao == 1 || opcao == 4) {
        cout << "Digite o nome ou parte do nome: ";
        if (!getline(cin, pesquisa)) {
            return;
        }
        if (opcao == 4) {
            pesquisa = ParaMinusculo(pesquisa);
        }
    }
    else if (opcao == 2) {
        cout << " --- 1 - FIAT ---\n";
        cout << " --- 2 - FORD ---\n";
        cout << " --- 3 - RENAULT ---\n";
        cout << " --- 4 - VOLKSWAGEN ---\n";
        cout << " --- 5 - PEUGEOT ---\n";
        cout << " --- 6 - OUTRAS MARCAS ---\n";
        cout << "Digite a marca (1 a 6): ";
        if (!LerInteiro(marcaBusca)) {
            return;
        }
        if (marcaBusca < 1 || marcaBusca > 6) {
            cout << "Marca invalida!\n";
            return;
        }
    }
    else if (opcao == 3 || opcao == 5) {
        if (opcao == 5) {
            cout << "Digite o preco minimo: R$ ";
            if (!LerValor(precoMinimo)) {
                return;
            }
        }
        cout << "Digite o preco maximo: R$ ";
        if (!LerValor(precoMaximo)) {
            return;
        }
        if (precoMaximo < precoMinimo) {
            cout << "O preco maximo deve ser igual ou maior que o minimo.\n";
            return;
        }
    }
    else {
        cout << "Opcao invalida!\n";
        return;
    }

    for (int i = 0; i < totalCarros; i++) {
        bool corresponde = false;

        if (opcao == 1 &&
            carros[i].nome.find(pesquisa) != string::npos) {
            corresponde = true;
        }
        else if (opcao == 2 &&
                 carros[i].marca == marcaBusca) {
            corresponde = true;
        }
        else if (opcao == 4 &&
                 ParaMinusculo(carros[i].nome) == pesquisa) {
            corresponde = true;
        }
        else if ((opcao == 3 || opcao == 5) &&
                 carros[i].preco >= precoMinimo && carros[i].preco <= precoMaximo) {
            corresponde = true;
        }

        if (corresponde) {
            cout << "\n========== FICHA TECNICA ==========\n";
            cout << "Carro: " << carros[i].nome << "\n";
            cout << "Marca: " << carros[i].marca << "\n";

            cout << fixed << setprecision(2);
            cout << "Preco anunciado: R$ "
                 << carros[i].preco << "\n";

            if (carros[i].quilometragem >= 0) {
                cout << "Quilometragem: "
                     << carros[i].quilometragem << " km\n";
            } else {
                cout << "Quilometragem: Nao informada\n";
            }

            if (carros[i].tabelaFipe >= 0) {
                cout << "Tabela FIPE: R$ "
                     << carros[i].tabelaFipe << "\n";
            } else {
                cout << "Tabela FIPE: Nao informada\n";
            }

            cout << "Historico de leilao: ";

            if (carros[i].quantidadeDonos == -1) {
                cout << "Nao informado\n";
            } else if (carros[i].temLeilao) {
                cout << "Sim\n";
            } else {
                cout << "Nao\n";
            }

            if (carros[i].quantidadeDonos >= 0) {
                cout << "Quantidade de donos anteriores: "
                     << carros[i].quantidadeDonos << "\n";

                if (carros[i].quantidadeDonos == 0) {
                    cout << "Situacao: Primeiro dono\n";
                }
                else if (carros[i].quantidadeDonos == 1) {
                    cout << "Situacao: Segundo dono\n";
                }
                else {
                    cout << "Situacao: "
                         << carros[i].quantidadeDonos + 1
                         << "o dono\n";
                }
            } else {
                cout << "Quantidade de donos: Nao informada\n";
            }

            cout << "===================================\n";
            encontrou = true;
        }
    }

    if (!encontrou) {
        cout << "\nNenhum carro encontrado!\n";
    }
}

// 3. Cadastro de comprador - Arthur, A3.ARTHUR.txt
// ALTERADO - O cadastro retorna ao menu e a consulta usa o mesmo vetor.
// DADOS DO COMPRADOR //
struct Comprador {
    string nome;
    string cpf;
    string endereco;
    string telefone;
    float renda;
};

// CONTROLE DO MÓDULO DE COMPRADORES //
Comprador listaCompradores[100];
int quantidadeCompradores = 0;

// CADASTRAR NOVO COMPRADOR //
void cadastrarComprador() {
    if (quantidadeCompradores < 100) {
        cout << "\n--- CADASTRO DE COMPRADOR ---\n";
        cout << "Nome do cliente: ";
        if (!getline(cin, listaCompradores[quantidadeCompradores].nome)) {
            return;
        }

        cout << "CPF: ";
        if (!getline(cin, listaCompradores[quantidadeCompradores].cpf)) {
            return;
        }

        cout << "Endereco: ";
        if (!getline(cin, listaCompradores[quantidadeCompradores].endereco)) {
            return;
        }

        cout << "Telefone: ";
        if (!getline(cin, listaCompradores[quantidadeCompradores].telefone)) {
            return;
        }

        cout << "Renda Mensal (R$): ";
        double renda;
        if (!LerValor(renda)) {
            return;
        }
        if (renda > numeric_limits<float>::max()) {
            cout << "Renda fora do limite.\n";
            return;
        }
        listaCompradores[quantidadeCompradores].renda = static_cast<float>(renda);

        quantidadeCompradores = quantidadeCompradores + 1;

        cout << "\nCliente cadastrado com sucesso!\n";
        cout << "Muito obrigado pelo seu cadastro!\n";
    } else {
        cout << "Erro: Lista de cadastro cheia!\n";
    }
}

void listarCompradores() {
    for (int i = 0; i < quantidadeCompradores; i++) {
        cout << i + 1 << " - " << listaCompradores[i].nome
             << " (CPF " << listaCompradores[i].cpf << ")\n";
    }
}

void consultarCompradores() {
    if (quantidadeCompradores == 0) {
        cout << "Nenhum comprador cadastrado.\n";
        return;
    }

    listarCompradores();
    int numero;
    cout << "Digite o numero do comprador (ou 0 para voltar): ";
    if (!LerInteiro(numero) || numero == 0) {
        return;
    }
    if (numero < 1 || numero > quantidadeCompradores) {
        cout << "Comprador invalido!\n";
        return;
    }
    Comprador comprador = listaCompradores[numero - 1];
    cout << "\n--- DADOS DO COMPRADOR ---\n";
    cout << "Nome: " << comprador.nome << "\n";
    cout << "CPF: " << comprador.cpf << "\n";
    cout << "Endereco: " << comprador.endereco << "\n";
    cout << "Telefone: " << comprador.telefone << "\n";
    cout << "Renda Mensal: R$ " << comprador.renda << "\n";
}

// MENU DO COMPRADOR
void menuCompradores() {
    int opcao = 0;
    do {
        cout << "\n--- MENU DO COMPRADOR ---\n";
        cout << "1 - Cadastro\n";
        cout << "2 - Consultar compradores\n";
        cout << "0 - Voltar\n";
        cout << "Escolha uma opcao: ";
        if (!LerInteiro(opcao)) {
            return;
        }

        if (opcao == 1) {
            cadastrarComprador();
        }
        else if (opcao == 2) {
            consultarCompradores();
        }
        else if (opcao != 0) {
            cout << "Opcao invalida!\n";
        }
    } while (opcao != 0 && cin);
}

// 4. Calculadora de A3-0911.cpp.txt
// ALTERADO - A entrada e o numero de parcelas sao conferidos nos tres bancos.
bool LerDadosFinanciamento(double preco, double &Entrada, int &n) {
    cout << "Entrada: ";
    if (!LerValor(Entrada)) {
        return false;
    }
    while (Entrada > preco) {
        cout << "A entrada deve ser menor ou igual ao preco. Digite novamente: ";
        if (!LerValor(Entrada)) {
            return false;
        }
    }

    cout << "Numero de Parcelas: ";
    if (!LerInteiro(n)) {
        return false;
    }
    while (n <= 0) {
        cout << "Quantidade invalida! Digite novamente: ";
        if (!LerInteiro(n)) {
            return false;
        }
    }
    return true;
}

//*CALCULADORA - Kleberson Garbazza

void CalculadoraCompra(TipoCarro carros[], int totalCarros) {

    string pesquisa;
    string carroCalcular;
    double precoCalcular; // ALTERADO - Preserva os centavos do preco.
    int opcao;
    bool encontrou = false;

    cout << "\n===== CALCULADORA DE COMPRA =====\n";

    //*Pesquisa de carro

    cout << "\n=== PESQUISAR CARROS ===\n";

    cout << "Digite o nome do carro: ";
    if (!getline(cin, pesquisa)) {
        return;
    }

    // ALTERADO - Se houver mais de um modelo, escolha um para simular.
    int posicao = -1;
    int achados = 0;
    pesquisa = ParaMinusculo(pesquisa);
    for (int i = 0; i < totalCarros; i++) {
        if (ParaMinusculo(carros[i].nome).find(pesquisa) != string::npos) {
            cout << i << " - " << carros[i].nome << " | R$ " << carros[i].preco << "\n";
            posicao = i;
            achados++;
        }
    }
    if (achados > 1) {
        cout << "Digite o numero do carro (ou -1 para cancelar): ";
        if (!LerInteiro(posicao) || posicao == -1) {
            return;
        }
        while (posicao < 0 || posicao >= totalCarros ||
               ParaMinusculo(carros[posicao].nome).find(pesquisa) == string::npos) {
            cout << "Escolha um numero da lista (ou -1 para cancelar): ";
            if (!LerInteiro(posicao) || posicao == -1) {
                return;
            }
        }
    }

    for (int i = 0; i < totalCarros; i++) {

        bool corresponde = false;

        if (i == posicao) {
                corresponde = true;
        }
        if (corresponde) {
            cout << "\n========== CARRO ENCONTRADO ==========\n";
            cout << "Carro: " << carros[i].nome << endl;

            cout << fixed << setprecision(2);
            cout << "Preco anunciado: R$ " << carros[i].preco << endl;

            carroCalcular = carros[i].nome;
            precoCalcular = carros[i].preco;

            encontrou = true;

            //* Calculadora

            cout << "\n===== OPCOES DE COMPRA =====\n";
            cout << "1 - A Vista\n";
            cout << "2 - Financiamento\n";
            cout << "Escolha uma opcao: ";

            if (!LerInteiro(opcao)) {
                return;
            }

            if (opcao != 1 && opcao != 2) {
                cout << "Opcao invalida!\n";
                return;
            }
            if (opcao == 1) {
                double valorAVista = precoCalcular - (precoCalcular * 0.05);

                cout << "\n=== COMPRA A VISTA ===\n";
                cout << "Nome do carro: " << carroCalcular << endl;
                cout << "Valor do carro: " << precoCalcular << endl;
                cout << "Desconto: 5%" << endl;
                cout << "Valor com desconto: " << valorAVista << endl;
            }
            else if (opcao == 2) {
                long double valorParcela;
                double Entrada;
                long double PV;
                long double it;
                int n;

                cout << "\n===== FINANCIAMENTO =====\n";

                cout << "\n=== ESCOLHA O BANCO ===\n";
                cout << "1 - Caixa Economica\n";
                cout << "2 - Santander\n";
                cout << "3 - Itau\n";
                cout << "Escolha uma opcao: ";
                if (!LerInteiro(opcao)) {
                    return;
                }
                while (opcao < 1 || opcao > 3) {
                    cout << "Banco invalido! Digite novamente: ";
                    if (!LerInteiro(opcao)) {
                        return;
                    }
                }

                if (opcao == 1){
                    it = 0.0101L;
                    cout << "\n== CAIXA ==\n";
                    if (!LerDadosFinanciamento(precoCalcular, Entrada, n)) {
                        return;
                    }
                    PV = static_cast<long double>(precoCalcular) - Entrada;
                    valorParcela = PV * (it / (1 - pow(1 + it, -n)));

                    cout << "\n= RESULTADO SIMULACAO =\n";

                    cout << "Nome do carro: " << carroCalcular << endl;
                    cout << "Valor anunciado: " << precoCalcular << endl;
                    cout << "Banco escolhido: Caixa Economica" << endl;
                    cout << "Entrada: " << Entrada << endl;
                    cout << "Número de parcelas: " << n << endl;
                    cout << "Valor da parcela: " << valorParcela << endl;

                }
                else if(opcao == 2){
                    it = 0.0185L;
                    cout << "\n== SANTANDER ==\n";
                    if (!LerDadosFinanciamento(precoCalcular, Entrada, n)) {
                        return;
                    }
                    PV = static_cast<long double>(precoCalcular) - Entrada;
                    valorParcela = PV * (it / (1 - pow(1 + it, -n)));

                    cout << "\n= RESULTADO SIMULACAO =\n";

                    cout << "Nome do carro: " << carroCalcular << endl;
                    cout << "Valor anunciado: " << precoCalcular << endl;
                    cout << "Banco escolhido: Santander" << endl;
                    cout << "Entrada: " << Entrada << endl;
                    cout << "Número de parcelas: " << n << endl;
                    cout << "Valor da parcela: " << valorParcela << endl;

                }
                else if(opcao == 3){
                    it = 0.0194L;
                    cout << "\n== ITAU ==\n";
                    if (!LerDadosFinanciamento(precoCalcular, Entrada, n)) {
                        return;
                    }
                    PV = static_cast<long double>(precoCalcular) - Entrada;
                    valorParcela = PV * (it / (1 - pow(1 + it, -n)));

                    cout << "\n= RESULTADO SIMULACAO =\n";

                    cout << "Nome do carro: " << carroCalcular << endl;
                    cout << "Valor anunciado: " << precoCalcular << endl;
                    cout << "Banco escolhido: Itau" << endl;
                    cout << "Entrada: " << Entrada << endl;
                    cout << "Número de parcelas: " << n << endl;
                    cout << "Valor da parcela: " << valorParcela << endl;

                }

            }
        }
    }

    if (!encontrou) {
        cout << "\nNenhum carro encontrado!\n";
    }

}

// Pagamento e confirmacao - A3_Marano_Manoel.txt
// ALTERADO - O main de A3_Marano_Manoel.txt recebe os dados da venda.
bool ConfirmarPagamento(const string& nomeComprador, const string& cpf,
                        const string& modeloCarro, double valorCarro,
                        string& metodoPagamento, long double& valorFinal) {
    // Dados do pagamento
    long double valorParcela = 0.0L;
    long double taxaJuros = 0.0L;
    double entrada;
    int opcao;
    int parcelas;
    int banco;
    int confirmar;

    // ALTERADO - As leituras abaixo retornam se a entrada for encerrada.
    // Menu de pagamento
    while (true){

        cout << "\n===== FORMAS DE PAGAMENTO =====\n";
        cout << "1 - PIX\n";
        cout << "2 - Dinheiro\n";
        cout << "3 - Cartao a vista\n";
        cout << "4 - Financiamento\n";
        cout << "Escolha: ";

        if (!LerInteiro(opcao)) {
            return false;
        }

        if (opcao >= 1 && opcao <= 4) {
            break;
        }

        cout << "Opcao invalida! Tente novamente.\n";
    }

    // ALTERADO - Calcular o desconto em centavos arredonda meio centavo para cima.
    const long double centavos = round(static_cast<long double>(valorCarro) * 100.0L);

    // Processar pagamento
    switch (opcao) {

        case 1:
            metodoPagamento = "PIX";
            valorFinal = round(centavos * 95.0L / 100.0L) / 100.0L;
            break;

        case 2:
            metodoPagamento = "DINHEIRO";
            valorFinal = round(centavos * 95.0L / 100.0L) / 100.0L;
            break;

        case 3:
            metodoPagamento = "CARTAO A VISTA";
            valorFinal = round(centavos * 90.0L / 100.0L) / 100.0L;
            break;

        case 4:

            metodoPagamento = "FINANCIAMENTO";

            cout << "\nEscolha o banco:\n";
            cout << "1 - Caixa\n";
            cout << "2 - Santander\n";
            cout << "3 - Itau\n";
            if (!LerInteiro(banco)) {
                return false;
            }

            while (banco < 1 || banco > 3) {
                cout << "Banco invalido! Digite novamente: ";
                if (!LerInteiro(banco)) {
                    return false;
                }
            }

            switch (banco) {

                case 1:
                    taxaJuros = 0.0101L;
                    break;

                case 2:
                    taxaJuros = 0.0185L;
                    break;

                case 3:
                    taxaJuros = 0.0194L;
                    break;
            }

            // ALTERADO - A entrada da calculadora original tambem vale na venda.
            cout << "Entrada (R$), ou 0 para financiar tudo: ";
            if (!LerValor(entrada)) {
                return false;
            }

            while (entrada > valorCarro) {
                cout << "A entrada deve ser menor ou igual ao valor do carro. Digite novamente: ";
                if (!LerValor(entrada)) {
                    return false;
                }
            }

            cout << "Quantidade de parcelas: ";
            if (!LerInteiro(parcelas)) {
                return false;
            }

            while (parcelas <= 0) {
                cout << "Quantidade invalida! Digite novamente: ";
                if (!LerInteiro(parcelas)) {
                    return false;
                }
            }

            // ALTERADO - A potencia negativa evita estouro com muitas parcelas.
            valorParcela = (static_cast<long double>(valorCarro) - entrada) *
                (taxaJuros / (1.0L - pow(1.0L + taxaJuros, -parcelas)));

            valorFinal = entrada + valorParcela * parcelas;
            break;
    }

    if (!isfinite(valorFinal)) {
        cout << "O valor calculado excede o limite do programa.\n";
        return false;
    }

    // Resumo da compra
    cout << fixed << setprecision(2);

    if (opcao == 4) {
        cout << "\nValor da parcela: R$ "
             << valorParcela << endl;

        cout << "Total financiado: R$ "
             << valorParcela * parcelas << endl;
    }

    cout << "\n===== RESUMO DA COMPRA =====\n";

    cout << "Comprador: " << nomeComprador << endl;
    cout << "CPF: " << cpf << endl;
    cout << "Veiculo: " << modeloCarro << endl;
    cout << "Valor original: R$ " << valorCarro << endl;
    cout << "Pagamento: " << metodoPagamento << endl;
    cout << "Valor final: R$ " << valorFinal << endl;

    // Confirmacao
    cout << "\nDeseja confirmar a compra?\n";
    cout << "1 - Sim\n";
    cout << "2 - Nao\n";
    if (!LerInteiro(confirmar)) {
        return false;
    }

    while (confirmar != 1 && confirmar != 2) {
        cout << "Opcao invalida! Digite 1 ou 2: ";
        if (!LerInteiro(confirmar)) {
            return false;
        }
    }

    // ALTERADO - RealizarVenda atualiza o estoque e mostra o sucesso ao confirmar.
    if (confirmar == 1) {
        return true;
    }
    else {
        cout << "\nCOMPRA CANCELADA!\n";
        return false;
    }
}

// 5. Parte do Miguel - Realizar venda
// ALTERADO - A venda usa o comprador de Arthur e o pagamento do outro anexo.
// O estoque e o historico so mudam depois de confirmar.
void RealizarVenda (TipoCarro carros[], int &numCarros, TipoVenda historico[], int &totalVendas) {
    int posicao;

    cout << "\n=====REALIZAR A VENDA DO VEICULO=====\n";

    if (totalVendas == 100) {
        cout << "Limite de vendas atingido!\n";
        return;
    }
    ListarCarros(carros, numCarros);
    if (numCarros == 0) {
        return;
    }

    cout << "\n Digite o numero do carro que sera vendido (ou -1 para cancelar): ";
    if (!LerInteiro(posicao)) {
        return;
    }

    if (posicao >= 0 && posicao < numCarros) {
        TipoVenda venda{};
        int comprador = 0;
        cout << "\n--- DADOS DO CLIENTE ---\n";
        if (quantidadeCompradores > 0) {
            listarCompradores();
            cout << "0 - Informar nome e CPF; -1 - Cancelar: ";
            if (!LerInteiro(comprador) || comprador == -1) {
                return;
            }
            if (comprador < 0 || comprador > quantidadeCompradores) {
                cout << "Comprador invalido!\n";
                return;
            }
        }
        if (comprador == 0) {
            cout << "Nome do comprador: ";
            if (!getline(cin, venda.nomeCliente)) {
                return;
            }
            cout << "CPF: ";
            if (!getline(cin, venda.cpf)) {
                return;
            }
        } else {
            venda.nomeCliente = listaCompradores[comprador - 1].nome;
            venda.cpf = listaCompradores[comprador - 1].cpf;
        }

        cout << "Data da venda (ex: 07/11/2026): ";
        if (!getline(cin, venda.dataVenda)) {
            return;
        }

        venda.modeloCarro = carros[posicao].nome;
        venda.valorVenda = carros[posicao].preco;

        if (!ConfirmarPagamento(venda.nomeCliente, venda.cpf, venda.modeloCarro,
                                 venda.valorVenda, venda.metododePagamento, venda.valorFinal)) {
            return;
        }

        venda.lucro = carros[posicao].preco * 0.20;
        historico[totalVendas] = venda;

        for (int i = posicao; i < numCarros - 1; i++) {
            carros[i] = carros[i + 1];
        }

        numCarros = numCarros - 1;
        totalVendas = totalVendas + 1;

        cout << "\nCOMPRA REALIZADA COM SUCESSO! Recibo no historico e estoque atualizado.\n";
    }
    else {
        cout << "Operacao cancelada ou posicao invalida.\n";
    }
}

//Fim parte do Miguel - Realizar venda

//Parte do Miguel - Historico de Vendas e Caixa
void HistoricoVendas(TipoVenda historico[], int totalVendas) {
    cout << "\n===== HISTORICO DE VENDAS E CAIXA =====\n";

    if (totalVendas == 0) {
        cout << "Nenhuma venda foi realizada ainda.\n";
        return;
    }

    double lucroTotal = 0;

    for (int i = 0; i < totalVendas; i++) {
        cout << "\n--- RECIBO " << i + 1 << " ---\n";
        cout << "Cliente: " << historico[i].nomeCliente << "\n";
        cout << "CPF: " << historico[i].cpf << "\n";
        cout << "Data: " << historico[i].dataVenda << "\n";
        cout << "Veiculo: " << historico[i].modeloCarro << "\n";
        cout << "Pagamento: " << historico[i].metododePagamento << "\n";

        cout << fixed << setprecision(2);
        cout << "Valor anunciado: R$ " << historico[i].valorVenda << "\n";
        cout << "Valor final da compra: R$ " << historico[i].valorFinal << "\n";

        cout << "Lucro da Garagem (20%): R$ " << historico[i].valorVenda * 0.20 << "\n";

        lucroTotal = lucroTotal + (historico[i].valorVenda * 0.20);
    }

    cout << "\n=======================================\n";
    cout << "LUCRO TOTAL DA GARAGEM: R$ " << lucroTotal << "\n";
    cout << "=======================================\n";
}

//Fim parte do Miguel - Historico de Vendas e Caixa

// 6. Menus
// ALTERADO - As opcoes de 1 a 4 ficam junto da lista de carros.
void MenuEstoque(TipoCarro frota[], int &totalCarros) {
    int opcao = 0;

    do {
        ListarCarros(frota, totalCarros);
        cout << "\n--- MENU DO ESTOQUE ---\n";
        cout << "1. Adicionar carro novo\n";
        cout << "2. Pesquisar carros e ficha tecnica\n";
        cout << "3. Mudar o preco de um carro\n";
        cout << "4. Remover carro\n";
        cout << "0. Voltar\n";
        cout << "Opcao: ";

        if (!LerInteiro(opcao)) {
            return;
        }

        if (opcao == 1) {
            if (totalCarros < 100) {
                TipoCarro novo = lerCarro();
                if (cin) {
                    InserirCarro(frota, totalCarros, novo);
                }
            } else {
                cout << "Limite de carros atingido!\n";
            }
        } else if (opcao == 2) {
            PesquisarCarros(frota, totalCarros);
        } else if (opcao == 3) {
            AlterarPreco(frota, totalCarros);
        } else if (opcao == 4) {
            RemoverCarro(frota, totalCarros);
        } else if (opcao != 0) {
            cout << "Opcao invalida. Tente de novo.\n";
        }
    } while (opcao != 0 && cin);
}

// ALTERADO - O menu principal usa as opcoes de 1 a 5 e 0 para sair.
int main() {
    setlocale(LC_ALL, "portuguese");

    TipoCarro frota[100];
    int totalCarros = 0;

    //Parte do Miguel - Vetor de vendas
    TipoVenda historico[100];
    int totalVendas = 0;
    // Fim parte do Miguel - Vetor de vendas

    preencherLista(frota, totalCarros);
    cout << fixed << setprecision(2);
    int opcao = 0;

    do {
        cout << "\n--- MENU DA GARAGEM ---\n";
        cout << "1. Mostrar todos os carros (estoque)\n";
        cout << "2. Calcular compra\n";
        cout << "3. Realizar Venda de Veiculo\n";
        cout << "4. Historico de Vendas e Caixa\n";
        cout << "5. Menu do comprador\n";
        cout << "0. Sair\n";
        cout << "Opcao: ";

        if (!LerInteiro(opcao)) {
            break;
        }

        if (opcao == 1) {
            MenuEstoque(frota, totalCarros);
        } else if (opcao == 2) {
            CalculadoraCompra(frota, totalCarros);
        } else if (opcao == 3) {
            RealizarVenda(frota, totalCarros, historico, totalVendas);
        } else if (opcao == 4) {
            HistoricoVendas(historico, totalVendas);
        } else if (opcao == 5) {
            menuCompradores();
        } else if (opcao != 0) {
            cout << "Opcao invalida. Tente de novo.\n";
        }

    } while (opcao != 0 && cin);

    cout << "Fim do programa. Ate logo!\n";
    return 0;

}
