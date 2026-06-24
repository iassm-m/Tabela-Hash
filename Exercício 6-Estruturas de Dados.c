// Exercício 6 -- Tabela Hash (Hashing)
// Iasmim da Silva Mann José - 1250109566

#include <stdio.h>  // Biblioteca para entrada e saída
#include <stdlib.h> // Biblioteca para alocação dinâmica de memória (malloc, free)
#include <string.h> // Biblioteca para manipulação de strings

#define TAM 105 // Define o tamanho da tabela hash (usar número primo ajuda a distribuir melhor as chaves)

// Estrutura para representar uma pessoa no dicionário

typedef struct Pessoa
{                        // O typedef cria um apelido e permite que eu declare variáveis sem precisar escreve 'struct' antes toda vez. (Pode ser utilizado apenas o struct sem o typedef, mas ai teria que escrever 'struct Pessoa' toda vez que quiser declarar uma variável do tipo Pessoa.)
    char nome[50];       // Nome da pessoa
    char cpf[15];        // Atributo CPF da pessoa (chave única para identificação)
    char telefone[20];   // Atributo Telefone da pessoa
    char profissao[30];  // Atributo Profissão da pessoa
    struct Pessoa *prox; // Ponteiro para o próximo elemento na lista (para tratamento de colisões)
} Pessoa;

// Vetor de ponteiros para as listas de pessoas (tabela hash)
Pessoa *tabelaHash[TAM];

// Função de hash para transformar a string em índice da tabela
unsigned int hash(const char *chave)
{                       //"const char *chave" é um ponteiro para uma string constante, ou seja, a função não pode modificar a string apontada por "chave". Isso é útil para garantir que a função de hash não altere os dados de entrada, proporcionando segurança e clareza no código. O tipo "unsigned int" é usado para garantir que o valor retornado seja sempre positivo, o que é importante para índices de tabelas hash.
    unsigned int h = 0; // Variável para armazenar o valor do hash, 'h' pode ser abreviação de "hashValue" ou "hashCode", e é inicializada com 0.
    while (*chave)
    {
        h = (h * 31 + *chave) % TAM; // Função de hash simples para multiplicar o valor atual de 'h' por 31 (um número primo) e adiciona o valor ASCII do caractere atual da string (obtido por '*chave') modulado pelo tamanho da tabela hash (TAM). O operador '%' é usado para garantir que o índice resultante esteja dentro dos limites da tabela hash, impedindo o tal "overflow", que é quando a quantidade de dados/caracteres ultrapassa a capacidade da tabela, e pode causar erros ou perda de dados (colisões).
        chave++;
    }
    return h; // Retorna o índice calculado para a chave fornecida, que será usado para armazenar ou buscar a pessoa na tabela hash.
}

// Função para inserir um novo registro de pessoa na tabela hash
void inserir(const char *nome, const char *cpf, const char *telefone, const char *profissao)
{
    unsigned int h = hash(nome);                     // Calcula o índice da tabela hash usando a função de hash com o nome da pessoa como chave
    Pessoa *novo = (Pessoa *)malloc(sizeof(Pessoa)); // Aloca memória para um novo 'nó' do tipo Pessoa, que representará o novo registro a ser inserido na tabela hash.
    strcpy(novo->nome, nome);                        // Copia o nome fornecido para o campo 'nome' do novo registro
    strcpy(novo->cpf, cpf);                          // Copia o CPF fornecido para o campo 'cpf' do novo registro
    strcpy(novo->telefone, telefone);                // Copia o telefone fornecido para o campo 'telefone' do novo registro
    strcpy(novo->profissao, profissao);              // Copia a profissão fornecida para o campo 'profissão' do novo registro
    novo->prox = tabelaHash[h];                      // O ponteiro 'prox' do novo registro aponta para o início da lista existente na posição 'h' da tabela hash, permitindo a inserção do novo registro no início da lista (tratamento de colisões)
    tabelaHash[h] = novo;                            // O ponteiro na posição 'h' da tabela é atualizado para apontar para o novo registro, entrando sem problemas na tabela hash, mesmo que já exista um registro com o mesmo índice (colisão).
}

// Função para buscar uma pessoa pelo nome
Pessoa *buscar(const char *nome)
{
    unsigned int h = hash(nome);   // Calcula o índice da tabela hash usando a função de hash com o nome da pessoa como chave
    Pessoa *atual = tabelaHash[h]; // Inicia a busca na posição 'h' da tabela hash, onde o ponteiro 'atual' aponta para o início da lista de pessoas naquela posição
    while (atual)
    { // Enquanto houver registros na lista (enquanto 'atual' não for NULL)
        if (strcmp(atual->nome, nome) == 0)
        {                 // Compara o nome do registro atual com o nome buscado usando strcmp, que retorna 0 se as strings forem iguais
            return atual; // Se encontrar uma correspondência, retorna um ponteiro para a pessoa encontrada
        }
        atual = atual->prox; // Move para o próximo registro na lista (tratamento de colisões)
    }
    return NULL; // Se não encontrar a pessoa, retorna NULL (nulo), para indicar que a busca foi mal-sucedida.
}

// Remover um registro de pessoa pelo nome
void remover(const char *nome)
{
    unsigned int h = hash(nome);   // Calcula o índice da tabela hash usando a função de hash com o nome da pessoa como chave
    Pessoa *atual = tabelaHash[h]; // Inicia a busca na posição 'h' da tabela hash, onde o ponteiro 'atual' aponta para o início da lista de pessoas naquela posição
    Pessoa *anterior = NULL;       // Ponteiro para manter referência ao registro anterior durante a busca
    while (atual)
    { // Enquanto houver registros na lista (enquanto 'atual' não for NULL)
        if (strcmp(atual->nome, nome) == 0)
        { // Compara o nome do registro atual com o nome buscado usando strcmp, que retorna 0 se as strings forem iguais
            if (anterior)
            { // Se houver um registro anterior, ajusta o ponteiro 'prox' do registro anterior para pular o registro atual
                anterior->prox = atual->prox;
            }
            else
            { // Se não houver um registro anterior, significa que o registro a ser removido é o primeiro da lista, então atualiza o ponteiro da tabela hash para apontar para o próximo registro
                tabelaHash[h] = atual->prox;
            }
            free(atual); // Libera a memória alocada para o registro removido
            return;      // Sai da função após remover a pessoa
        }
        anterior = atual;    // Atualiza o ponteiro 'anterior' para o registro atual antes de avançar para o próximo
        atual = atual->prox; // Move para o próximo registro na lista (tratamento de colisões)
    }
    printf("Registro não encontrado.\n"); // Se não encontrar a pessoa, exibe uma mensagem indicando que a remoção não foi possível.
}

// Exemplo de uso do dicionário
int main()
{
    int opcao;
    char nome[50], cpf[15], telefone[20], profissao[30];
    Pessoa *p;

    do
    {
        printf("--- MENU '''\n");
        printf("1. Inserir pessoa\n");
        printf("2. Buscar pessoa\n");
        printf("3. Remover pessoa\n");
        printf("4. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // Limpa o buffer de entrada (ENTER)

        switch (opcao)
        {
        case 1:
            printf("Digite o Nome: ");
            fgets(nome, sizeof(nome), stdin);
            nome[strcspn(nome, "\n")] = 0; // Remove o newline "\n" (quebra de linha quando aperta ENTER), indica ao programa que o cursor deve ir para o início da próxima linha, e não deixar um espaço em branco no final do nome.
            printf("Digite o CPF: ");
            fgets(cpf, sizeof(cpf), stdin); // Lê o CPF do usuário e armazena na variável 'cpf'
            cpf[strcspn(cpf, "\n")] = 0;    // Remove o newline "\n" do CPF, para evitar problemas na comparação de strings e na exibição dos dados.
            printf("Digite o Telefone: ");
            fgets(telefone, sizeof(telefone), stdin); // Lê o telefone do usuário e armazena na variável 'telefone'
            telefone[strcspn(telefone, "\n")] = 0;    //
            printf("Digite a Profissao: ");
            fgets(profissao, sizeof(profissao), stdin); // Lê a profissão do usuário e armazena na variável 'profissão'
            profissao[strcspn(profissao, "\n")] = 0;    //
            inserir(nome, cpf, telefone, profissao);    // Chama a função 'inserir' para adicionar a nova pessoa à tabela hash
            break;

        case 2:
            printf("Digite o Nome para buscar: ");
            fgets(nome, sizeof(nome), stdin);
            nome[strcspn(nome, "\n")] = 0; // Remove o newline "\n" do nome buscado
            p = buscar(nome);              // Chama a função 'buscar' para encontrar a pessoa pelo nome
            if (p)
            { // Se a pessoa for encontrada, exibe seus detalhes
                printf("Nome: %s\nCPF: %s\nTelefone: %s\nProfissao: %s\n", p->nome, p->cpf, p->telefone, p->profissao);
            }
            else
            {
                printf("Pessoa nao encontrada.\n"); // Se a pessoa não for encontrada, exibe uma mensagem indicando isso
            }
            break;

        case 3:
            printf("Digite o Nome para remover: ");
            fgets(nome, sizeof(nome), stdin);
            nome[strcspn(nome, "\n")] = 0; // Remove o newline "\n" do nome a ser removido
            remover(nome);                 // Chama a função 'remover' para excluir a pessoa pelo nome
            break;

        case 4:
            printf("Encerrando...\n"); // Exibe uma mensagem de saída
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n"); // Se o usuário escolher uma opção inválida, exibe uma mensagem de erro
        }
    } while (opcao != 4); // O loop continua até que o usuário escolha a opção de sair (4)

    return 0; // Retorna 0 para indicar que o programa terminou com sucesso
}
