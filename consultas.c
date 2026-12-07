#include <stdio.h>
#include <string.h>
#include "estruturas.h"
#include "funcoes.h"

void consultarVendasPorCPF(const Venda *vendas, int totalVendas)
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

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nenhuma venda encontrada para esse CPF.\n");
    }
}

void consultarVendasPorVeiculo(const Venda *vendas, int totalVendas)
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

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nenhuma venda encontrada para esse veiculo.\n");
    }
}
void consultarVendasPorData(const Venda *vendas, int totalVendas)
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

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nenhuma venda encontrada para essa data.\n");
    }
}