#include <iostream>
#include <iomanip>  // std::fixed, std::setprecision()

#include "banco.h"

//================== Protótipo das funções de Impressão ========================
/**
 * @brief Exibe via CLI o saldo de uma conta bancária
 * @param conta Referência constante para a conta que terá seu saldo exibido
 */
void exibirSaldoAtual(const ContaBancaria& conta);

/**
 * @brief Exibe via CLI todos dados pessoais e da conta bancária de um cliente
 * @param conta Referência constante para a conta bancária
 */
void exibirConta(const ContaBancaria& conta);

//================== Protótipo das funções de execução =========================
/**
 * @brief Trata uma transferência de valor único entre duas contas
 * @param valor Valor a ser transferido
 * @param origem Conta de origem
 * @param destino Conta de destino
 */
void realizarUmaTranferencia(double valor, ContaBancaria& origem, ContaBancaria& destino);
/**
 * @brief Trata uma transferência de valor dividido igualmente entre duas contas
 * @param valor Valor total a ser transferido
 * @param origem Conta de origem
 * @param destino1 Primeira conta de destino
 * @param destino2 Segunda conta de destino
 */
void realizarDuasTransferencias(double valor, ContaBancaria& origem, ContaBancaria& destino1, ContaBancaria& destino2);

/**
 * @brief Função principal do programa
 * 
 * Cria clientes e contas bancárias, realiza transferências e exibe saldos.
 */
int main(int argc, char* argv[]) {
    // Fixar as saídas de saldo com 2 casas decimais após a vírgula
    std::cout << std::fixed << std::setprecision(2);

    // Criação dos clientes:
    Cliente cliente1("Ana", "111.111.111-11");
    Cliente cliente2("Bruno", "222.222.222-22");
    Cliente cliente3("Carla", "333.333.333-33");

    // Criação das contas bancárias com saldos iniciais:
    ContaBancaria conta1(1001, cliente1, 1000.0);
    ContaBancaria conta2(1002, cliente2);
    ContaBancaria conta3(1003, cliente3);

    // Exibir o saldo inicial da conta de Ana:
    exibirSaldoAtual(conta1);

    // Ana transfere R$200,00 para Bruno:
    realizarUmaTranferencia(200.0, conta1, conta2);
        
    // Ana transfere R$300,00 divididos entre Bruno e Carla:
    realizarDuasTransferencias(300.0, conta1, conta2, conta3);

    // Exibição dos saldos finais:
    std::cout << std::endl;
    exibirConta(conta1);
    exibirConta(conta2);
    exibirConta(conta3);
    

    return EXIT_SUCCESS;
}
//================== Implementação das funções de Impressão ========================
// Exibe via CLI o saldo de uma conta bancária
void exibirSaldoAtual(const ContaBancaria& conta) {
    std::cout << "Saldo atual da conta " << conta.getNumeroDaConta() << ": R$ " << conta.getSaldo() << std::endl; 
}
// Exibe via CLI todos dados pessoais e da conta bancária de um cliente
void exibirConta(const ContaBancaria& conta) { // Usar os métodos getters para acessar os atributos das classes
    std::cout << "Titular: " << conta.getTitular().getNome() 
              << ", CPF: " << conta.getTitular().getCpf() << std::endl
              << "Número da conta: " << conta.getNumeroDaConta()   
              << ", Saldo: R$ " << conta.getSaldo() << std::endl;
}

//================== Implementação das funções de execução =========================
// Trata uma transferência de valor único entre duas contas
void realizarUmaTranferencia(double valor, ContaBancaria& origem, ContaBancaria& destino) {
    if(origem.transferir(valor, destino)) { // Os métodos sobrecarregados transferir retornam um valor lógico indicando sucesso ou não
        std::cout << "Transferido: R$ " << valor << " da conta " << origem.getNumeroDaConta() << " para a conta " << destino.getNumeroDaConta() << std::endl;
    } else {
        std::cout << "Erro: Verifique seu saldo e o valor a ser transferido." << std::endl; 
    }
}
// Trata uma transferência de valor dividido igualmente entre duas contas
void realizarDuasTransferencias(double valor, ContaBancaria& origem, ContaBancaria& destino1, ContaBancaria& destino2) {
    if(origem.transferir(valor, destino1, destino2)) {
        std::cout << "Transferido: R$ " << valor/2 << " para cada conta (" << destino1.getNumeroDaConta() << " e " << destino2.getNumeroDaConta() 
                  << ") da conta " << origem.getNumeroDaConta() << std::endl;
    } else {
        std::cout << "Erro: Verifique seu saldo e o valor a ser transferido." << std::endl; 
    }
}

