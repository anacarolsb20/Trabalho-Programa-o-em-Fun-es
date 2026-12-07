#include <stdio.h> //inclui a biblioteca padrão
#include <string.h> //inclui a biblioteca para manipulação de strings
#include <ctype.h> //inclui a biblioteca para usar a função tolower

#define MAX 100 //define a constante MAX com valor 100

typedef struct { //cria uma struct
    char nome[80]; //char pra armazenar o nome do bairro
    char risco[40]; //char pra armazenar o nivel de risco
} Bairro; //dá o nome Bairro para a struct

void tirar_fim_linha(char *s) { //declara uma função que recebe um ponteiro char e não retorna valor
    s[strcspn(s, "\r\n")] = '\0'; //acha a primera quebra de linha e substitui por \0 (fim de string)
} //fecha a função tirar_fim_linha

void minuscula(const char *origem, char *destino) { //declara a função que le origem e escreve a versão minuscula em destino
    int i = 0; //indice pra percorrer os caracteres da string
    while (origem[i] != '\0') { //loop que vai repetir enquanto não chegar no caractere nulo de fim da string
        destino[i] = (char)tolower((unsigned char)origem[i]); //converte o caractere atual para minusculo e salva em destino
        i++; //avança pro proximo caractere
    } //fecha o while
    destino[i] = '\0'; //garante que destino termine com \0
} //fecha a função minuscula

int carregar_bairros(const char *nome_arquivo, Bairro vet[], int max) { //função que le o arquivo e preenche o vetor de Bairro, retornando quantos bairros foram lidos
    FILE *fp = fopen(nome_arquivo, "r"); //abre o arquivo em modo leitura e guarda o ponteiro do arquivo em fp
    if (fp == NULL) { //verifica se o arquivo não abriu
        return -1; //retorna -1 indicando falha ao abrir o arquivo
    } //fecha o if

    char linha[150]; //buffer temporario pra ler cada linha do arquivo
    int total = 0; //contador de bairros validos carregados

    while (total < max && fgets(linha, sizeof(linha), fp) != NULL) { //le linha a linha enquanto houver espaço no vetor e o fgets naõ atingir o fim do arquivo
        tirar_fim_linha(linha); //remove o \r ou \n do fim da linha lida
        if (linha[0] == '\0') continue; //se a linha ficou vazia pula para a proxima iteração do while

        char *sep = strchr(linha, ';'); //procura o primeiro ponto e virgula na linha e devolve o endereço dele
        if (sep == NULL) continue; //se não houver ponto e virgula ignora a linha e vai para a proxima

        *sep = '\0'; //troca o ; por \0 dividindo a linha em duas strings, o nome e o risco
        strcpy(vet[total].nome, linha); //copia o nome do bairro pro campo nome da posição total do vetor
        strcpy(vet[total].risco, sep + 1); //copia o texto apos ; para o campo risco
        total++; //incrementa a quantidade de bairros carregados
    } //fecha o while

    fclose(fp); //fecha o arquivo
    return total; //retorna o total de bairros lidos
} //fecha a função carregar_bairros

void buscar_bairro(const Bairro vet[], int total, const char *busca, char *risco_out, int *encontrado_out) { //função que procura busca em vet e devolve os resultados por referencia
    char busca_min[80]; //armazena o termo buscado em minusculas
    char bairro_min[80]; //armazena o nome de cada bairro do vetor em minusculas durante a comparação

    minuscula(busca, busca_min); //converte o que o usuario digitou em minusculas
    *encontrado_out = 0; //inicializa por referencia o indicador de encontrado como 0 (falso)

    for (int i = 0; i < total; i++) { //percorre todos os bairros carregados
        minuscula(vet[i].nome, bairro_min); //converte o nome do bairro atual para minusculas
        if (strcmp(busca_min, bairro_min) == 0) { //compara as strings em minusculas
            strcpy(risco_out, vet[i].risco); //escreve o risco encontrado na variavel apontada por risco_out
            *encontrado_out = 1; //marca por referencia que o bairro foi encontrado
            return; //encerra a funçãõ depois de achar o bairro
        } //fecha o if
    } //fecha o for
} //fecha a função buscar_bairro

int main(void) { //inicia a função main
    Bairro bairros[MAX]; //cria o vetor de structs com capacidade para MAX bairros
    int total = carregar_bairros("bairros.txt", bairros, MAX); //carrega os dados do arquivo e guarda a quantidade lida em total

    if (total < 0) { //checa se ocorreu erro na abertura do arquivo
        printf("Nao foi possivel abrir o arquivo bairros.txt\n"); //informa o erro ao usuario
        return 1; //encerra o programa com codigo de erro 1
    } //fecha if

    char busca[80]; //buffer pra guardar o nome do bairro digitado pelo usuario
    printf("Digite o nome do bairro (sem acento): "); //exibe a mensagem pedindo a entrada ao usuario
    if (fgets(busca, sizeof(busca), stdin) == NULL) { //le a linha digitada, se falhar entra no if
        return 1; //encerra o programa com codigo 1 em caso de falha
    } //fecha o if
    tirar_fim_linha(busca); //remove o \n capturado pelo fgets

    char risco[40]; //variavel que receberá o risco encontrado pela funçaõ
    int achou = 0; //variavel local que será alterada
    buscar_bairro(bairros, total, busca, risco, &achou); //chama a função passando risco e &achou por referencia

    if (achou) { //verdadeiro se achou for diferente de 0
        printf("Risco: %s\n", risco); //imprime o risco do bairro encontrado
    } else { //caso não tenho encontrado
        printf("Bairro nao encontrado.\n"); //informa que não foi encontrado
    } //fecha o if-else

    return 0; //indica que o programa terminou sem erros
} //fecha a main
