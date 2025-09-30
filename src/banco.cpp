#include <string>
#include "banco.h"

//============================= Cliente ======================================================
//== construtores:
    Cliente::Cliente(const std::string& str_nome, const std::string& str_cpf)
    : nome(str_nome), cpf(str_cpf) {} // inicializa sempre com o nome e o cpf do cliente

//== getters
    std::string Cliente::getNome() const { return nome; } // retorna o nome do titular
    std::string Cliente::getCpf() const { return cpf; }   // retorna o CPF do titular

//============================ Conta bancária ================================================
//== construtores:
    ContaBancaria::ContaBancaria(int n_c, const Cliente& t, double valor_ini)
    : numero_da_conta(n_c), titular(t), saldo(valor_ini) {}

//== funcionalidades:
    bool ContaBancaria::depositar(double valor_dep) {
        if(valor_dep <= 0) return false; // rejeitar depósitos de 0 reais ou valores negativos.
        saldo += valor_dep; // adicionar ao saldo existente
        return true; // bem-sucedido.
    }
    bool ContaBancaria::sacar(double valor_saq) {
        if(!validarOperacao(valor_saq)) return false; // verificar se o valor é maior que 0 e menor que o saldo     
        saldo -= valor_saq;  // retirar do saldo existente              
        return true;                    
    }
    bool ContaBancaria::transferir(double valor_tr, ContaBancaria& conta_destino) {
        if(!validarOperacao(valor_tr)) return false;
        saldo -= valor_tr; // retirar do saldo existente
        conta_destino.depositar(valor_tr); // depositar na conta de destino
        return true;
    }  
    bool ContaBancaria::transferir(double valor_tr, ContaBancaria& conta_destino1, ContaBancaria& conta_destino2) {
        if(!validarOperacao(valor_tr)) return false;
        saldo -=valor_tr;
        valor_tr /= 2; // antes de depositar nas contas de destino, dividir o valor em 2 partes iguais
        conta_destino1.depositar(valor_tr);
        conta_destino2.depositar(valor_tr);
        return true;
    }  

//== getters:
    const Cliente& ContaBancaria::getTitular() const { return titular; }    // retorna o titular da conta
    int ContaBancaria::getNumeroDaConta() const { return numero_da_conta; } // retorna o número da conta
    double ContaBancaria::getSaldo() const { return saldo; }                // retorna o saldo da conta

//== funções auxiliares:
    // rejeitar saques e transferências de 0 reais, valores negativos e valores maiores que o saldo atual
    bool ContaBancaria::validarOperacao(double valor) const {
        return (valor > 0 && valor < saldo); 
    }                                         
