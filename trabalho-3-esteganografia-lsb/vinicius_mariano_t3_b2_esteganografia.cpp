#include <opencv2/opencv.hpp>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_SENHA 4

using namespace cv;

unsigned char obter_bit(unsigned char byte)
{
    return byte & 0x01;
}

int main(void)
{
    Mat imagem_original = imread("original.png", IMREAD_COLOR);
    if (imagem_original.empty())
    {
        printf("Erro ao abrir original.png\n");
        return 1;
    }

    char senha[TAM_SENHA + 1];
    printf("Digite a senha (4 bytes): ");
    scanf("%4s", senha);

    const char texto_oculto[] =
        "Programando por um mundo melhor && Software Livre sempre";

    int tamanho_texto = strlen(texto_oculto) + 1;

    int capacidade = imagem_original.rows *
                     imagem_original.cols *
                     imagem_original.channels();

    int bits_necessarios = (TAM_SENHA + tamanho_texto) * 8;

    if (bits_necessarios > capacidade)
    {
        printf("Imagem insuficiente para esconder os dados\n");
        return 1;
    }

    Mat imagem_oculta = imagem_original.clone();
    int indice_bit = 0;

    for (int i = 0; i < TAM_SENHA; i++)
    {
        for (int b = 7; b >= 0; b--)
        {
            unsigned char bit = (senha[i] >> b) & 1;
            imagem_oculta.data[indice_bit] =
                (imagem_oculta.data[indice_bit] & 0xFE) | bit;
            indice_bit++;
        }
    }

    /* Esconder texto */
    for (int i = 0; i < tamanho_texto; i++)
    {
        for (int b = 7; b >= 0; b--)
        {
            unsigned char bit = (texto_oculto[i] >> b) & 1;
            imagem_oculta.data[indice_bit] =
                (imagem_oculta.data[indice_bit] & 0xFE) | bit;
            indice_bit++;
        }
    }

    imwrite("oculto.png", imagem_oculta);

    Mat imagem_leitura = imread("oculto.png", IMREAD_COLOR);
    if (imagem_leitura.empty())
    {
        printf("Erro ao abrir oculto.png\n");
        return 1;
    }

    char senha_lida[TAM_SENHA + 1];
    memset(senha_lida, 0, sizeof(senha_lida));

    indice_bit = 0;

    for (int i = 0; i < TAM_SENHA; i++)
    {
        for (int b = 7; b >= 0; b--)
        {
            unsigned char bit = obter_bit(imagem_leitura.data[indice_bit]);
            senha_lida[i] |= bit << b;
            indice_bit++;
        }
    }

    if (strncmp(senha, senha_lida, TAM_SENHA) != 0)
    {
        printf("Senha incorreta\n");
        return 1;
    }

    FILE *arquivo_saida = fopen("texto_saida", "w");
    if (!arquivo_saida)
    {
        printf("Erro ao criar texto_saida\n");
        return 1;
    }

    char caractere;

    do
    {
        caractere = 0;
        for (int b = 7; b >= 0; b--)
        {
            unsigned char bit = obter_bit(imagem_leitura.data[indice_bit]);
            caractere |= bit << b;
            indice_bit++;
        }

        if (caractere != '\0')
        {
            fputc(caractere, arquivo_saida);
        }

    } while (caractere != '\0');

    fputc('\n', arquivo_saida);

    fclose(arquivo_saida);

    printf("Texto extraido com sucesso\n");

    return 0;
}
