# Trabalhos de Seguranca de Computadores

Repositorio com dois trabalhos praticos desenvolvidos para a disciplina de Seguranca de Computadores:

- **Trabalho 2 - Criptografia RSA:** implementacao em C de criptografia e descriptografia byte a byte usando aritmetica modular com GMP.
- **Trabalho 3 - Esteganografia LSB:** implementacao em C++ de ocultacao e extracao de texto em imagem PNG usando o bit menos significativo dos pixels com OpenCV.

## Estrutura

```text
.
├── trabalho-2-criptografia-rsa/
│   ├── Makefile
│   ├── vinicius_mariano_t2_b1_criptografia.c
│   ├── vinicius_mariano_t2_b1_criptografia.input
│   ├── vinicius_mariano_t2_b1_criptografia.encrypted
│   └── vinicius_mariano_t2_b1_criptografia.plain
├── trabalho-3-esteganografia-lsb/
│   ├── Makefile
│   ├── vinicius_mariano_t3_b2_esteganografia.cpp
│   ├── original.png
│   ├── oculto.png
│   └── texto_saida
├── Makefile
├── .gitignore
└── README.md
```

## Requisitos

Em sistemas baseados em Debian/Ubuntu:

```bash
sudo apt update
sudo apt install build-essential libgmp-dev libopencv-dev pkg-config
```

## Como compilar

Para compilar os dois trabalhos a partir da raiz do repositorio:

```bash
make
```

Para compilar apenas um trabalho:

```bash
make criptografia
make esteganografia
```

Para limpar os binarios gerados:

```bash
make clean
```

## Trabalho 2 - Criptografia RSA

Local: `trabalho-2-criptografia-rsa/`

O programa usa os valores didaticos de RSA:

- `n = 3233`
- `e = 17`
- `d = 2753`

Ele le o arquivo `vinicius_mariano_t2_b1_criptografia.input`, gera o arquivo criptografado `vinicius_mariano_t2_b1_criptografia.encrypted` e depois pode recuperar o texto em `vinicius_mariano_t2_b1_criptografia.plain`.

Executar:

```bash
cd trabalho-2-criptografia-rsa
make
./vinicius_mariano_t2_b1_criptografia
```

No menu:

- `1` criptografa o arquivo de entrada.
- `2` descriptografa o arquivo criptografado.

## Trabalho 3 - Esteganografia LSB

Local: `trabalho-3-esteganografia-lsb/`

O programa le `original.png`, pede uma senha de 4 bytes, oculta uma mensagem fixa nos bits menos significativos da imagem e salva `oculto.png`. Em seguida, le a imagem gerada, valida a senha e grava o texto extraido em `texto_saida`.

Executar:

```bash
cd trabalho-3-esteganografia-lsb
make
./vinicius_mariano_t3_b2_esteganografia
```

Ao executar, informe uma senha com ate 4 caracteres.

## Observacoes

Estes trabalhos tem finalidade academica e didatica. Os parametros RSA usados sao pequenos e nao devem ser utilizados para seguranca real.
