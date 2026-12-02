# Seaquest em C (Allegro 5)

Jogo arcade 2D desenvolvido em **C puro** com a biblioteca gráfica **Allegro 5**, inspirado no clássico **Seaquest**
(Atari 2600, 1983). O projeto foi criado como trabalho prático da disciplina de **Programação e Desenvolvimento de Software I (PDS-1)** na **UFMG**. Todo o **código** esta comentando no arquivo `seaquest_v0.c`.
Agradecimento especial aos professores Pedro Olmo e Clodoveu Augusto pelo o trabalho.

---

## Como Executar

1. Baixe ou clone este repositório (caso baixe em `.zip`, extraia todos os arquivos na mesma pasta).
2. Certifique-se de que os arquivos `arial.ttf` e `Recorde_Hermes.txt` estejam no mesmo diretório do executável.
3. Dê um duplo clique em `seaquest_v0.exe` para iniciar o jogo.

---

## Como Compilar

1. Tenha o **MinGW32** e a biblioteca **Allegro 5** configurados na sua máquina.
2. Confira se o `Makefile` está na mesma pasta do código-fonte e que a versão do **MinGW32** e do **Allegro** seja a mesma da sua máquina.
3. Abra o terminal no diretório do projeto e execute:

```bash
make
