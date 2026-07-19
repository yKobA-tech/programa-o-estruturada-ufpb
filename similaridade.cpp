#include "similaridade.h"


/*
 * Aloca uma matriz de inteiros.
 *
 * calloc inicializa todas as posições com zero.
 */
static int **alocarMatrizInteiros(
    int quantidadeLinhas,
    int quantidadeColunas
)
{
    int **matriz;
    int i;

    matriz = (int **) malloc(
        quantidadeLinhas * sizeof(int *)
    );

    if (matriz == NULL)
    {
        return NULL;
    }

    for (i = 0; i < quantidadeLinhas; i++)
    {
        matriz[i] = (int *) calloc(
            quantidadeColunas,
            sizeof(int)
        );

        if (matriz[i] == NULL)
        {
            int j;

            for (j = 0; j < i; j++)
            {
                free(matriz[j]);
            }

            free(matriz);

            return NULL;
        }
    }

    return matriz;
}


/*
 * Aloca uma matriz de valores double.
 */
static double **alocarMatrizDouble(
    int quantidadeLinhas,
    int quantidadeColunas
)
{
    double **matriz;
    int i;

    matriz = (double **) malloc(
        quantidadeLinhas * sizeof(double *)
    );

    if (matriz == NULL)
    {
        return NULL;
    }

    for (i = 0; i < quantidadeLinhas; i++)
    {
        matriz[i] = (double *) calloc(
            quantidadeColunas,
            sizeof(double)
        );

        if (matriz[i] == NULL)
        {
            int j;

            for (j = 0; j < i; j++)
            {
                free(matriz[j]);
            }

            free(matriz);

            return NULL;
        }
    }

    return matriz;
}


/*
 * Libera uma matriz de inteiros.
 */
static void liberarMatrizInteiros(
    int **matriz,
    int quantidadeLinhas
)
{
    int i;

    if (matriz == NULL)
    {
        return;
    }

    for (i = 0; i < quantidadeLinhas; i++)
    {
        free(matriz[i]);
    }

    free(matriz);
}


/*
 * Libera uma matriz de double.
 */
static void liberarMatrizDouble(
    double **matriz,
    int quantidadeLinhas
)
{
    int i;

    if (matriz == NULL)
    {
        return;
    }

    for (i = 0; i < quantidadeLinhas; i++)
    {
        free(matriz[i]);
    }

    free(matriz);
}


void inicializarSimilaridade(
    Similaridade *similaridade
)
{
    if (similaridade == NULL)
    {
        return;
    }

    similaridade->quantidadeClientes = 0;
    similaridade->quantidadeProdutos = 0;

    similaridade->matrizCompras = NULL;
    similaridade->matrizTransposta = NULL;
    similaridade->matrizIntersecao = NULL;
    similaridade->matrizSimilaridade = NULL;

    similaridade->quantidadeCompras = NULL;
}


void liberarSimilaridade(
    Similaridade *similaridade
)
{
    if (similaridade == NULL)
    {
        return;
    }

    liberarMatrizInteiros(
        similaridade->matrizCompras,
        similaridade->quantidadeClientes
    );

    liberarMatrizInteiros(
        similaridade->matrizTransposta,
        similaridade->quantidadeProdutos
    );

    liberarMatrizInteiros(
        similaridade->matrizIntersecao,
        similaridade->quantidadeClientes
    );

    liberarMatrizDouble(
        similaridade->matrizSimilaridade,
        similaridade->quantidadeClientes
    );

    free(similaridade->quantidadeCompras);

    inicializarSimilaridade(similaridade);
}


/*
 * Constrói a matriz densa de compras.
 */
static void construirMatrizCompras(
    Similaridade *similaridade,
    ListaCompras *listaCompras
)
{
    int indiceCliente;

    for (
        indiceCliente = 0;
        indiceCliente < similaridade->quantidadeClientes;
        indiceCliente++
    )
    {
        std::list<int>::iterator produtoAtual;

        produtoAtual =
            listaCompras->compras[indiceCliente].begin();

        while (
            produtoAtual !=
            listaCompras->compras[indiceCliente].end()
        )
        {
            int indiceProduto;

            indiceProduto = *produtoAtual;

            /*
             * A matriz é binária.
             *
             * Mesmo que o cliente tenha comprado o mesmo
             * produto mais de uma vez, a posição continua 1.
             */
            similaridade->matrizCompras
                [indiceCliente]
                [indiceProduto] = 1;

            produtoAtual++;
        }
    }
}


/*
 * Conta a quantidade de produtos distintos
 * comprados por cada cliente.
 */
static void contarComprasClientes(
    Similaridade *similaridade
)
{
    int i;
    int j;

    for (
        i = 0;
        i < similaridade->quantidadeClientes;
        i++
    )
    {
        similaridade->quantidadeCompras[i] = 0;

        for (
            j = 0;
            j < similaridade->quantidadeProdutos;
            j++
        )
        {
            if (
                similaridade->matrizCompras[i][j] == 1
            )
            {
                similaridade->quantidadeCompras[i]++;
            }
        }
    }
}


/*
 * Constrói a transposta da matriz de compras.
 *
 * A possui dimensões:
 * clientes x produtos
 *
 * A transposta possui:
 * produtos x clientes
 */
static void construirMatrizTransposta(
    Similaridade *similaridade
)
{
    int i;
    int j;

    for (
        i = 0;
        i < similaridade->quantidadeClientes;
        i++
    )
    {
        for (
            j = 0;
            j < similaridade->quantidadeProdutos;
            j++
        )
        {
            similaridade->matrizTransposta[j][i] =
                similaridade->matrizCompras[i][j];
        }
    }
}


/*
 * Multiplicação padrão:
 *
 * I = A x A transposta
 */
static void multiplicarMatrizes(
    Similaridade *similaridade
)
{
    int i;
    int j;
    int k;

    for (
        i = 0;
        i < similaridade->quantidadeClientes;
        i++
    )
    {
        for (
            j = 0;
            j < similaridade->quantidadeClientes;
            j++
        )
        {
            int soma;

            soma = 0;

            for (
                k = 0;
                k < similaridade->quantidadeProdutos;
                k++
            )
            {
                soma +=
                    similaridade->matrizCompras[i][k]
                    *
                    similaridade->matrizTransposta[k][j];
            }

            similaridade->matrizIntersecao[i][j] =
                soma;
        }
    }
}


/*
 * Constrói a matriz final utilizando:
 *
 * S[i][j] = 1 - I[i][j] / |P_i|
 */
static void construirMatrizSimilaridade(
    Similaridade *similaridade
)
{
    int i;
    int j;

    for (
        i = 0;
        i < similaridade->quantidadeClientes;
        i++
    )
    {
        for (
            j = 0;
            j < similaridade->quantidadeClientes;
            j++
        )
        {
            if (
                similaridade->quantidadeCompras[i] == 0
            )
            {
                /*
                 * Evita divisão por zero.
                 */
                similaridade->matrizSimilaridade[i][j] =
                    1.0;
            }
            else
            {
                similaridade->matrizSimilaridade[i][j] =
                    1.0 -
                    (
                        (double)
                        similaridade->matrizIntersecao[i][j]
                        /
                        (double)
                        similaridade->quantidadeCompras[i]
                    );
            }
        }
    }
}


int construirSimilaridade(
    Similaridade *similaridade,
    ListaCompras *listaCompras
)
{
    int quantidadeClientes;
    int quantidadeProdutos;

    if (
        similaridade == NULL ||
        listaCompras == NULL
    )
    {
        printf("Parametros invalidos.\n");
        return 0;
    }

    liberarSimilaridade(similaridade);

    quantidadeClientes =
        (int) listaCompras->clientes.size();

    quantidadeProdutos =
        (int) listaCompras->codigosProdutos.size();

    if (
        quantidadeClientes == 0 ||
        quantidadeProdutos == 0
    )
    {
        printf("A lista de compras esta vazia.\n");
        return 0;
    }

    similaridade->quantidadeClientes =
        quantidadeClientes;

    similaridade->quantidadeProdutos =
        quantidadeProdutos;

    /*
     * Matriz A:
     * clientes x produtos
     */
    similaridade->matrizCompras =
        alocarMatrizInteiros(
            quantidadeClientes,
            quantidadeProdutos
        );

    /*
     * Matriz A transposta:
     * produtos x clientes
     */
    similaridade->matrizTransposta =
        alocarMatrizInteiros(
            quantidadeProdutos,
            quantidadeClientes
        );

    /*
     * Matriz de interseção:
     * clientes x clientes
     */
    similaridade->matrizIntersecao =
        alocarMatrizInteiros(
            quantidadeClientes,
            quantidadeClientes
        );

    /*
     * Matriz de similaridade:
     * clientes x clientes
     */
    similaridade->matrizSimilaridade =
        alocarMatrizDouble(
            quantidadeClientes,
            quantidadeClientes
        );

    similaridade->quantidadeCompras =
        (int *) calloc(
            quantidadeClientes,
            sizeof(int)
        );

    if (
        similaridade->matrizCompras == NULL ||
        similaridade->matrizTransposta == NULL ||
        similaridade->matrizIntersecao == NULL ||
        similaridade->matrizSimilaridade == NULL ||
        similaridade->quantidadeCompras == NULL
    )
    {
        printf(
            "Erro de memoria ao construir similaridade.\n"
        );

        liberarSimilaridade(similaridade);

        return 0;
    }

    construirMatrizCompras(
        similaridade,
        listaCompras
    );

    contarComprasClientes(similaridade);

    construirMatrizTransposta(similaridade);

    multiplicarMatrizes(similaridade);

    construirMatrizSimilaridade(similaridade);

    printf("Matriz de similaridade construida.\n");

    return 1;
}


double obterSimilaridade(
    Similaridade *similaridade,
    int indiceCliente1,
    int indiceCliente2
)
{
    if (similaridade == NULL)
    {
        return -1.0;
    }

    if (
        indiceCliente1 < 0 ||
        indiceCliente1 >=
            similaridade->quantidadeClientes ||
        indiceCliente2 < 0 ||
        indiceCliente2 >=
            similaridade->quantidadeClientes
    )
    {
        return -1.0;
    }

    return
        similaridade->matrizSimilaridade
            [indiceCliente1]
            [indiceCliente2];
}


int encontrarClienteMaisSimilar(
    Similaridade *similaridade,
    int indiceCliente
)
{
    int i;
    int indiceMaisSimilar;
    double menorSimilaridade;

    if (similaridade == NULL)
    {
        return -1;
    }

    if (
        indiceCliente < 0 ||
        indiceCliente >=
            similaridade->quantidadeClientes
    )
    {
        return -1;
    }

    indiceMaisSimilar = -1;
    menorSimilaridade = 2.0;

    for (
        i = 0;
        i < similaridade->quantidadeClientes;
        i++
    )
    {
        double valorAtual;

        /*
         * Não compara o cliente com ele mesmo.
         */
        if (i == indiceCliente)
        {
            continue;
        }

        valorAtual =
            similaridade->matrizSimilaridade
                [indiceCliente]
                [i];

        /*
         * Quanto menor a distância, mais similares
         * são os clientes.
         *
         * Similaridade igual a 1 significa que não há
         * produtos em comum.
         */
        if (
            valorAtual < menorSimilaridade &&
            valorAtual < 1.0
        )
        {
            menorSimilaridade = valorAtual;
            indiceMaisSimilar = i;
        }
    }

    return indiceMaisSimilar;
}


void mostrarSimilaridade(
    Similaridade *similaridade,
    ListaCompras *listaCompras,
    int indiceCliente1,
    int indiceCliente2
)
{
    double valor;

    if (
        similaridade == NULL ||
        listaCompras == NULL
    )
    {
        printf("Parametros invalidos.\n");
        return;
    }

    valor = obterSimilaridade(
        similaridade,
        indiceCliente1,
        indiceCliente2
    );

    if (valor < 0.0)
    {
        printf("Indice de cliente invalido.\n");
        return;
    }

    printf(
        "\nCliente 1: indice %d | codigo %s\n",
        indiceCliente1,
        listaCompras->clientes[indiceCliente1]
    );

    printf(
        "Cliente 2: indice %d | codigo %s\n",
        indiceCliente2,
        listaCompras->clientes[indiceCliente2]
    );

    printf(
        "Produtos em comum: %d\n",
        similaridade->matrizIntersecao
            [indiceCliente1]
            [indiceCliente2]
    );

    printf(
        "Quantidade de produtos do cliente %d: %d\n",
        indiceCliente1,
        similaridade->quantidadeCompras[indiceCliente1]
    );

    printf(
        "Similaridade de %d para %d: %.6f\n",
        indiceCliente1,
        indiceCliente2,
        valor
    );
}