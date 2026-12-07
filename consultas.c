#include <stdio.h>
#include <string.h>
#include "estruturas.h"
#include "funcoes.h"

void mostrarDadosRelacionados(
    const Venda *venda,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes)
{
    for (int j = 0; j < totalClientes; j++)
    {
        if (strcmp(clientes[j].cpf, venda->cpfCliente) == 0)
        {
            printf("Nome do cliente: %s\n", clientes[j].nome);
            break;
        }
    }

    for (int j = 0; j < totalVeiculos; j++)
    {
        if (veiculos[j].codigo == venda->codigoVeiculo)
        {
            printf("Modelo do veiculo: %s\n", veiculos[j].modelo);
            printf("Ano do veiculo: %d\n", veiculos[j].ano);
            break;
        }
    }
}

void consultarVendasPorCPF(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes)
{
    char cpfLido[15];
    int encontrou = 0;

    printf("Digite o CPF do cliente: ");
    if (!lerTexto(cpfLido, sizeof(cpfLido)) || !normalizarCPF(cpfLido))
    {
        printf("CPF invalido.\n");
        return;
    }

    for (int i = 0; i < totalVendas; i++)
    {
        if (strcmp(vendas[i].cpfCliente, cpfLido) == 0)
        {
            printf("\nCodigo da venda: %d\n", vendas[i].codigo);
            printf("Codigo do veiculo: %d\n", vendas[i].codigoVeiculo);
            printf("CPF do cliente: %s\n", vendas[i].cpfCliente);
            printf("Data da venda: %s\n", vendas[i].data);
            printf("Valor da venda: R$ %.2f\n", vendas[i].valor);
            mostrarDadosRelacionados(&vendas[i], veiculos, totalVeiculos, clientes, totalClientes);

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nenhuma venda encontrada para esse CPF.\n");
    }
}

void consultarVendasPorVeiculo(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes)
{
    int codigoLido;
    int encontrou = 0;

    printf("Digite o codigo do veiculo: ");
    if (!lerInteiro(&codigoLido))
    {
        printf("Codigo invalido.\n");
        return;
    }

    for (int i = 0; i < totalVendas; i++)
    {
        if (vendas[i].codigoVeiculo == codigoLido)
        {
            printf("\nCodigo da venda: %d\n", vendas[i].codigo);
            printf("Codigo do veiculo: %d\n", vendas[i].codigoVeiculo);
            printf("CPF do cliente: %s\n", vendas[i].cpfCliente);
            printf("Data da venda: %s\n", vendas[i].data);
            printf("Valor da venda: R$ %.2f\n", vendas[i].valor);
            mostrarDadosRelacionados(&vendas[i], veiculos, totalVeiculos, clientes, totalClientes);

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nenhuma venda encontrada para esse veiculo.\n");
    }
}

void consultarVendasPorData(
    const Venda *vendas, int totalVendas,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes)
{
    char dataLida[11];
    int encontrou = 0;

    printf("Digite a data da venda (dd/mm/aaaa): ");
    if (!lerTexto(dataLida, sizeof(dataLida)) || !dataValida(dataLida))
    {
        printf("Data invalida.\n");
        return;
    }

    for (int i = 0; i < totalVendas; i++)
    {
        if (strcmp(vendas[i].data, dataLida) == 0)
        {
            printf("\nCodigo da venda: %d\n", vendas[i].codigo);
            printf("Codigo do veiculo: %d\n", vendas[i].codigoVeiculo);
            printf("CPF do cliente: %s\n", vendas[i].cpfCliente);
            printf("Data da venda: %s\n", vendas[i].data);
            printf("Valor da venda: R$ %.2f\n", vendas[i].valor);
            mostrarDadosRelacionados(&vendas[i], veiculos, totalVeiculos, clientes, totalClientes);

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nenhuma venda encontrada para essa data\n");
    }
}