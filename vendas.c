#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
#include "funcoes.h"

int buscarVenda(const Venda *vendas, int total, int codigo)
{
    for (int i = 0; i < total; i++)
    {
        if (vendas[i].codigo == codigo)
            return i;
    }

    return -1;
}

int veiculoCadastrado(const Veiculo *veiculos, int total, int codigo)
{
    for (int i = 0; i < total; i++)
    {
        if (veiculos[i].codigo == codigo)
            return 1;
    }

    return 0;
}

int clienteCadastrado(const Cliente *clientes, int total, const char *cpf)
{
    for (int i = 0; i < total; i++)
    {
        if (strcmp(clientes[i].cpf, cpf) == 0)
            return 1;
    }

    return 0;
}

int dataValida(const char *data)
{
    if (strlen(data) != 10 || data[2] != '/' || data[5] != '/')
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5)
            continue;

        if (data[i] < '0' || data[i] > '9')
            return 0;
    }

    return 1;
}

int lerDadosVenda(
    Venda *venda,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes)
{
    printf("Digite o codigo do veiculo: ");
    if (!lerInteiro(&venda->codigoVeiculo))
    {
        printf("Codigo invalido\n");
        return 0;
    }

    if (!veiculoCadastrado(veiculos, totalVeiculos, venda->codigoVeiculo))
    {
        printf("Veiculo nao cadastrado\n");
        return 0;
    }

    printf("Digite o CPF do cliente: ");
    if (!lerTexto(venda->cpfCliente, sizeof(venda->cpfCliente)) ||
        !normalizarCPF(venda->cpfCliente))
    {
        printf("CPF invalido\n");
        return 0;
    }

    if (!clienteCadastrado(clientes, totalClientes, venda->cpfCliente))
    {
        printf("Cliente nao cadastrado\n");
        return 0;
    }

    printf("Digite a data da venda (dd/mm/aaaa): ");
    if (!lerTexto(venda->data, sizeof(venda->data)) || !dataValida(venda->data))
    {
        printf("Data invalida\n");
        return 0;
    }

    printf("Digite o valor da venda: ");
    if (!lerReal(&venda->valor) || !(venda->valor > 0))
    {
        printf("Valor invalido\n");
        return 0;
    }

    return 1;
}

void cadastrarVenda(
    Venda **vendas, int *total, int *capacidade,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes)
{
    Venda novo;

    printf("Digite o codigo da venda: ");
    if (!lerInteiro(&novo.codigo))
    {
        printf("Codigo invalido\n");
        return;
    }

    if (buscarVenda(*vendas, *total, novo.codigo) != -1)
    {
        printf("Ja existe uma venda com esse codigo\n");
        return;
    }

    if (!lerDadosVenda(&novo, veiculos, totalVeiculos, clientes, totalClientes))
        return;

    if (*total >= *capacidade)
    {
        int novaCapacidade = *capacidade + INCREMENTO;

        Venda *temporario = realloc(
            *vendas, novaCapacidade * sizeof(Venda));

        if (temporario == NULL)
        {
            printf("Erro de memoria\n");
            return;
        }

        *vendas = temporario;
        *capacidade = novaCapacidade;
    }

    (*vendas)[*total] = novo;
    (*total)++;

    printf("Venda cadastrada\n");
}

void mostrarVenda(const Venda *venda)
{
    printf("Codigo: %d\n", venda->codigo);
    printf("Veiculo: %d\n", venda->codigoVeiculo);
    printf("CPF Cliente: %s\n", venda->cpfCliente);
    printf("Data: %s\n", venda->data);
    printf("Valor: R$ %.2f\n", venda->valor);
}

void listarVendas(const Venda *vendas, int total)
{
    if (total == 0)
    {
        printf("Nao ha vendas cadastradas\n");
        return;
    }

    for (int i = 0; i < total; i++)
    {
        printf("\nVenda %d\n", i + 1);
        mostrarVenda(&vendas[i]);
    }
}

void consultarVenda(const Venda *vendas, int total)
{
    int codigoLido;
    int indice;

    printf("Digite o codigo da venda que quer consultar: ");
    if (!lerInteiro(&codigoLido))
    {
        printf("Codigo invalido\n");
        return;
    }

    indice = buscarVenda(vendas, total, codigoLido);
    if (indice == -1)
    {
        printf("Venda nao encontrada\n");
        return;
    }

    printf("Venda encontrada\n");
    mostrarVenda(&vendas[indice]);
}

void alterarVenda(
    Venda *vendas, int total,
    const Veiculo *veiculos, int totalVeiculos,
    const Cliente *clientes, int totalClientes)
{
    int codigoLido;
    int indice;
    Venda novo;

    printf("Digite o codigo da venda que quer alterar: ");
    if (!lerInteiro(&codigoLido))
    {
        printf("Codigo invalido\n");
        return;
    }

    indice = buscarVenda(vendas, total, codigoLido);
    if (indice == -1)
    {
        printf("Venda nao encontrada\n");
        return;
    }

    printf("Venda encontrada\n");
    mostrarVenda(&vendas[indice]);
    printf("\nDigite os novos dados\n");

    novo = vendas[indice];

    if (!lerDadosVenda(&novo, veiculos, totalVeiculos, clientes, totalClientes))
        return;

    vendas[indice] = novo;

    printf("Venda alterada\n");
}

void removerVenda(Venda **vendas, int *total, int *capacidade)
{
    int codigoLido;
    int indice;
    char resposta[4];

    printf("Digite o codigo da venda que quer remover: ");
    if (!lerInteiro(&codigoLido))
    {
        printf("Codigo invalido\n");
        return;
    }

    indice = buscarVenda(*vendas, *total, codigoLido);
    if (indice == -1)
    {
        printf("Venda nao encontrada\n");
        return;
    }

    printf("Venda encontrada\n");
    mostrarVenda(&(*vendas)[indice]);

    printf("Deseja realmente remover? (S/N): ");
    if (!lerTexto(resposta, sizeof(resposta)) ||
        (resposta[0] != 'S' && resposta[0] != 's') || resposta[1] != '\0')
    {
        printf("Remocao cancelada\n");
        return;
    }

    if (*capacidade - (*total - 1) > INCREMENTO)
    {
        int novaCapacidade = *total - 1 + INCREMENTO;

        Venda *temporario = realloc(
            *vendas, novaCapacidade * sizeof(Venda));

        if (temporario == NULL)
        {
            printf("Erro de memoria, remocao cancelada\n");
            return;
        }

        *vendas = temporario;
        *capacidade = novaCapacidade;
    }

    for (int j = indice; j < *total - 1; j++)
    {
        (*vendas)[j] = (*vendas)[j + 1];
    }

    (*total)--;

    printf("Venda removida\n");
}