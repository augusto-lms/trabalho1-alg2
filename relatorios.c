
#include <stdio.h>
#include <string.h>
#include "estruturas.h"
#include "funcoes.h"

void gerarRelatorioPorCPF(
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

    FILE *arquivo = fopen("relatorio_cpf.txt", "w");

    if (arquivo == NULL)
    {
        printf("Erro ao criar o relatorio.\n");
        return;
    }

    fprintf(arquivo, "RELATORIO DE VENDAS POR CPF\n");
    fprintf(arquivo, "CPF pesquisado: %s\n", cpfLido);

    for (int i = 0; i < totalVendas; i++)
    {
        if (strcmp(vendas[i].cpfCliente, cpfLido) == 0)
        {
            fprintf(arquivo, "\nCodigo da venda: %d\n", vendas[i].codigo);
            fprintf(arquivo, "Data da venda: %s\n", vendas[i].data);
            fprintf(arquivo, "Valor da venda: R$ %.2f\n", vendas[i].valor);

            for (int j = 0; j < totalClientes; j++)
            {
                if (strcmp(clientes[j].cpf, cpfLido) == 0)
                {
                    fprintf(arquivo, "CPF: %s\n", clientes[j].cpf);
                    fprintf(arquivo, "Nome: %s\n", clientes[j].nome);
                    fprintf(arquivo, "Telefone: %s\n", clientes[j].telefone);
                    fprintf(arquivo, "Email: %s\n", clientes[j].email);
                    break;
                }
            }

            for (int j = 0; j < totalVeiculos; j++)
            {
                if (veiculos[j].codigo == vendas[i].codigoVeiculo)
                {
                    fprintf(arquivo, "Codigo do veiculo: %d\n", veiculos[j].codigo);
                    fprintf(arquivo, "Modelo: %s\n", veiculos[j].modelo);
                    fprintf(arquivo, "Ano: %d\n", veiculos[j].ano);
                    fprintf(arquivo, "Preco: R$ %.2f\n", veiculos[j].preco);
                    break;
                }
            }

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        fprintf(arquivo, "\nNenhuma venda encontrada para esse CPF.\n");
    }

    fclose(arquivo);

    printf("Relatorio gerado com sucesso.\n");
}
void gerarRelatorioPorVeiculo(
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

    FILE *arquivo = fopen("relatorio_veiculo.txt", "w");

    if (arquivo == NULL)
    {
        printf("Erro ao criar o relatorio.\n");
        return;
    }

    fprintf(arquivo, "RELATORIO DE VENDAS POR VEICULO\n");
    fprintf(arquivo, "Codigo pesquisado: %d\n", codigoLido);

    for (int i = 0; i < totalVendas; i++)
    {
        if (vendas[i].codigoVeiculo == codigoLido)
        {
            fprintf(arquivo, "\nCodigo da venda: %d\n", vendas[i].codigo);
            fprintf(arquivo, "Data da venda: %s\n", vendas[i].data);
            fprintf(arquivo, "Valor da venda: R$ %.2f\n", vendas[i].valor);

            for (int j = 0; j < totalClientes; j++)
            {
                if (strcmp(clientes[j].cpf, vendas[i].cpfCliente) == 0)
                {
                    fprintf(arquivo, "CPF: %s\n", clientes[j].cpf);
                    fprintf(arquivo, "Nome: %s\n", clientes[j].nome);
                    fprintf(arquivo, "Telefone: %s\n", clientes[j].telefone);
                    fprintf(arquivo, "Email: %s\n", clientes[j].email);
                    break;
                }
            }

            for (int j = 0; j < totalVeiculos; j++)
            {
                if (veiculos[j].codigo == codigoLido)
                {
                    fprintf(arquivo, "Codigo do veiculo: %d\n", veiculos[j].codigo);
                    fprintf(arquivo, "Modelo: %s\n", veiculos[j].modelo);
                    fprintf(arquivo, "Ano: %d\n", veiculos[j].ano);
                    fprintf(arquivo, "Preco: R$ %.2f\n", veiculos[j].preco);
                    break;
                }
            }

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        fprintf(arquivo, "\nNenhuma venda encontrada para esse veiculo.\n");
    }

    fclose(arquivo);

    printf("Relatorio gerado com sucesso.\n");
}

void gerarRelatorioPorData(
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

    FILE *arquivo = fopen("relatorio_data.txt", "w");

    if (arquivo == NULL)
    {
        printf("Erro ao criar o relatorio.\n");
        return;
    }

    fprintf(arquivo, "RELATORIO DE VENDAS POR DATA\n");
    fprintf(arquivo, "Data pesquisada: %s\n", dataLida);

    for (int i = 0; i < totalVendas; i++)
    {
        if (strcmp(vendas[i].data, dataLida) == 0)
        {
            fprintf(arquivo, "\nCodigo da venda: %d\n", vendas[i].codigo);
            fprintf(arquivo, "Data da venda: %s\n", vendas[i].data);
            fprintf(arquivo, "Valor da venda: R$ %.2f\n", vendas[i].valor);

            for (int j = 0; j < totalClientes; j++)
            {
                if (strcmp(clientes[j].cpf, vendas[i].cpfCliente) == 0)
                {
                    fprintf(arquivo, "CPF: %s\n", clientes[j].cpf);
                    fprintf(arquivo, "Nome: %s\n", clientes[j].nome);
                    fprintf(arquivo, "Telefone: %s\n", clientes[j].telefone);
                    fprintf(arquivo, "Email: %s\n", clientes[j].email);
                    break;
                }
            }

            for (int j = 0; j < totalVeiculos; j++)
            {
                if (veiculos[j].codigo == vendas[i].codigoVeiculo)
                {
                    fprintf(arquivo, "Codigo do veiculo: %d\n", veiculos[j].codigo);
                    fprintf(arquivo, "Modelo: %s\n", veiculos[j].modelo);
                    fprintf(arquivo, "Ano: %d\n", veiculos[j].ano);
                    fprintf(arquivo, "Preco: R$ %.2f\n", veiculos[j].preco);
                    break;
                }
            }

            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        fprintf(arquivo, "\nNenhuma venda encontrada para essa data.\n");
    }

    fclose(arquivo);

    printf("Relatorio gerado com sucesso.\n");
}