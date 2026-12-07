#ifndef FUNCOES_H
#define FUNCOES_H

#include "estruturas.h"

int lerTexto(char *texto, int tamanho);
int lerInteiro(int *numero);
int lerReal(float *numero);
int normalizarCPF(char *cpf);
int dataValida(const char *data);

void cadastrarVeiculo(Veiculo **veiculos, int *total, int *capacidade);
void consultarVeiculo(const Veiculo *veiculos, int total);
void alterarVeiculo(Veiculo *veiculos, int total);
void removerVeiculo(Veiculo **veiculos, int *total, int *capacidade, const Venda *vendas, int totalVendas);
void listarVeiculos(const Veiculo *veiculos, int total);

void cadastrarCliente(Cliente **clientes, int *total, int *capacidade);
void consultarCliente(const Cliente *clientes, int total);
void alterarCliente(Cliente *clientes, int total);
void removerCliente(Cliente **clientes, int *total, int *capacidade, const Venda *vendas, int totalVendas);
void listarClientes(const Cliente *clientes, int total);
int buscarVenda(const Venda *vendas, int total, int codigo);
void cadastrarVenda(
    Venda **vendas, int *total, int *capacidade,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);
void consultarVenda(const Venda *vendas, int total);
void alterarVenda(
    Venda *vendas, int total,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);
void removerVenda(Venda **vendas, int *total, int *capacidade);
void listarVendas(const Venda *vendas, int total);

void consultarVendasPorCPF(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);
void consultarVendasPorVeiculo(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);
void consultarVendasPorData(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);

void gerarRelatorioPorCPF(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);

void gerarRelatorioPorVeiculo(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);
void gerarRelatorioPorData(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes);
int carregarDados(
    Veiculo **veiculos, int *totalVeiculos, int *capacidadeVeiculos,
    Cliente **clientes, int *totalClientes, int *capacidadeClientes,
    Venda **vendas, int *totalVendas, int *capacidadeVendas);

int salvarDados(
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes,
    const Venda *vendas, int totalVendas);

#endif