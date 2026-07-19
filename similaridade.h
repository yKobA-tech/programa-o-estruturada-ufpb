#ifndef SIMILARIDADE_H
#define SIMILARIDADE_H

#include <stdio.h>
#include <stdlib.h>

#include "lista_compras.h"

typedef struct
{
    /*
     * Quantidade de clientes e produtos.
     */
    int quantidadeClientes;
    int quantidadeProdutos;

    /*
     * Matriz de compras:
     *
     * linhas  -> clientes
     * colunas -> produtos
     *
     * 1 significa que o cliente comprou o produto.
     * 0 significa que não comprou.
     */
    int **matrizCompras;

    /*
     * Transposta da matriz de compras.
     */
    int **matrizTransposta;

    /*
     * Resultado da multiplicação:
     *
     * matrizCompras x matrizTransposta
     *
     * Cada posição indica quantos produtos dois
     * clientes possuem em comum.
     */
    int **matrizIntersecao;

    /*
     * Matriz final de similaridade.
     */
    double **matrizSimilaridade;

    /*
     * Quantidade de produtos distintos comprados
     * por cada cliente.
     */
    int *quantidadeCompras;

} Similaridade;


/*
 * Inicializa a estrutura.
 */
void inicializarSimilaridade(
    Similaridade *similaridade
);


/*
 * Constrói todas as matrizes do módulo Similaridade.
 *
 * Retorna:
 * 1 em caso de sucesso;
 * 0 em caso de erro.
 */
int construirSimilaridade(
    Similaridade *similaridade,
    ListaCompras *listaCompras
);


/*
 * Retorna a similaridade entre dois clientes
 * identificados pelos índices internos.
 */
double obterSimilaridade(
    Similaridade *similaridade,
    int indiceCliente1,
    int indiceCliente2
);


/*
 * Encontra o cliente mais similar ao cliente informado.
 *
 * Retorna o índice interno do cliente encontrado.
 * Retorna -1 em caso de erro ou se nenhum cliente
 * semelhante for encontrado.
 */
int encontrarClienteMaisSimilar(
    Similaridade *similaridade,
    int indiceCliente
);


/*
 * Exibe informações de similaridade entre dois clientes.
 */
void mostrarSimilaridade(
    Similaridade *similaridade,
    ListaCompras *listaCompras,
    int indiceCliente1,
    int indiceCliente2
);


/*
 * Libera todas as matrizes alocadas.
 */
void liberarSimilaridade(
    Similaridade *similaridade
);

#endif