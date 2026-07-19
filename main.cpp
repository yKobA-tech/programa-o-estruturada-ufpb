#include "lista_compras.h"
#include "similaridade.h"
#include "recomendacao.h"


int main(void)
{
    ListaCompras base;
    Similaridade similaridade;
    Recomendacao recomendacao;

    int quantidadeClientes;

    inicializarListaCompras(&base);
    inicializarSimilaridade(&similaridade);
    inicializarRecomendacao(&recomendacao);

    /*
     * Carrega a base de compras.
     */
    if (
        carregarBase(
            &base,
            "dados/dados_venda_cluster_0.csv"
        ) == 0
    )
    {
        liberarRecomendacao(&recomendacao);
        liberarSimilaridade(&similaridade);
        liberarListaCompras(&base);

        return 1;
    }

    /*
     * Constrói a matriz de similaridade.
     */
    if (
        construirSimilaridade(
            &similaridade,
            &base
        ) == 0
    )
    {
        liberarRecomendacao(&recomendacao);
        liberarSimilaridade(&similaridade);
        liberarListaCompras(&base);

        return 1;
    }

    quantidadeClientes =
        (int) base.clientes.size();

    /*
     * O entregável exige testar pelo menos três clientes.
     */
    if (quantidadeClientes < 3)
    {
        printf(
            "A base precisa possuir pelo menos "
            "3 clientes para executar o teste.\n"
        );

        liberarRecomendacao(&recomendacao);
        liberarSimilaridade(&similaridade);
        liberarListaCompras(&base);

        return 1;
    }

    printf(
        "\nClientes selecionados para o teste:\n"
    );

    printf(
        "Cliente 1: %s\n",
        base.clientes[0]
    );

    printf(
        "Cliente 2: %s\n",
        base.clientes[1]
    );

    printf(
        "Cliente 3: %s\n",
        base.clientes[2]
    );

    /*
     * Solicita cinco recomendações para cada um dos
     * três primeiros clientes da base.
     */
    recomendarPorCodigoCliente(
        &recomendacao,
        &base,
        &similaridade,
        base.clientes[0],
        5
    );

    recomendarPorCodigoCliente(
        &recomendacao,
        &base,
        &similaridade,
        base.clientes[1],
        5
    );

    recomendarPorCodigoCliente(
        &recomendacao,
        &base,
        &similaridade,
        base.clientes[2],
        5
    );

    /*
     * Liberação na ordem inversa da inicialização.
     */
    liberarRecomendacao(&recomendacao);
    liberarSimilaridade(&similaridade);
    liberarListaCompras(&base);

    return 0;
}