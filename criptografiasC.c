#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ==== definicoes ==== */

// Cifras
void criptografar_a1z26();
void descriptografar_a1z26();
void decifrar_a1z26(char entrada[]);
void criptografar_cesar(char texto[], int chave);
void descriptografar_cesar(char texto[], int chave);
void criptografar_transposicao(char texto[], int chave);
void descriptografar_transposicao(char texto[], int chave);
void criptografar_substituicao(char texto[], char alfabeto[]);
void descriptografar_substituicao(char texto[], char alfabeto[]);
int montar_alfabeto(char chave[], char alfabeto[]);

// Submenus
void menu_a1z26();
void menu_cesar();
void menu_transposicao();
void menu_substituicao();
void menu_aprenda();

// Explicacoes
void tela_inicial();
void explicar_a1z26();
void explicar_cesar();
void explicar_transposicao();
void explicar_substituicao();

// Auxiliares
int ler_numero();
int ler_linha(char destino[], int tamanho);
int confirmar_voltar();
void pausar();
void limpar_tela();
void sair();

/* ==== historico das mensagens criptografadas ==== */

char ultima_a1z26[6000] = "";
char ultima_cesar[1500] = "";
char ultima_transposicao[1500] = "";
char ultima_substituicao[1500] = "";

/* ==== funcao auxiliar ==== */

// le um numero e limpa o resto da linha
// devolve -1 se nao for numero e 0 se a entrada acabou (EOF)
int ler_numero() {
    int numero = -1, c;
    int r = scanf("%d", &numero);

    if (r == EOF) {
        return 0;
    }
    if (r != 1) {
        numero = -1;
    }
    while ((c = getchar()) != '\n' && c != EOF);
    return numero;
}

// le uma linha inteira para o vetor (descarta o excesso) e devolve o tamanho lido
int ler_linha(char destino[], int tamanho) {
    int c, n = 0;

    while ((c = getchar()) != '\n' && c != EOF) {
        if (n < tamanho - 1) {
            destino[n++] = c;
        }
    }
    destino[n] = '\0';
    return n;
}

// espera o usuario apertar ENTER (usado nas telas de leitura)
void pausar() {
    int c;

    printf("\nPressione ENTER para continuar...");
    while ((c = getchar()) != '\n' && c != EOF);
}

// pergunta se quer voltar, devolve 1 para sim e 0 para nao
int confirmar_voltar() {
    int resposta, c;

    printf("Tem certeza que deseja voltar? O historico sera apagado (s/n): ");
    resposta = getchar();

    c = resposta;
    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    if (resposta == EOF) {
        return 1;   // entrada acabou, deixa sair
    }
    return resposta == 's' || resposta == 'S';
}

// limpa a tela do terminal
void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void sair() {
        printf("Encerrando o programa...\n");
}

/* A1Z26 */

void criptografar_a1z26() {
    char texto[1500];
    int c, n = 0, valido = 1, pos = 0;

    printf("Digite o texto: ");

    while ((c = getchar()) != '\n' && c != EOF) {
        if (n < 1499) {
            texto[n++] = c;
        }
    }
    texto[n] = '\0';

    // so aceita letras e espacos
    for (int i = 0; texto[i] != '\0'; i++) {
        if (!((texto[i] >= 'A' && texto[i] <= 'Z') ||
              (texto[i] >= 'a' && texto[i] <= 'z') ||
               texto[i] == ' ')) {
            valido = 0;
        }
    }

    if (n == 0 || !valido) {
        printf("Entrada invalida: use apenas letras e espacos.\n");
        return;
    }

    // monta o texto cifrado em ultima_a1z26 (para poder descriptografar depois)
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            pos += sprintf(ultima_a1z26 + pos, "^%d ", texto[i] - 'A' + 1);   // '^' quando ha letra maiuscula
        } else if (texto[i] >= 'a' && texto[i] <= 'z') {
            pos += sprintf(ultima_a1z26 + pos, "%d ", texto[i] - 'a' + 1);
        } else {
            pos += sprintf(ultima_a1z26 + pos, "/ ");
        }
    }
    ultima_a1z26[pos] = '\0';

    printf("Cifrado: %s\n", ultima_a1z26);
}

void descriptografar_a1z26() {
    char entrada[6000];
    int c, n = 0;

    printf("Digite os numeros: ");

    while ((c = getchar()) != '\n' && c != EOF) {
        if (n < 5999) {
            entrada[n++] = c;
        }
    }
    entrada[n] = '\0';

    decifrar_a1z26(entrada);
}

// converte uma sequencia de numeros em texto, mostrando o resultado
void decifrar_a1z26(char entrada[]) {
    char resultado[6000];
    int c, r = 0;
    int valido = 1;
    int numero = 0;
    int lendo = 0;
    int maiuscula = 0;

    for (int i = 0; valido; i++) {
        c = entrada[i];

        if (c >= '0' && c <= '9') {
            numero = numero * 10 + (c - '0');
            lendo = 1;
            if (numero > 26) {
                valido = 0;
            }
        } else if (c == '^') {
            // ^ so pode vir antes de um numero
            if (lendo || maiuscula) {
                valido = 0;
            } else {
                maiuscula = 1;
            }
        } else if (c == ' ' || c == '/' || c == '\0') {
            if (lendo) {
                if (numero < 1) {
                    valido = 0;
                } else {
                    resultado[r++] = (maiuscula ? 'A' : 'a') + numero - 1;
                }
                numero = 0;
                lendo = 0;
                maiuscula = 0;
            } else if (maiuscula) {
                valido = 0;   // ^ sem numero depois
            }

            if (valido && c == '/') {
                resultado[r++] = ' ';
            }
            if (c == '\0') {
                break;
            }
        } else {
            valido = 0;   // qualquer outro caractere (letras, simbolos)
        }
    }
    resultado[r] = '\0';

    if (!valido || r == 0) {
        printf("Entrada invalida: use numeros de 1 a 26 separados por espaco,\n");
        printf("'/' entre palavras e '^' antes de letras maiusculas.\n");
        return;
    }

    printf("Resultado: %s\n", resultado);
}

/* Cifra de Cesar */

void criptografar_cesar(char texto[], int chave) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = (texto[i] - 'A' + chave) % 26 + 'A';
        }
        else if (texto[i] >= 'a' && texto[i] <= 'z') {
            texto[i] = (texto[i] - 'a' + chave) % 26 + 'a';
        }
    }
}

void descriptografar_cesar(char texto[], int chave) {
    criptografar_cesar(texto, 26 - chave);
}

/* Cifra de Transposicao */

void criptografar_transposicao(char texto[], int chave) {
    char resultado[1500];
    int n = strlen(texto);
    int r = 0;

    // le o texto de chave em chave, coluna por coluna
    for (int coluna = 0; coluna < chave; coluna++) {
        for (int i = coluna; i < n; i += chave) {
            resultado[r++] = texto[i];
        }
    }
    resultado[r] = '\0';

    strcpy(texto, resultado);
}

void descriptografar_transposicao(char texto[], int chave) {
    char resultado[1500];
    int n = strlen(texto);
    int pos = 0;

    // devolve cada letra para a posicao original, coluna por coluna
    for (int coluna = 0; coluna < chave; coluna++) {
        for (int i = coluna; i < n; i += chave) {
            resultado[i] = texto[pos++];
        }
    }
    resultado[n] = '\0';

    strcpy(texto, resultado);
}

/* Cifra de Substituicao */

// monta o alfabeto cifrado a partir da palavra-chave: primeiro as letras da
// chave (sem repetir) e depois as letras que sobraram, em ordem.
// devolve 0 se a chave for invalida (vazia, com simbolos ou que nao embaralha)
int montar_alfabeto(char chave[], char alfabeto[]) {
    int usada[26] = {0};
    int pos = 0, letra;

    if (chave[0] == '\0') {
        return 0;
    }

    for (int i = 0; chave[i] != '\0'; i++) {
        if (chave[i] >= 'a' && chave[i] <= 'z') {
            letra = chave[i] - 'a';
        } else if (chave[i] >= 'A' && chave[i] <= 'Z') {
            letra = chave[i] - 'A';
        } else {
            return 0;   // so aceita letras
        }

        if (!usada[letra]) {
            usada[letra] = 1;
            alfabeto[pos++] = 'A' + letra;
        }
    }

    for (letra = 0; letra < 26; letra++) {
        if (!usada[letra]) {
            alfabeto[pos++] = 'A' + letra;
        }
    }
    alfabeto[pos] = '\0';

    // se o alfabeto ficou igual ao normal (ex: chave "ABC"), nada seria cifrado
    return strcmp(alfabeto, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") != 0;
}

void criptografar_substituicao(char texto[], char alfabeto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = alfabeto[texto[i] - 'A'];
        } else if (texto[i] >= 'a' && texto[i] <= 'z') {
            texto[i] = alfabeto[texto[i] - 'a'] - 'A' + 'a';
        }
    }
}

void descriptografar_substituicao(char texto[], char alfabeto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = strchr(alfabeto, texto[i]) - alfabeto + 'A';
        } else if (texto[i] >= 'a' && texto[i] <= 'z') {
            texto[i] = strchr(alfabeto, texto[i] - 'a' + 'A') - alfabeto + 'a';
        }
    }
}

/* Explicacoes */

// tela de apresentacao exibida ao abrir o programa
void tela_inicial() {
    limpar_tela();
    printf("        ==============================      \n");
    printf("   FERRAMENTA DIDATICA SOBRE CRIPTOGRAFIA   \n");
    printf("        ==============================      \n\n");
    printf("Criptografia e a tecnica de transformar uma mensagem em algo\n");
    printf("ilegivel para quem nao possui a chave. Ela protege conversas,\n");
    printf("senhas, compras online e transferencias como o Pix.\n\n");
    printf("Esta ferramenta usa cifras CLASSICAS para voce entender os\n");
    printf("conceitos de texto claro, algoritmo, chave e texto cifrado.\n\n");
    printf("COMO USAR:\n");
    printf("  1. Escolha uma cifra no menu principal.\n");
    printf("  2. Escolha Criptografar ou Descriptografar.\n");
    printf("  3. Digite a mensagem e a chave pedida.\n");
    printf("  4. Veja o resultado na tela.\n\n");
    printf("AJUDA:\n");
    printf("  - Dentro de cada cifra, a opcao 'Como funciona esta cifra'\n");
    printf("    explica o metodo com um exemplo.\n");
    printf("  - O menu 'Aprender' traz os conceitos gerais de criptografia.\n\n");
    printf("ATENCAO: estas cifras sao apenas didaticas. Nao use para\n");
    printf("proteger dados reais!\n");
    pausar();
}

void explicar_a1z26() {
    printf("\n--- Como funciona a Cifra A1Z26 ---\n\n");
    printf("Cada letra vira sua posicao no alfabeto (A=1 ... Z=26).\n");
    printf("Neste programa, '/' separa palavras e '^' marca maiuscula.\n\n");
    printf("Exemplo: texto   -> abc\n");
    printf("         cifrado -> 1 2 3\n\n");
    printf("Observacao: nao tem chave. Quem conhece o padrao le a mensagem,\n");
    printf("por isso e uma codificacao, e nao uma protecao de verdade.\n");
    pausar();
}

void explicar_cesar() {
    printf("\n--- Como funciona a Cifra de Cesar ---\n\n");
    printf("Cada letra e deslocada um numero fixo de posicoes no alfabeto.\n");
    printf("Esse numero e a chave (1 a 25).\n\n");
    printf("Exemplo com chave 3: A->D, B->E, C->F ... X->A, Y->B, Z->C\n");
    printf("         texto   -> ola\n");
    printf("         cifrado -> rod\n\n");
    printf("Fraqueza: so existem 25 chaves. Um atacante pode testar todas\n");
    printf("(forca bruta) e encontrar a mensagem em segundos.\n");
    pausar();
}

void explicar_transposicao() {
    printf("\n--- Como funciona a Cifra de Transposicao ---\n\n");
    printf("As letras nao mudam, so trocam de lugar.\n");
    printf("O texto e lido pulando de 'chave' em 'chave' posicoes.\n\n");
    printf("Exemplo com chave 3:\n");
    printf("         texto   -> ATAQUE\n");
    printf("         cifrado -> AQTUAE\n\n");
    printf("(posicoes 1 e 4, depois 2 e 5, depois 3 e 6)\n\n");
    printf("Fraqueza: as letras originais continuam todas la, entao um\n");
    printf("atacante pode testar poucas chaves ate a frase fazer sentido.\n");
    pausar();
}

void explicar_substituicao() {
    printf("\n--- Como funciona a Cifra de Substituicao ---\n\n");
    printf("Cada letra e trocada por outra, de acordo com um alfabeto\n");
    printf("embaralhado. Ele e criado a partir de uma palavra-chave:\n");
    printf("primeiro as letras da chave, depois as demais.\n\n");
    printf("Exemplo com a chave SEGURANCA:\n");
    printf("  Alfabeto normal : ABCDEFGHIJKLMNOPQRSTUVWXYZ\n");
    printf("  Alfabeto cifrado: SEGURANCBDFHIJKLMOPQTVWXYZ\n");
    printf("  texto -> abc    cifrado -> seg\n\n");
    printf("Tem muito mais chaves possiveis que o Cesar, mas ainda pode ser\n");
    printf("quebrada por analise de frequencia (a letra mais repetida do texto\n");
    printf("cifrado costuma ser o A ou o E do portugues).\n");
    pausar();
}

/* Submenus */

void menu_a1z26() {
    int opcao;
    int c;

    limpar_tela();

    do {
        printf("\n=== Cifra A1Z26 ===\n");
        printf("1 - Criptografar\n");
        printf("2 - Descriptografar\n");
        printf("3 - Descriptografar ultima mensagem criptografada\n");
        printf("4 - Como funciona esta cifra\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");

        opcao = getchar();

        c = opcao;
        while (c != '\n' && c != EOF) {
            c = getchar();
        }

        if (opcao == '1') {
            criptografar_a1z26();
        } else if (opcao == '2') {
            descriptografar_a1z26();
        } else if (opcao == '3') {
            if (ultima_a1z26[0] == '\0') {
                printf("Nenhuma mensagem criptografada ainda.\n");
            } else {
                decifrar_a1z26(ultima_a1z26);
            }
        } else if (opcao == '4') {
            explicar_a1z26();
        } else if (opcao == '0') {
            if (confirmar_voltar()) {
                ultima_a1z26[0] = '\0';   // limpa o historico de mensagens
                limpar_tela();
            } else {
                opcao = -2;               // cancelou, continua no submenu
            }
        } else {
            printf("Opcao invalida.\n");
        }

    } while (opcao != '0' && opcao != EOF);
}

void menu_cesar() {
    char texto[1500];
    int opcao, chave;
    int c, n;

    limpar_tela();

    do {
        printf("\n=== Cifra de Cesar ===\n");
        printf("1 - Criptografar\n");
        printf("2 - Descriptografar\n");
        printf("3 - Descriptografar ultima mensagem criptografada\n");
        printf("4 - Como funciona esta cifra\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");
        opcao = ler_numero();

        if (opcao == 1 || opcao == 2) {
            printf("Digite a mensagem: ");
            if (fgets(texto, sizeof(texto), stdin) == NULL) {
                texto[0] = '\0';
            }
            n = strcspn(texto, "\n");
            if (texto[n] == '\0') {
                // linha maior que o vetor: descarta o excesso
                while ((c = getchar()) != '\n' && c != EOF);
            }
            texto[n] = '\0';

            if (n == 0) {
                printf("Mensagem vazia!\n");
                continue;
            }

            printf("Digite a chave (1 a 25): ");
            chave = ler_numero();

            if (chave < 1 || chave > 25) {
                printf("Chave invalida!\n");
            }
            else if (opcao == 1) {
                criptografar_cesar(texto, chave);
                strcpy(ultima_cesar, texto);   // guarda a mensagem, sem a chave
                printf("Resultado: %s\n", texto);
            }
            else {
                descriptografar_cesar(texto, chave);
                printf("Resultado: %s\n", texto);
            }
        }
        else if (opcao == 3) {
            if (ultima_cesar[0] == '\0') {
                printf("Nenhuma mensagem criptografada ainda.\n");
            } else {
                printf("Digite a chave (1 a 25): ");
                chave = ler_numero();

                if (chave < 1 || chave > 25) {
                    printf("Chave invalida!\n");
                } else {
                    strcpy(texto, ultima_cesar);
                    descriptografar_cesar(texto, chave);
                    printf("Resultado: %s\n", texto);
                }
            }
        }
        else if (opcao == 4) {
            explicar_cesar();
        }
        else if (opcao == 0) {
            if (confirmar_voltar()) {
                ultima_cesar[0] = '\0';   // limpa o historico
                limpar_tela();
            } else {
                opcao = -1;               // cancelou, continua no submenu
            }
        }
        else {
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

void menu_transposicao() {
    char texto[1500];
    int opcao, chave;
    int c, n;

    limpar_tela();

    do {
        printf("\n=== Cifra de Transposicao ===\n");
        printf("1 - Criptografar\n");
        printf("2 - Descriptografar\n");
        printf("3 - Descriptografar ultima mensagem criptografada\n");
        printf("4 - Como funciona esta cifra\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");
        opcao = ler_numero();

        if (opcao == 1 || opcao == 2) {
            printf("Digite a mensagem: ");

            n = 0;
            while ((c = getchar()) != '\n' && c != EOF) {
                if (n < 1499) {
                    texto[n++] = c;
                }
            }
            texto[n] = '\0';

            if (n < 3) {
                printf("Mensagem curta! Use pelo menos 3 caracteres.\n");
                continue;
            }

            printf("Digite a chave (2 a %d): ", n - 1);
            chave = ler_numero();

            if (chave < 2 || chave >= n) {
                printf("Chave invalida!\n");
            }
            else if (opcao == 1) {
                criptografar_transposicao(texto, chave);
                strcpy(ultima_transposicao, texto);   // guarda a mensagem, sem a chave
                printf("Resultado: %s\n", texto);
            }
            else {
                descriptografar_transposicao(texto, chave);
                printf("Resultado: %s\n", texto);
            }
        }
        else if (opcao == 3) {
            if (ultima_transposicao[0] == '\0') {
                printf("Nenhuma mensagem criptografada ainda.\n");
            } else {
                n = strlen(ultima_transposicao);

                printf("Digite a chave (2 a %d): ", n - 1);
                chave = ler_numero();

                if (chave < 2 || chave >= n) {
                    printf("Chave invalida!\n");
                } else {
                    strcpy(texto, ultima_transposicao);
                    descriptografar_transposicao(texto, chave);
                    printf("Resultado: %s\n", texto);
                }
            }
        }
        else if (opcao == 4) {
            explicar_transposicao();
        }
        else if (opcao == 0) {
            if (confirmar_voltar()) {
                ultima_transposicao[0] = '\0';   // limpa o historico
                limpar_tela();
            } else {
                opcao = -1;                      // cancelou, continua no submenu
            }
        }
        else {
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

/* Menu da Cifra de Substituicao */

// pede a palavra-chave e monta o alfabeto, devolve 1 se deu certo
int pedir_chave_substituicao(char alfabeto[]) {
    char chave[100];

    printf("Digite a chave (uma palavra, so letras): ");
    ler_linha(chave, sizeof(chave));

    if (!montar_alfabeto(chave, alfabeto)) {
        printf("Chave invalida! Use so letras e uma palavra que embaralhe o alfabeto.\n");
        return 0;
    }
    return 1;
}

void menu_substituicao() {
    char texto[1500], alfabeto[27];
    int opcao;

    limpar_tela();

    do {
        printf("\n=== Cifra de Substituicao ===\n");
        printf("1 - Criptografar\n");
        printf("2 - Descriptografar\n");
        printf("3 - Descriptografar ultima mensagem criptografada\n");
        printf("4 - Como funciona esta cifra\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");
        opcao = ler_numero();

        if (opcao == 1 || opcao == 2) {
            printf("Digite a mensagem: ");
            if (ler_linha(texto, sizeof(texto)) == 0) {
                printf("Mensagem vazia!\n");
            }
            else if (pedir_chave_substituicao(alfabeto)) {
                printf("Alfabeto normal : ABCDEFGHIJKLMNOPQRSTUVWXYZ\n");
                printf("Alfabeto cifrado: %s\n", alfabeto);

                if (opcao == 1) {
                    criptografar_substituicao(texto, alfabeto);
                    strcpy(ultima_substituicao, texto);   // guarda a mensagem, sem a chave
                } else {
                    descriptografar_substituicao(texto, alfabeto);
                }
                printf("Resultado: %s\n", texto);
            }
        }
        else if (opcao == 3) {
            if (ultima_substituicao[0] == '\0') {
                printf("Nenhuma mensagem criptografada ainda.\n");
            } else if (pedir_chave_substituicao(alfabeto)) {
                strcpy(texto, ultima_substituicao);
                descriptografar_substituicao(texto, alfabeto);
                printf("Resultado: %s\n", texto);
            }
        }
        else if (opcao == 4) {
            explicar_substituicao();
        }
        else if (opcao == 0) {
            if (confirmar_voltar()) {
                ultima_substituicao[0] = '\0';   // limpa o historico
                limpar_tela();
            } else {
                opcao = -1;                      // cancelou, continua no submenu
            }
        }
        else {
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

/* Menu Aprender (conceitos gerais) */

void menu_aprenda() {
    int opcao;

    do {
        limpar_tela();
        printf("=== Aprender ===\n");
        printf("1 - O que e criptografia?\n");
        printf("2 - Das cifras classicas a criptografia moderna\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");
        opcao = ler_numero();

        if (opcao == 1) {
            printf("\nCriptografia e o conjunto de tecnicas para transformar uma\n");
            printf("informacao em algo ilegivel para quem nao tem autorizacao.\n\n");
            printf("Conceitos basicos:\n");
            printf("  - Texto claro : a mensagem original.\n");
            printf("  - Algoritmo   : o metodo usado para embaralhar a mensagem.\n");
            printf("  - Chave       : o segredo que controla o algoritmo.\n");
            printf("  - Texto cifrado: a mensagem ja embaralhada.\n\n");
            printf("Uma boa cifra continua segura mesmo que o atacante conheca o\n");
            printf("algoritmo: a seguranca esta em manter a CHAVE em segredo.\n");
            pausar();
        } else if (opcao == 2) {
            printf("\nAs cifras classicas servem para aprender os conceitos, mas\n");
            printf("hoje sao quebradas por qualquer computador. A criptografia\n");
            printf("moderna usa a mesma ideia (algoritmo + chave) com matematica\n");
            printf("mais avancada:\n\n");
            printf("  - AES (simetrica): mesma chave para cifrar e decifrar. Protege\n");
            printf("    Wi-Fi, HTTPS, WhatsApp e discos criptografados.\n");
            printf("  - RSA (assimetrica): chave publica para cifrar e chave privada\n");
            printf("    para decifrar. Usada na troca segura de chaves na internet.\n\n");
            printf("Com uma chave AES de 256 bits existem cerca de 10^77 chaves\n");
            printf("possiveis, contra apenas 25 do Cesar. No futuro, computadores\n");
            printf("quanticos podem ameacar o RSA, e por isso ja se desenvolve a\n");
            printf("criptografia pos-quantica.\n");
            pausar();
        } else if (opcao != 0) {
            printf("Opcao invalida!\n");
            pausar();
        }
    } while (opcao != 0);

    limpar_tela();
}

/* Menu Principal */

int main() {
    int opcao;
    int c;

    tela_inicial();
    limpar_tela();

    do {
        printf("\n=== Criptografias ===\n");
        printf("Escolha a criptografia que deseja usar:\n");
        printf("1 - Cifra A1Z26\n");
        printf("2 - Cifra de Cesar\n");
        printf("3 - Cifra de Transposicao\n");
        printf("4 - Cifra de Substituicao\n");
        printf("5 - Aprender (conceitos de criptografia)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        opcao = getchar();

        c = opcao;
        while (c != '\n' && c != EOF) {
            c = getchar();
        }

        if (opcao == '1') {
            menu_a1z26();
        } else if (opcao == '2') {
            menu_cesar();
        } else if (opcao == '3') {
            menu_transposicao();
        } else if (opcao == '4') {
            menu_substituicao();
        } else if (opcao == '5') {
            menu_aprenda();
        } else if (opcao == '0') {
            sair();
        } else {
            printf("Opcao invalida.\n");
        }

    } while (opcao != '0' && opcao != EOF);

    printf("Ate mais!\n");
    return 0;
}
