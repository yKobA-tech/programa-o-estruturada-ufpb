#ifndef RECOMENDACAO_H
#define RECOMENDACAO_H

#include <stdio.h>
#include <stdlib.h>

#include "lista_compras.h"
#include "similaridade.h"


typedef struct
{
    /*
     * Índice interno do produto.
     */
    int indiceProduto;

    /*
     * Valor calculado pelo algoritmo de ranking.
     *
     * Quanto menor o valor, melhor a recomendação.
     */
    double valorRanking;

} RegistroRanking;


typedef struct
{
    /*
     * Vetor contendo um registro para cada produto.
     */
    RegistroRanking *ranking;

    /*
     * Quantidade de registros no vetor.
     */
    int quantidadeProdutos;

} Recomendacao;


/*
 * Inicializa a estrutura Recomendacao.
 */
void inicializarRecomendacao(
    Recomendacao *recomendacao
);


/*
 * Libera a memória utilizada pela estrutura.
 */
void liberarRecomendacao(
    Recomendacao *recomendacao
);


/*
 * Constrói o ranking de produtos para um cliente
 * identificado pelo índice interno.
 *
 * Retorna:
 * 1 em caso de sucesso;
 * 0 em caso de erro.
 */
int construirRanking(
    Recomendacao *recomendacao,
    ListaCompras *listaCompras,
    Similaridade *similaridade,
    int indiceCliente
);


/*
 * Ordena o ranking em ordem crescente utilizando
 * Selection Sort.
 */
void ordenarRanking(
    Recomendacao *recomendacao
);


/*
 * Exibe os k produtos mais bem ranqueados.
 */
void mostrarRecomendacoes(
    Recomendacao *recomendacao,
    ListaCompras *listaCompras,
    int quantidadeRecomendacoes
);


/*
 * Busca o cliente por seu código original, constrói
 * o ranking e exibe as recomendações.
 *
 * Retorna:
 * 1 em caso de sucesso;
 * 0 em caso de erro.
 */
int recomendarPorCodigoCliente(
    Recomendacao *recomendacao,
    ListaCompras *listaCompras,
    Similaridade *similaridade,
    const char *codigoCliente,
    int quantidadeRecomendacoes
);

#endif