#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <time.h>       
#include <ctype.h>      

#define MAX_PALAVRAS 100    
#define TAM_MAX 50          

// Função para limpar o buffer do teclado
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Exibe as regras do jogo
void exibirRegras() {
    printf("=====================================\n");
    printf("         JOGO DA FORCA - ANIMAIS     \n");
    printf("=====================================\n");
    printf("REGRAS:\n");
    printf("- Voce deve adivinhar o nome de um animal.\n");
    printf("- Voce tem 6 chances de errar.\n");
    printf("- Cada letra errada faz o boneco da forca aparecer.\n");
    printf("- O jogo termina quando voce acertar a palavra\n");
    printf("  ou errar 6 vezes.\n");
    printf("=====================================\n\n");
}

// Exibe o menu principal e retorna a opção escolhida
int exibirMenuInicial() {
    int opcao;
    do {
        printf("=====================================\n");
        printf("          BEM-VINDO AO JOGO DA FORCA\n");
        printf("=====================================\n");
        printf("1. Iniciar Jogo\n");
        printf("2. Regras da Forca\n");
        printf("3. Sair\n");
        printf("Escolha uma opcao (1-3): ");
        
        // Verifica se a entrada é válida
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida!\n");
            limparBuffer(); 
            opcao = 0;
        } else {
            limparBuffer(); 
        }
    } while (opcao < 1 || opcao > 3); // repete até opção válida
    
    return opcao;
}

// Desenha o boneco da forca conforme a quantidade de erros
void desenharForca(int erros) {
    printf("\n");
    printf(" _______\n");
    printf("|       |\n");
    printf("|       %c\n", (erros >= 1) ? 'O' : ' ');
    printf("|      %c%c%c\n", (erros >= 3) ? '/' : ' ', (erros >= 2) ? '|' : ' ', (erros >= 4) ? '\\' : ' ');
    printf("|      %c %c\n", (erros >= 5) ? '/' : ' ', (erros >= 6) ? '\\' : ' ');
    printf("|\n");
    printf("=========\n");
}

// Verifica se a letra já foi tentada antes
int letraJaTentada(char letra, char tentativas[], int qtd) {
    int i;
    for (i = 0; i < qtd; i++) {
        if (tentativas[i] == letra) return 1; 
    }
    return 0; 
}

// Verifica se a letra existe na palavra secreta
int letraNaPalavra(char letra, char palavra[]) {
    int i;
    for (i = 0; palavra[i] != '\0'; i++) {
        if (palavra[i] == letra) return 1; 
    }
    return 0;
}

// Verifica se o jogador completou corretamente a palavra
int palavraCompleta(char resposta[], char palavra[]) {
    return strcmp(resposta, palavra) == 0; 
}

// Função principal da lógica do jogo da forca
void jogar(char palavra[]) {
    int i, erros = 0;
    char resposta[TAM_MAX];       // Palavra com letras adivinhadas (_ _ _ _)
    char tentativas[26];          // Letras que o jogador já tentou
    int qtdTentativas = 0;
    char letra;
    int tam = strlen(palavra);    // Tamanho da palavra secreta

    // Inicializa resposta com "_"
    for (i = 0; i < tam; i++) resposta[i] = '_';
    resposta[tam] = '\0';

    
    while (erros < 6) {
        desenharForca(erros);

        // Exibe quantas chances restam
        printf("Voce tem %d chance%s restante%s.\n",
               6 - erros,
               (6 - erros) == 1 ? "" : "s",
               (6 - erros) == 1 ? "" : "s");

        // Exibe a palavra atual com as letras adivinhadas
        printf("\nPalavra: ");
        for (i = 0; i < tam; i++) {
            printf("%c ", resposta[i]);
        }

        // Exibe letras já tentadas
        printf("\nTentativas: ");
        for (i = 0; i < qtdTentativas; i++) {
            printf("%c ", tentativas[i]);
        }

        // Entrada da letra
        char entrada[100];
        printf("\nDigite uma letra: ");
        fgets(entrada, sizeof(entrada), stdin);
        entrada[strcspn(entrada, "\n")] = '\0'; // remove '\n'

        // Valida se foi apenas uma letra
        if (strlen(entrada) != 1) {
            printf("Entrada invalida! Digite apenas UMA letra.\n");
            continue;
        }
		// valida se foi uma letra
        if (!isalpha(entrada[0])) {
            printf("Entrada invalida! Sao aceitas apenas letras (A-Z).\n");
            continue;
        }

        letra = tolower(entrada[0]); // converte para minúscula

        // Verifica se a letra já foi usada
        if (letraJaTentada(letra, tentativas, qtdTentativas)) {
            printf("Voce ja tentou a letra '%c' antes. Tente outra!\n", letra);
            continue;
        }

        
        tentativas[qtdTentativas++] = letra;

        // Se a letra estiver na palavra, atualiza resposta
        if (letraNaPalavra(letra, palavra)) {
            for (i = 0; i < tam; i++) {
                if (palavra[i] == letra) resposta[i] = letra;
            }

            // Verifica se a palavra foi completada
            if (palavraCompleta(resposta, palavra)) {
                desenharForca(erros);
                printf("\n=====================================\n");
                printf("PARABENS! VOCE ACERTOU, A PALAVRA: %s \n", palavra);
                printf("=====================================\n");
                return;
            }
        } else {
            erros++; 
        }
    }

    // Caso o jogador perca
    desenharForca(erros);
    printf("\n Voce perdeu! A palavra era: %s\n", palavra);
}

// Carrega as palavras do arquivo palavras.txt
int carregarPalavras(char palavras[MAX_PALAVRAS][TAM_MAX]) {
    FILE *arquivo = fopen("palavras.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir palavras.txt\n");
        return 0;
    }

    int i = 0;
    while (i < MAX_PALAVRAS && fgets(palavras[i], TAM_MAX, arquivo) != NULL) {
        palavras[i][strcspn(palavras[i], "\n")] = '\0'; 
        i++;
    }

    fclose(arquivo);
    return i; // retorna quantidade de palavras carregadas
}

// Função principal
int main() {
    char palavras[MAX_PALAVRAS][TAM_MAX];
    int total;
    char jogarNovamente;

    while (1) {
        int opcao = exibirMenuInicial(); // exibe menu e pega a escolha do usuário

        if (opcao == 2) {
            exibirRegras();
            printf("Pressione ENTER para voltar ao menu...\n");
            getchar();
            continue;
        }

        if (opcao == 3) {
            printf("Saindo do jogo. Ate logo!\n");
            return 0; 
        }

        // Carrega palavras e inicia o jogo
        srand(time(NULL)); // semente aleatória
        total = carregarPalavras(palavras);
        if (total == 0) return 1;

        do {
            int indice = rand() % total; // escolhe palavra aleatória
            jogar(palavras[indice]);

            // Pergunta se deseja jogar novamente
            do {
                printf("\nDeseja jogar novamente? (s/n): ");
                scanf(" %c", &jogarNovamente);
                limparBuffer();

                jogarNovamente = tolower(jogarNovamente);

                if (jogarNovamente != 's' && jogarNovamente != 'n') {
                    printf("Entrada invalida! Digite apenas 's' para sim ou 'n' para nao.\n");
                }
            } while (jogarNovamente != 's' && jogarNovamente != 'n');

        } while (jogarNovamente == 's'); // continua se for 's'
    }

    return 0;
}

