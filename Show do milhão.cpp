#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#define TAM 70
#define NP 15

struct formato
{
    char nivel;
    char descricao[200];
    char alt[4][30];
    char alt_correta;
};

typedef struct formato p_descricao;

FILE* abre_arquivo(void);
p_descricao* transformacao_p(p_descricao perguntas[]);
int * o_escolhido (int pf, int perguntas_f[]);
float acertou (int pf, float dindin);
char res_errada (char r);
char print_prompt(int pf, int chances[], float dindin, p_descricao perguntas[], int perguntas_f[]);
char ajuda (char r, int pf, int chances[], float dindin, p_descricao perguntas[], int perguntas_f[]);
char sem_ajuda (char r, int pf, int chances[], float dindin, p_descricao perguntas[], int perguntas_f[]);
char ajuda2 (char r, int pf, p_descricao perguntas[], int perguntas_f[]);
char ajuda3 (char r, int pf, p_descricao perguntas[], int perguntas_f[]);
char ajuda4 (char r, int pf, p_descricao perguntas[], int perguntas_f[]);
char c_zero (char r, int pf, p_descricao perguntas[], int perguntas_f[]);
char c_um (char r, int pf, p_descricao perguntas[], int perguntas_f[]);
char c_dois (char r, int pf, p_descricao perguntas[], int perguntas_f[]);
char c_tres (char r, int pf, p_descricao perguntas[], int perguntas_f[]);
void fim (float dindin);


int main()
{
    p_descricao perguntas[TAM];    
    int pf = 0, chances[4] = {3, 3, 3, 3}, perguntas_f[NP];
    float dindin = 0;
    char r;

    srand(time(NULL));

    transformacao_p(perguntas);

    while (pf < 16)
    {
        o_escolhido(pf, perguntas_f);

        r = print_prompt(pf, chances, dindin, perguntas, perguntas_f);

        if (r == '1' || r == '2' || r == '3' || r == '4' || r == '5')
        {
            r = ajuda (r, pf, chances, dindin, perguntas, perguntas_f);
        }
        if (r != '1' || r != '2' || r != '3' || r != '4' || r != '5' || r != 'a' || r != 'b' || r != 'c' || r != 'd')
        {
            while (1)
            {
            r = res_errada (r);
            if (r == '1' || r == '2' || r == '3' || r == '4' || r == '5' || r == 'a' || r == 'b' || r == 'c' || r == 'd')
            {
                break;
            }
            }
        }
        if (r == perguntas[perguntas_f[pf]].alt_correta)
        {
            dindin = acertou(pf, dindin);

            pf = pf + 1;
        }
        else if (r == 'a' || r == 'b' || r == 'c' || r == 'd')
        {
            printf(
            "\n== ------------ ==\n"
            "== Voce arriscou e falhou ;-; ==\n"
            "\n"
            "Nao recebera nenhum premio mas valeu a tentativa, boa sorte proxima vez!\n");

            break;
        }
    }

    if (pf == 15)
    {
        printf(
        "\n== ------------ ==\n"
        "== Voce acetou todas as 16 perguntas!!!!\n"
        "== E com isso ganhou 1 MILHÃO de reais O.O ==\n"
        "\n"
        "PARABENS PELA VITORIA!\n");
    }
    


    return 0;
}

char print_prompt(int pf, int chances [], float dindin, p_descricao perguntas[], int perguntas_f[])
{
    char r; 

    printf(
    "\n== ------------ ==\n"
    "== Pergunta %d ==\n"
    "== Voce possui um total acumulado de R$ %.2f ==\n"
    "\n"
    "%s\n"
    "a) %s\n"
    "b) %s\n"
    "c) %s\n"
    "d) %s\n"
    "\n"
    "-- Ajuda --\n"
    "[1] Pular pergunta (%dx)\n"
    "[2] Pedir ajuda a plateia (%dx)\n"
    "[3] Pedir ajuda aos universitarios (%dx)\n"
    "[4] Pedir ajuda as cartas (%dx)\n"
    "[5] Parar\n"
    "~~~~~~~~~~~~~~~\n"
    "\n"
    "Entre com a sua opcao:\n",
    pf + 1, dindin,
    perguntas[perguntas_f[pf]].descricao,
    perguntas[perguntas_f[pf]].alt[0],
    perguntas[perguntas_f[pf]].alt[1],
    perguntas[perguntas_f[pf]].alt[2],
    perguntas[perguntas_f[pf]].alt[3],
    chances[0], chances[1], chances[2], chances[3]);

    scanf("%c%*c", &r);

    return r;
}

FILE* abre_arquivo(void)
{
    FILE *arquivo;

    arquivo = fopen("perguntas.dat", "rb");

    if (arquivo == NULL) 
    {
        perror("\nErro ao abrir arquivo\n");
        return NULL;
    }

    return arquivo;
}

p_descricao * transformacao_p(p_descricao perguntas[])
{
    FILE *arquivo = abre_arquivo();

    fread(perguntas, sizeof(p_descricao), TAM, arquivo);
    fclose(arquivo);
    
    return perguntas;
}

int * o_escolhido (int pf, int perguntas_f[])
{
    int base, i;

    if (pf < 5) base = 0;
    else if (pf >= 5 && pf < 10) base = 20;
    else if (pf >= 10 && pf < 15) base = 40;
    else base = 60;

    perguntas_f[pf] = base + (rand() % 20);

    for (i = 0; i < pf; i++)
    {
        if (perguntas_f[i] == perguntas_f[pf] )
        {
            o_escolhido( pf, perguntas_f);
        } 
    }

    return perguntas_f;
}

float acertou (int pf, float dindin)
{
    if (pf < 5)
    {
        dindin += 1000;
    }
    else if (pf >= 5 && pf < 10)
    {
        dindin += 10000;
    }
    else if (pf >= 10 && pf < 16)
    {
        dindin += 100000;
    }
    else
    {
        dindin = 1000000;
    }

    return dindin;
}

char ajuda (char r, int pf, int chances[], float dindin, p_descricao perguntas[], int perguntas_f[])
{
    if (r == '1')
    {
        if (chances[0] == 0)
        {
            r = sem_ajuda (r, pf, chances, dindin, perguntas, perguntas_f);   
        }
        else
        {
            chances[0] = chances[0] - 1;
        }
        
    }
    else if (r == '2')
    {
        if (chances[1] == 0)
        {
            r = sem_ajuda (r, pf, chances, dindin, perguntas, perguntas_f);       
        }
        else
        {
            chances[1] = chances[1] - 1;

            r = ajuda2 (r, pf,  perguntas, perguntas_f);
        }
        
    }
    else if (r == '3')
    {
        if (chances[2] == 0)
        {
            r = sem_ajuda (r, pf, chances, dindin, perguntas, perguntas_f);            
        }
        else
        {
            chances[2] = chances[2] - 1;

            r = ajuda3 (r, pf,  perguntas, perguntas_f);
        }
        
    }
    else if (r == '4')
    {
        if (chances[3] == 0)
        {
            r = sem_ajuda (r, pf, chances, dindin, perguntas, perguntas_f);
        }
        else
        {
            chances[3] = chances[3] - 1;

            r = ajuda4 (r, pf,  perguntas, perguntas_f);
        }
        
    }
    else
    {
        fim(dindin);
    }
    
    
    return r;
}

char sem_ajuda (char r, int pf, int chances[], float dindin, p_descricao perguntas[], int perguntas_f[])
{
    printf("\nAcabaram suas ajudas desse tipo, entre uma nova opcao:\n");

    scanf("%c%*c", &r);

        if (r == '1' || r == '2' || r == '3' || r == '4')
        {
            ajuda (r, pf, chances, dindin, perguntas, perguntas_f);
        } 

    return r;
}

char res_errada (char r)
{
    printf(
    "\n== ------------ ==\n"
    "== Resposta nao aceita! ==\n"
    "\n"
    "Entre com uma das alternativas acima:\n");

    scanf("%c%*c", &r);

    return r;
}

char ajuda2 (char r, int pf, p_descricao perguntas[], int perguntas_f[])
{
    int i, s;
    int plateia[5] = {0, 0, 0, 0, 0}, respostas[4];

    for (i = 0; i < 30; i++)
    {
        s = rand() % 5;
        
        if (s == 0)
        {
            plateia[0] = plateia[0] + 1;
        }
        else if (s == 1)
        {
            plateia[1] = plateia[1] + 1;
        }
        else if (s == 2)
        {
            plateia[2] = plateia[2] + 1;
        }
        else if (s == 3)
        {
            plateia[3] = plateia[3] + 1;
        }
        else if (s == 4)
        {
            plateia[4] = plateia[4] + 1;
        }
        
    }
    respostas[0] = plateia[0];
    respostas[1] = plateia[1];
    respostas[2] = plateia[2];
    respostas[3] = plateia[3];

    if (perguntas[perguntas_f[pf]].alt_correta == 'a')
    {
        respostas[0] = respostas[0] + plateia[4];
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'b')
    {
        respostas[1] = respostas[1] + plateia[4];
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'c')
    {
        respostas[2] = respostas[2] + plateia[4];
    }
    else
    {
        respostas[3] = respostas[3] + plateia[4];
    }
    
    printf(
    "\n== ------------ ==\n"
    "== A plateia respondeu un total de:\n"
    "== %d alternativa a)\n"
    "== %d alternativa b)\n"
    "== %d alternativa c)\n"
    "== %d alternativa d)\n"
    "== ------------\n"
    "\n"
    "Entre com a sua opcao:\n",
    respostas[0],
    respostas[1],
    respostas[2],
    respostas[3]);

    scanf("%c%*c", &r);

    while (1)
    {
        if (r == 'a' || r == 'b' || r == 'c' || r == 'd')
        {
            break;
        }
        
        r = res_errada (r);
    }
    
    return r;
}

char ajuda3 (char r, int pf, p_descricao perguntas[], int perguntas_f[])
{
    int i, s;
    int universitarios[5] = {0}, respostas[4];

    for (i = 0; i < 3; i++)
    {
        s = rand() % 10;
        
        if (s == 0)
        {
            universitarios[0] = universitarios[0] + 1;
        }
        else if (s == 1)
        {
            universitarios[1] = universitarios[1] + 1;
        }
        else if (s == 2)
        {
            universitarios[2] = universitarios[2] + 1;
        }
        else if (s == 3)
        {
            universitarios[3] = universitarios[3] + 1;
        }
        else
        {
            universitarios[4] = universitarios[4] + 1;
        }
        
    }
    respostas[0] = universitarios[0];
    respostas[1] = universitarios[1];
    respostas[2] = universitarios[2];
    respostas[3] = universitarios[3];

    if (perguntas[perguntas_f[pf]].alt_correta == 'a')
    {
        respostas[0] = respostas[0] + universitarios[4];
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'b')
    {
        respostas[1] = respostas[1] + universitarios[4];
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'c')
    {
        respostas[2] = respostas[2] + universitarios[4];
    }
    else
    {
        respostas[3] = respostas[3] + universitarios[4];
    }
    
    printf(
    "\n== ------------\n"
    "== Os universitarios responderam:\n"
    "== %d alternativa a)\n"
    "== %d alternativa b)\n"
    "== %d alternativa c)\n"
    "== %d alternativa d)\n"
    "== ------------\n"
    "\n"
    "Entre com a sua opcao: ",
    respostas[0],
    respostas[1],
    respostas[2],
    respostas[3]);

    scanf("%c%*c", &r);

    while (1)
    {
        if (r == 'a' || r == 'b' || r == 'c' || r == 'd')
        {
            break;
        }
        
        r = res_errada (r);
    }
    
    return r;
}

char ajuda4 (char r, int pf, p_descricao perguntas[], int perguntas_f[])
{
    int s;

    s = rand() % 4;
    
    if (s == 0)
    {
        r = c_zero (r, pf, perguntas, perguntas_f);
    }
    else if (s == 1)
    {
        r = c_um (r, pf, perguntas, perguntas_f);
    }
    else if (s == 2)
    {
        r = c_dois (r, pf, perguntas, perguntas_f);
    }
    else
    {
       r = c_tres (r, pf, perguntas, perguntas_f);
    }

    return r;
}

char c_zero (char r, int pf, p_descricao perguntas[], int perguntas_f[])
{
    printf(
        "\n== ------------ ==\n"
        "== Voce pegou a carta 0 :-: ==\n"
        "== Nenhuma alternativa eliminada:\n"
        "\n"
        "a) %s\n"
        "b) %s\n"
        "c) %s\n"
        "d) %s\n"
        "\n"
        "~~~~~~~~~~~~~~~\n"
        "\n"
        "Entre com a sua opcao:\n",
        perguntas[perguntas_f[pf]].alt[0],
        perguntas[perguntas_f[pf]].alt[1],
        perguntas[perguntas_f[pf]].alt[2],
        perguntas[perguntas_f[pf]].alt[3]);

        scanf("%c%*c", &r);

        while (1)
        {
            if (r == 'a' || r == 'b' || r == 'c' || r == 'd')
            {
                break;
            }
        
            r = res_errada (r);
        }

    return r;
}

char c_um (char r, int pf, p_descricao perguntas[], int perguntas_f[])
{
    int excluido, correta, incluido[3], i, j = 0;
    char letras[3];

    if (perguntas[perguntas_f[pf]].alt_correta == 'a')
    {
        correta = 0;
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'b')
    {
        correta = 1;
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'c')
    {
        correta = 2;
    }
    else
    {
        correta = 3;
    }
    
    while (1)
    {
        excluido = rand() % 4;

        if (excluido != correta)
        {
            break;
        }
    }

    for (i = 0; i < 4; i++) {
        if (i != excluido) {
            incluido[j] = i;
            j++;
        }
    }

    for (i = 0; i < 3; i++)
    {
        if (incluido[i] == 0)
        {
            letras[i] = 'a';
        }
        else if (incluido[i] == 1)
        {
            letras[i] = 'b';
        }
        else if (incluido[i] == 2)
        {
            letras[i] = 'c';
        }
        else
        {
            letras[i] = 'd';
        }
        
    }
    printf(
    "\n== ------------ ==\n"
    "== Voce pegou a carta 1 ==\n"
    "== 1 alternativa eliminada:\n"
    "\n"
    "%c) %s\n"
    "%c) %s\n"
    "%c) %s\n"
    "\n"
    "~~~~~~~~~~~~~~~\n"
    "\n"
    "Entre com a sua opcao:\n",
    letras[0],
    perguntas[perguntas_f[pf]].alt[incluido[0]],
    letras[1],
    perguntas[perguntas_f[pf]].alt[incluido[1]],
    letras[2],
    perguntas[perguntas_f[pf]].alt[incluido[2]]);

    scanf("%c%*c", &r);

    while (1)
    {
        if (r == letras[0] || r == letras[1] || r == incluido[2])
        {
            break;
        }

        r = res_errada (r);
    }

    return r;
}

char c_dois (char r, int pf, p_descricao perguntas[], int perguntas_f[])
{
    int excluido[2], correta, incluido[2], i;
    char letras[2];

    if (perguntas[perguntas_f[pf]].alt_correta == 'a')
    {
        correta = 0;
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'b')
    {
        correta = 1;
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'c')
    {
        correta = 2;
    }
    else
    {
        correta = 3;
    }
    
    while (1)
    {
        excluido[0] = rand() % 4;

        if (excluido[0] != correta)
        {
            break;
        }
    }

    while (1)
    {
        excluido[1] = rand() % 4;

        if (excluido[1] != correta && excluido[1] != excluido[0])
        {
            break;
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (i != excluido[0] && i != excluido[1] )
        {
            incluido[0] = i;

            break;
        }
    }
    
    for (i = 0; i < 4; i++)
    {
        if (i != excluido[0] && i != excluido[1] && i != incluido[0])
        {
            incluido[1] = i;

            break;
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (incluido[i] == 0)
        {
            letras[i] = 'a';
        }
        else if (incluido[i] == 1)
        {
            letras[i] = 'b';
        }
        else if (incluido[i] == 2)
        {
            letras[i] = 'c';
        }
        else
        {
            letras[i] = 'd';
        }
        
    }
    printf(
    "\n== ------------ ==\n"
    "== Voce pegou a carta 2 ==\n"
    "== 2 alternativas eliminadas:\n"
    "\n"
    "%c) %s\n"
    "%c) %s\n"
    "\n"
    "~~~~~~~~~~~~~~~\n"
    "\n"
    "Entre com a sua opcao:\n",
    letras[0],
    perguntas[perguntas_f[pf]].alt[incluido[0]],
    letras[1],
    perguntas[perguntas_f[pf]].alt[incluido[1]]);

    scanf("%c%*c", &r);

    while (1)
    {
        if (r == letras[0] || r == letras[1])
        {
            break;
        }

        r = res_errada (r);
    }

    return r;
}

char c_tres (char r, int pf, p_descricao perguntas[], int perguntas_f[])
{
    int correta;
    char letra;

    if (perguntas[perguntas_f[pf]].alt_correta == 'a')
    {
        correta = 0;
        letra = 'a';
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'b')
    {
        correta = 1;
        letra = 'b';
    }
    else if (perguntas[perguntas_f[pf]].alt_correta == 'c')
    {
        correta = 2;
        letra = 'c';
    }
    else
    {
        correta = 3;
        letra = 'd';
    }

    printf(
    "\n== ------------ ==\n"
    "== Voce pegou a carta 3 :D ==\n"
    "== 3 alternativas eliminadas:\n"
    "\n"
    "%c) %s\n"
    "\n"
    "~~~~~~~~~~~~~~~\n"
    "\n"
    "Entre com a sua opcao:\n",
    letra,
    perguntas[perguntas_f[pf]].alt[correta]);

    scanf("%c%*c", &r);

    while (1)
    {
        if (r == letra)
        {
            break;
        }

        r = res_errada (r);
    }

    return r;
}

void fim (float dindin)
{
    printf(
    "\n== ------------ ==\n"
    "== Voce escolheu o caminha mais seguro e desistiu de ganhar 1 milhao O.O --\n"
    "\n"
    "Seu premio sera de R$ %.2f\n",
    dindin);

    exit(0);
}