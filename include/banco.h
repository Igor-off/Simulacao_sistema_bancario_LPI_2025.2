#ifndef BANCO_H
#define BANCO_H

#include <string>

//============================= Cliente ======================================================
/// @brief Representa a identificação pessoal do cliente
class Cliente {
private:
    std::string nome; //< Nome do cliente
    std::string cpf;  //< CPF do cliente
public:
//== construtores:
    /**
     * @brief Inicializa a identificação pessoal do cliente 
     * @param str_nome Nome do cliente
     * @param str_cpf CPF do cliente
     */
    Cliente(const std::string& str_nome, const std::string& str_cpf);

//== getters
    /// @return Nome do cliente
    std::string getNome() const;

    /// @return CPF do cliente
    std::string getCpf() const;

};
                               
//============================ Conta bancária ================================================
/// @brief Representa a conta bancária do cliente
class ContaBancaria {
private:
    Cliente titular;     //< Cliente titular da conta
    int numero_da_conta; //< Número único que identifica a conta
    double saldo;        //< Valor do saldo atual da conta
public:
//== construtores:
    /**
     * @brief Inicializa a conta bancária do cliente
     * @param n_c Númedo da conta bancária
     * @param t Cliente titular da conta bancária
     * @param valor_ini Valor inicial do saldo da conta
     */
    ContaBancaria(int n_c, const Cliente& t, double valor_ini = 0);

//== funcionalidades:
    /**
     * @brief Depositar um valor na conta bancária
     * @param valor_dep Valor a ser adicionado a conta bancária
     * @return true se o depósito for realizado com sucesso
     */
    bool depositar(double valor_dep);
    /**
     * @brief Realiza um saque na conta bancária
     * @param valor_saq Valor a ser retirado do saldo da conta bancária
     * @return true Se o saque foi realizado com sucesso
     */
    bool sacar(double valor_saq);
    /**
     * @brief Transfere um valor do saldo da conta atual para uma outra
     * @param valor_tr Valor a ser transferido à outra conta
     * @param conta_destino Conta que receberá o valor
     * @return true se a transferência foi realizada com sucesso
     */
    bool transferir(double valor_tr, ContaBancaria& conta_destino);
    /**
     * @brief Transfere um valor dividido igualmente entre duas contas bancárias distintas
     * @param valor_tr Valor total a ser transferido
     * @param conta_destino1 Priemira conta que receberá metade do valor transferido
     * @param conta_destino2 Segunda conta que receberá a outra metade do valor transferido
     * @return true se a transferência foi realizada com sucesso.
     */
    bool transferir(double valor_tr, ContaBancaria& conta_destino1, ContaBancaria& conta_destino2);

//== getters:
    /// @return Referência constante para o cliente titular da conta
    const Cliente& getTitular() const;

    /// @return Número da conta bancária
    int getNumeroDaConta() const;

    /// @return Saldo atual da conta 
    double getSaldo() const;

//== funções auxiliares:
    /**
     * @brief Valida se uma operação financeira que subtrai do saldo é possível
     * @param valor Valor a ser verificado 
     * @return true se o valor é válido para a operação
     */
    bool validarOperacao(double valor) const;    

};

#endif