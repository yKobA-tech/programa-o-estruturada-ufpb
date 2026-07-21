#include "lista_compras.h"


/*
 * Cria uma cópia de uma string utilizando apenas
 * recursos da linguagem C.
 */
static char *copiarTexto(const char *texto)
{
    char *copia;
    size_t tamanho;

    if (texto == NULL)
    {
        return NULL;
    }

    tamanho = strlen(texto);

    copia = (char *) malloc((tamanho + 1) * sizeof(char));

    if (copia == NULL)
    {
        return NULL;
    }

    strcpy(copia, texto);

    return copia;
}


/*
 * Remove '\n' e '\r' do final de uma string.
 */
static void removerQuebraLinha(char *texto)
{
    int tamanho;

    if (texto == NULL)
    {
        return;
    }

    tamanho = (int) strlen(texto);

    while (
        tamanho > 0 &&
        (
            texto[tamanho - 1] == '\n' ||
            texto[tamanho - 1] == '\r'
        )
    )
    {
        texto[tamanho - 1] = '\0';
        tamanho--;
    }
}


/*
 * Converte o código do cliente em uma chave numérica.
 *
 * Cada caractere é colocado em uma parte diferente do
 * número. Isso preserva inclusive zeros no começo.
 *
 * Essa implementação considera códigos de cliente com
 * no máximo 8 caracteres, como os códigos da base fornecida.
 *
 * Exemplo:
 * "99CL9Y01"
 */
unsigned long long criarChaveCliente(
    const char *codigoCliente
)
{
    unsigned long long chave;
    int indiceCaractere;

    chave = 0;
    indiceCaractere = 0;

    while (
        codigoCliente[indiceCaractere] != '\0' &&
        indiceCaractere < 8
    )
    {
        chave = chave << 8;

        chave = chave |
            (unsigned char) codigoCliente[indiceCaractere];

        indiceCaractere++;
    }

    /*
     * Inclui o tamanho para evitar que códigos de tamanhos
     * diferentes produzam a mesma representação.
     */
    chave = chave ^ (unsigned long long) indiceCaractere;

    return chave;
}


void inicializarListaCompras(ListaCompras *base)
{
    if (base == NULL)
    {
        return;
    }

    base->clientes.clear();
    base->mapaClientes.clear();

    base->codigosProdutos.clear();
    base->nomesProdutos.clear();
    base->mapaProdutos.clear();

    base->compras.clear();
}


void liberarListaCompras(ListaCompras *base)
{
    int indiceCliente;
    int indiceProduto;

    if (base == NULL)
    {
        return;
    }

    /*
     * Libera os códigos dos clientes.
     */
    for (
        indiceCliente = 0;
        indiceCliente < (int) base->clientes.size();
        indiceCliente++
    )
    {
        free(base->clientes[indiceCliente]);
    }

    /*
     * Libera os nomes dos produtos.
     */
    for (
        indiceProduto = 0;
        indiceProduto < (int) base->nomesProdutos.size();
        indiceProduto++
    )
    {
        free(base->nomesProdutos[indiceProduto]);
    }

    base->clientes.clear();
    base->mapaClientes.clear();

    base->codigosProdutos.clear();
    base->nomesProdutos.clear();
    base->mapaProdutos.clear();

    base->compras.clear();
}


int carregarBase(
    ListaCompras *base,
    const char *nomeArquivo
)
{
    FILE *arquivo;

    char linha[1000];
    char codigoCliente[TAM_CODIGO_CLIENTE];
    char nomeProduto[TAM_NOME_PRODUTO];

    int dataCompra;
    int codigoProduto;

    unsigned long long chaveCliente;

    char *copiaCodigoCliente;
    char *copiaNomeProduto;

    int indiceCliente;
    int indiceProduto;

    std::map<unsigned long long, int>::iterator clienteEncontrado;
    std::map<int, int>::iterator produtoEncontrado;

    if (base == NULL || nomeArquivo == NULL)
    {
        printf("Parametros invalidos.\n");
        return 0;
    }

    /*
     * Limpa possíveis dados anteriores.
     */
    liberarListaCompras(base);

    arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL)
    {
        printf(
            "Erro ao abrir o arquivo: %s\n",
            nomeArquivo
        );

        return 0;
    }

    /*
     * Ignora o cabeçalho.
     */
    if (fgets(linha, sizeof(linha), arquivo) == NULL)
    {
        printf("O arquivo esta vazio.\n");

        fclose(arquivo);
        return 0;
    }

    /*
     * =====================================================
     * PRIMEIRA PASSAGEM
     * =====================================================
     *
     * Descobre os clientes e produtos distintos.
     */
    while (
        fgets(linha, sizeof(linha), arquivo) != NULL
    )
    {
        codigoCliente[0] = '\0';
        nomeProduto[0] = '\0';

        /*
         * O formato esperado é:
         *
         * DATA;CLIENTE;PRODUTO;NOME
         */
        if (
            sscanf(
                linha,
                "%d,%29[^,],%d,%299[^\r\n]",
                &dataCompra,
                codigoCliente,
                &codigoProduto,
                nomeProduto
                
            ) != 4
        )
        {
            /*
             * Linha inválida: ignora e continua.
             */
            continue;
        }

        removerQuebraLinha(nomeProduto);

        /*
         * ---------------------------------------------
         * Cadastro do cliente
         * ---------------------------------------------
         */
        chaveCliente =
            criarChaveCliente(codigoCliente);

        clienteEncontrado =
            base->mapaClientes.find(chaveCliente);

        if (
            clienteEncontrado ==
            base->mapaClientes.end()
        )
        {
            copiaCodigoCliente =
                copiarTexto(codigoCliente);

            if (copiaCodigoCliente == NULL)
            {
                printf(
                    "Erro de memoria ao cadastrar cliente.\n"
                );

                fclose(arquivo);
                liberarListaCompras(base);

                return 0;
            }

            indiceCliente =
                (int) base->clientes.size();

            base->clientes.push_back(
                copiaCodigoCliente
            );

            base->mapaClientes[chaveCliente] =
                indiceCliente;
        }

        /*
         * ---------------------------------------------
         * Cadastro do produto
         * ---------------------------------------------
         */
        produtoEncontrado =
            base->mapaProdutos.find(codigoProduto);

        if (
            produtoEncontrado ==
            base->mapaProdutos.end()
        )
        {
            copiaNomeProduto =
                copiarTexto(nomeProduto);

            if (copiaNomeProduto == NULL)
            {
                printf(
                    "Erro de memoria ao cadastrar produto.\n"
                );

                fclose(arquivo);
                liberarListaCompras(base);

                return 0;
            }

            indiceProduto =
                (int) base->codigosProdutos.size();

            base->codigosProdutos.push_back(
                codigoProduto
            );

            base->nomesProdutos.push_back(
                copiaNomeProduto
            );

            base->mapaProdutos[codigoProduto] =
                indiceProduto;
        }
    }

    /*
     * Cria uma lista vazia para cada cliente.
     */
    base->compras.resize(
        base->clientes.size()
    );

    /*
     * =====================================================
     * SEGUNDA PASSAGEM
     * =====================================================
     */

    rewind(arquivo);

    /*
     * Ignora novamente o cabeçalho.
     */
    fgets(linha, sizeof(linha), arquivo);

    while (
        fgets(linha, sizeof(linha), arquivo) != NULL
    )
    {
        codigoCliente[0] = '\0';
        nomeProduto[0] = '\0';

        if (
            sscanf(
                linha,
                "%d,%29[^,],%d,%299[^\r\n]",
                &dataCompra,
                codigoCliente,
                &codigoProduto,
                nomeProduto
            ) != 4
        )
        {
            continue;
        }

        chaveCliente =
            criarChaveCliente(codigoCliente);

        clienteEncontrado =
            base->mapaClientes.find(chaveCliente);

        produtoEncontrado =
            base->mapaProdutos.find(codigoProduto);

        if (
            clienteEncontrado !=
                base->mapaClientes.end()
            &&
            produtoEncontrado !=
                base->mapaProdutos.end()
        )
        {
            indiceCliente =
                clienteEncontrado->second;

            indiceProduto =
                produtoEncontrado->second;

            base->compras[indiceCliente].push_back(
                indiceProduto
            );
        }
    }

    fclose(arquivo);

    printf("Base carregada com sucesso.\n");

    printf(
        "Quantidade de clientes: %d\n",
        (int) base->clientes.size()
    );

    printf(
        "Quantidade de produtos: %d\n",
        (int) base->codigosProdutos.size()
    );

    return 1;
}


void mostrarComprasCliente(
    ListaCompras *base,
    const char *codigoCliente
)
{
    unsigned long long chaveCliente;

    std::map<unsigned long long, int>::iterator
        clienteEncontrado;

    std::list<int>::iterator produtoAtual;

    int indiceCliente;
    int indiceProduto;
    int numeroCompra;

    if (base == NULL || codigoCliente == NULL)
    {
        printf("Parametros invalidos.\n");
        return;
    }

    chaveCliente =
        criarChaveCliente(codigoCliente);

    clienteEncontrado =
        base->mapaClientes.find(chaveCliente);

    if (
        clienteEncontrado ==
        base->mapaClientes.end()
    )
    {
        printf(
            "Cliente %s nao encontrado.\n",
            codigoCliente
        );

        return;
    }

    indiceCliente =
        clienteEncontrado->second;

    printf("\nCliente: %s\n", codigoCliente);

    printf(
        "Indice interno: %d\n",
        indiceCliente
    );

    printf("Produtos comprados:\n");

    if (base->compras[indiceCliente].empty())
    {
        printf("Nenhuma compra encontrada.\n");
        return;
    }

    numeroCompra = 1;

    produtoAtual =
        base->compras[indiceCliente].begin();

    while (
        produtoAtual !=
        base->compras[indiceCliente].end()
    )
    {
        indiceProduto = *produtoAtual;

        printf(
            "%d. Codigo: %d | Produto: %s\n",
            numeroCompra,
            base->codigosProdutos[indiceProduto],
            base->nomesProdutos[indiceProduto]
        );

        numeroCompra++;
        produtoAtual++;
    }
}