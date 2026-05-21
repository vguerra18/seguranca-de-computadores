#include <stdio.h>
#include <stdlib.h>
#include <gmp.h>

void exponenciacao_modular(mpz_t resultado, mpz_t base, mpz_t expoente, mpz_t modulo) {
    mpz_t resultado_temp, base_temp, expoente_temp;

    mpz_init_set_ui(resultado_temp, 1);
    mpz_init_set(base_temp, base);
    mpz_init_set(expoente_temp, expoente);

    while (mpz_cmp_ui(expoente_temp, 0) > 0) {
        if (mpz_odd_p(expoente_temp)) {
            mpz_mul(resultado_temp, resultado_temp, base_temp);
            mpz_mod(resultado_temp, resultado_temp, modulo);
        }
        mpz_mul(base_temp, base_temp, base_temp);
        mpz_mod(base_temp, base_temp, modulo);
        mpz_fdiv_q_2exp(expoente_temp, expoente_temp, 1);
    }

    mpz_set(resultado, resultado_temp);

    mpz_clear(resultado_temp);
    mpz_clear(base_temp);
    mpz_clear(expoente_temp);
}

void criptografar() {
    FILE *entrada = fopen("vinicius_mariano_t2_b1_criptografia.input", "rb");
    FILE *saida = fopen("vinicius_mariano_t2_b1_criptografia.encrypted", "wb");

    if (!entrada || !saida) {
        printf("Erro ao abrir arquivos.\n");
        return;
    }

    mpz_t n, e, m, c;
    mpz_init_set_str(n, "3233", 10);
    mpz_init_set_str(e, "17", 10);
    mpz_init(m);
    mpz_init(c);

    int byte;
    while ((byte = fgetc(entrada)) != EOF) {
        mpz_set_ui(m, (unsigned char)byte);
        exponenciacao_modular(c, m, e, n);

        size_t tamanho;
        unsigned char *buffer = mpz_export(NULL, &tamanho, 1, 1, 1, 0, c);

        fwrite(&tamanho, sizeof(size_t), 1, saida);
        fwrite(buffer, 1, tamanho, saida);

        free(buffer);
    }

    fclose(entrada);
    fclose(saida);

    mpz_clear(n);
    mpz_clear(e);
    mpz_clear(m);
    mpz_clear(c);

    printf("Criptografia concluida.\n");
}

void descriptografar() {
    FILE *entrada = fopen("vinicius_mariano_t2_b1_criptografia.encrypted", "rb");
    FILE *saida = fopen("vinicius_mariano_t2_b1_criptografia.plain", "w");

    if (!entrada || !saida) {
        printf("Erro ao abrir arquivos.\n");
        return;
    }

    mpz_t n, d, m, c;
    mpz_init_set_str(n, "3233", 10);
    mpz_init_set_str(d, "2753", 10);
    mpz_init(m);
    mpz_init(c);

    size_t tamanho;
    while (fread(&tamanho, sizeof(size_t), 1, entrada) == 1) {
        unsigned char *buffer = malloc(tamanho);
        fread(buffer, 1, tamanho, entrada);

        mpz_import(c, tamanho, 1, 1, 1, 0, buffer);
        exponenciacao_modular(m, c, d, n);

        fputc((unsigned char)mpz_get_ui(m), saida);

        free(buffer);
    }

    fclose(entrada);
    fclose(saida);

    mpz_clear(n);
    mpz_clear(d);
    mpz_clear(m);
    mpz_clear(c);

    printf("Descriptografia concluida.\n");
}

int main() {
    int opcao;

    printf("1 - Criptografar arquivo\n");
    printf("2 - Descriptografar arquivo\n");
    printf("Opcao: ");

    if (scanf("%d", &opcao) != 1) {
        printf("Erro na leitura da opcao.\n");
        return 1;
    }

    if (opcao == 1) {
        criptografar();
    } else if (opcao == 2) {
        descriptografar();
    } else {
        printf("Opcao invalida.\n");
    }

    return 0;
}