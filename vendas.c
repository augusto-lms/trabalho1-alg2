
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