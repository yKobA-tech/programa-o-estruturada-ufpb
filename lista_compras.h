#ifndef LISTA_COMPRAS_H
#define LISTA_COMPRAS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vector>
#include <list>
#include <map>

#define TAM_CODIGO_CLIENTE 30
#define TAM_NOME_PRODUTO 300

typedef struct
{
    /*
     * Vetor contendo os códigos originais dos clientes.
     *
     * Cada posição contém uma string no formato char*,
     * alocada dinamicamente.
     */
    std::vector<char *> clientes;

    /*
     * O código do cliente é convertido para uma chave
     * numérica antes de ser armazenado no mapa.
     */
    std::map<unsigned long long, int> mapaClientes;

    /*
     * Vetor com os códigos originais dos produtos.
     */
    std::vector<int> codigosProdutos;

    /*
     * Vetor com os nomes dos produtos.
     *
     * O nome do produto na posição i corresponde ao código
     * armazenado em codigosProdutos[i].
     */
    std::vector<char *> nomesProdutos;

    /*
     * Mapa:
     *
     * código original do produto -> índice interno
     */
    std::map<int, int> mapaProdutos;

    /*
     * Vetor em que cada posição representa um cliente.
     *
     * Cada posição contém uma lista com os índices internos
     * dos produtos comprados pelo cliente.
     */
    std::vector< std::list<int> > compras;

} ListaCompras;


/*
 * Inicializa uma estrutura ListaCompras.
 */
void inicializarListaCompras(ListaCompras *base);


/*
 * Carrega os dados do arquivo CSV.
 *
 * Retorna:
 * 1 em caso de sucesso;
 * 0 em caso de erro.
 */
int carregarBase(
    ListaCompras *base,
    const char *nomeArquivo
);


/*
 * Mostra as compras de um cliente.
 */
void mostrarComprasCliente(
    ListaCompras *base,
    const char *codigoCliente
);


/*
 * Libera as áreas de memória alocadas com malloc.
 */
void liberarListaCompras(ListaCompras *base);


/*
 * Transforma o código textual do cliente em uma chave
 * numérica que pode ser usada no std::map.
 */
unsigned long long criarChaveCliente(
    const char *codigoCliente
);

#endif