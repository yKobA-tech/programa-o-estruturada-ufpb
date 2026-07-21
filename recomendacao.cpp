#include "recomendacao.h"


void inicializarRecomendacao(
    Recomendacao *recomendacao
)
{
    if (recomendacao == NULL)
    {
        return;
    }

    recomendacao->ranking = NULL;
    recomendacao->quantidadeProdutos = 0;
}


void liberarRecomendacao(
    Recomendacao *recomendacao
)
{
    if (recomendacao == NULL)
    {
        return;
    }

    free(recomendacao->ranking);

    recomendacao->ranking = NULL;
    recomendacao->quantidadeProdutos = 0;
}


/*
 * Verifica se o cliente já comprou um produto.
 *
 * Retorna:
 * 1 caso tenha comprado;
 * 0 caso não tenha comprado.
 */
static int clienteComprouProduto(
    ListaCompras *listaCompras,
    int indiceCliente,
    int indiceProduto
)
{
    std::list<int>::iterator produtoAtual;

    if (listaCompras == NULL)
    {
        return 0;
    }

    if (
        indiceCliente < 0 ||
        indiceCliente >=
            (int) listaCompras->compras.size()
    )
    {
        return 0;
    }

    produtoAtual =
        listaCompras->compras[indiceCliente].begin();

    while (
        produtoAtual !=
        listaCompras->compras[indiceCliente].end()
    )
    {
        if (*produtoAtual == indiceProduto)
        {
            return 1;
        }

        produtoAtual++;
    }

    return 0;
}


/*
 * Aloca e inicializa o vetor de ranking.
 *
 * Todos os produtos começam com ranking igual a 1.
 */
static int inicializarRankingProdutos(
    Recomendacao *recomendacao,
    int quantidadeProdutos
)
{
    int i;

    recomendacao->ranking =
        (RegistroRanking *) malloc(
            quantidadeProdutos *
            sizeof(RegistroRanking)
        );

    if (recomendacao->ranking == NULL)
    {
        recomendacao->quantidadeProdutos = 0;
        return 0;
    }

    recomendacao->quantidadeProdutos =
        quantidadeProdutos;

    for (i = 0; i < quantidadeProdutos; i++)
    {
        recomendacao->ranking[i].indiceProduto = i;
        recomendacao->ranking[i].valorRanking = 1.0;
    }

    return 1;
}


int construirRanking(
    Recomendacao *recomendacao,
    ListaCompras *listaCompras,
    Similaridade *similaridade,
    int indiceCliente
)
{
    int quantidadeProdutos;
    int indiceVizinho;
    int i;

    /*
     * Este vetor indica se determinado produto já foi
     * processado para o vizinho atual.
     *
     * Isso impede que o mesmo produto influencie o ranking
     * várias vezes caso apareça repetido na lista de compras.
     */
    int *produtoProcessado;

    if (
        recomendacao == NULL ||
        listaCompras == NULL ||
        similaridade == NULL
    )
    {
        printf("Parametros invalidos.\n");
        return 0;
    }

    if (
        indiceCliente < 0 ||
        indiceCliente >=
            similaridade->quantidadeClientes
    )
    {
        printf("Indice de cliente invalido.\n");
        return 0;
    }

    /*
     * Remove um ranking anterior, caso exista.
     */
    liberarRecomendacao(recomendacao);

    quantidadeProdutos =
        similaridade->quantidadeProdutos;

    if (quantidadeProdutos <= 0)
    {
        printf("Nao existem produtos cadastrados.\n");
        return 0;
    }

    if (
        inicializarRankingProdutos(
            recomendacao,
            quantidadeProdutos
        ) == 0
    )
    {
        printf(
            "Erro de memoria ao criar o ranking.\n"
        );

        return 0;
    }

    produtoProcessado =
        (int *) calloc(
            quantidadeProdutos,
            sizeof(int)
        );

    if (produtoProcessado == NULL)
    {
        printf(
            "Erro de memoria ao criar vetor auxiliar.\n"
        );

        liberarRecomendacao(recomendacao);

        return 0;
    }

    /*
     * Percorre todos os clientes para construir a lista
     * lógica de vizinhos.
     *
     * Um cliente é considerado vizinho quando:
     *
     * 1. não é o próprio cliente-alvo;
     * 2. sua similaridade em relação ao cliente-alvo
     *    é menor que 1.
     */
    for (
        indiceVizinho = 0;
        indiceVizinho <
            similaridade->quantidadeClientes;
        indiceVizinho++
    )
    {
        double valorSimilaridade;

        std::list<int>::iterator produtoAtual;

        if (indiceVizinho == indiceCliente)
        {
            continue;
        }

        valorSimilaridade =
            similaridade->matrizSimilaridade
                [indiceCliente]
                [indiceVizinho];

        /*
         * Valor 1 significa que os clientes não possuem
         * produtos em comum.
         */
        if (valorSimilaridade >= 1.0)
        {
            continue;
        }

        /*
         * Zera o vetor auxiliar antes de processar cada
         * novo vizinho.
         */
        for (i = 0; i < quantidadeProdutos; i++)
        {
            produtoProcessado[i] = 0;
        }

        produtoAtual =
            listaCompras->compras[indiceVizinho].begin();

        while (
            produtoAtual !=
            listaCompras->compras[indiceVizinho].end()
        )
        {
            int indiceProduto;

            indiceProduto = *produtoAtual;

            /*
             * Verifica se o índice armazenado na lista é
             * válido antes de utilizá-lo.
             */
            if (
                indiceProduto >= 0 &&
                indiceProduto < quantidadeProdutos
            )
            {
                /*
                 * Um produto só é processado uma vez por
                 * vizinho.
                 */
                if (
                    produtoProcessado[indiceProduto] == 0
                )
                {
                    produtoProcessado[indiceProduto] = 1;

                    /*
                     * O produto só entra no ranking se o
                     * cliente-alvo ainda não o comprou.
                     */
                    if (
                        clienteComprouProduto(
                            listaCompras,
                            indiceCliente,
                            indiceProduto
                        ) == 0
                    )
                    {
                        recomendacao
                            ->ranking[indiceProduto]
                            .valorRanking =
                                recomendacao
                                    ->ranking[indiceProduto]
                                    .valorRanking
                                *
                                valorSimilaridade;
                    }
                }
            }

            produtoAtual++;
        }
    }

    free(produtoProcessado);

    return 1;
}


void ordenarRanking(
    Recomendacao *recomendacao
)
{
    int indiceAtual;
    int indiceBusca;
    int indiceMenor;

    RegistroRanking auxiliar;

    if (
        recomendacao == NULL ||
        recomendacao->ranking == NULL
    )
    {
        return;
    }

    /*
     * Selection Sort.
     *
     * Para cada posição atual, procuramos o menor elemento
     * existente entre indiceatual e o final do vetor.
     */
    for (
        indiceAtual = 0;
        indiceAtual < recomendacao->quantidadeProdutos - 1;
        indiceAtual++
    )
    {
        indiceMenor = indiceAtual;

        for (
            indiceBusca = indiceAtual + 1;
            indiceBusca < recomendacao->quantidadeProdutos;
            indiceBusca++
        )
        {
            if (
                recomendacao->ranking[indiceBusca].valorRanking
                <
                recomendacao
                    ->ranking[indiceMenor]
                    .valorRanking
            )
            {
                indiceMenor = indiceBusca;
            }
            else if (
                recomendacao->ranking[indiceBusca].valorRanking
                ==
                recomendacao
                    ->ranking[indiceMenor]
                    .valorRanking
            )
            {
                /*
                 * Caso dois produtos possuam o mesmo
                 * ranking, o menor índice interno aparece
                 * primeiro.
                 */
                if (
                    recomendacao
                        ->ranking[indiceBusca]
                        .indiceProduto
                    <
                    recomendacao
                        ->ranking[indiceMenor]
                        .indiceProduto
                )
                {
                    indiceMenor = indiceBusca;
                }
            }
        }

        if (indiceMenor != indiceAtual)
        {
            auxiliar =
                recomendacao->ranking[indiceAtual];

            recomendacao->ranking[indiceAtual] =
                recomendacao->ranking[indiceMenor];

            recomendacao->ranking[indiceMenor] =
                auxiliar;
        }
    }
}


void mostrarRecomendacoes(
    Recomendacao *recomendacao,
    ListaCompras *listaCompras,
    int quantidadeRecomendacoes
)
{
    int i;
    int quantidadeExibida;

    if (
        recomendacao == NULL ||
        listaCompras == NULL ||
        recomendacao->ranking == NULL
    )
    {
        printf("Ranking nao foi construido.\n");
        return;
    }

    if (quantidadeRecomendacoes <= 0)
    {
        printf(
            "Quantidade de recomendacoes invalida.\n"
        );

        return;
    }

    quantidadeExibida = 0;

    for (
        i = 0;
        i < recomendacao->quantidadeProdutos &&
        quantidadeExibida < quantidadeRecomendacoes;
        i++
    )
    {
        int indiceProduto;

        indiceProduto =
            recomendacao->ranking[i].indiceProduto;

        /*
         * Ranking igual a 1 significa que nenhum vizinho
         * válido influenciou esse produto.
         */
        if (
            recomendacao->ranking[i].valorRanking
            >= 1.0
        )
        {
            continue;
        }

        if (
            indiceProduto < 0 ||
            indiceProduto >=
                (int) listaCompras
                    ->codigosProdutos.size()
        )
        {
            continue;
        }

        printf(
            "%d. Codigo: %d"
            " | Produto: %s"
            " | Ranking: %.8f\n",
            quantidadeExibida + 1,
            listaCompras
                ->codigosProdutos[indiceProduto],
            listaCompras
                ->nomesProdutos[indiceProduto],
            recomendacao
                ->ranking[i]
                .valorRanking
        );

        quantidadeExibida++;
    }

    if (quantidadeExibida == 0)
    {
        printf(
            "Nenhum produto foi recomendado.\n"
        );
    }
}


int recomendarPorCodigoCliente(
    Recomendacao *recomendacao,
    ListaCompras *listaCompras,
    Similaridade *similaridade,
    const char *codigoCliente,
    int quantidadeRecomendacoes
)
{
    unsigned long long chaveCliente;
    int indiceCliente;

    std::map<unsigned long long, int>::iterator
        clienteEncontrado;

    if (
        recomendacao == NULL ||
        listaCompras == NULL ||
        similaridade == NULL ||
        codigoCliente == NULL
    )
    {
        printf("Parametros invalidos.\n");
        return 0;
    }

    chaveCliente =
        criarChaveCliente(codigoCliente);

    clienteEncontrado =
        listaCompras->mapaClientes.find(
            chaveCliente
        );

    if (
        clienteEncontrado ==
        listaCompras->mapaClientes.end()
    )
    {
        printf(
            "\nCliente %s nao encontrado.\n",
            codigoCliente
        );

        return 0;
    }

    indiceCliente =
        clienteEncontrado->second;

    if (
        construirRanking(
            recomendacao,
            listaCompras,
            similaridade,
            indiceCliente
        ) == 0
    )
    {
        return 0;
    }

    ordenarRanking(recomendacao);

    printf(
        "\n========================================\n"
    );

    printf(
        "Recomendacoes para o cliente %s\n",
        codigoCliente
    );

    printf(
        "Indice interno: %d\n",
        indiceCliente
    );

    printf(
        "========================================\n"
    );

    mostrarRecomendacoes(
        recomendacao,
        listaCompras,
        quantidadeRecomendacoes
    );

    return 1;
}