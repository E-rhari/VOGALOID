# VocalSynth

Projeto para o trabalho final de Computação Científica e Análise de Dados de 2026.2 ministrada pelo professor João Paixão.

Este é um sintetizador vocal simples.

Esse projeto é dividido em duas partes: uma análise de dados (`DataAnalysis`) desenvolvida em Python e um plugin de áudio (`Plugin`) desenvolvido em JUCE.


## Dependências
### JUCE
JUCE é o framework de desenvolvimento de instrumentos virtuais utilizado nesse projeto. É necessário tê-lo baixado para compilar o programa.

Baixe [Juce](https://juce.com/download/) no diretório `C:/install/JUCE` para usuário de Windows ou em `~/JUCE` para Mac e Linux. Alternativamente, você pode instalar no local que você quiser, contato que altere `CMakeList.txt` de acordo com essa mudança.

### CMake
Para facilitar a compilação para diversos sistemas operacionais, esse projeto é compilado por [CMake](https://cmake.org/download/).



## Compilação

No diretório `Plugin`, execute

```shell
cmake -B builds
cmake --build builds -j4
```

Alternativamente, se você usa Linux ou Mac, pode executar, no mesmo diretório,

```shell
./build.sh -c   # Primeira vez executando, ou quando quiser um cleanbuilt
./build.sh      # Próximas vezes executando
```

que é um arquivo bash com o extado comando acima.



## Execução
Coloca no seu DAW (Digital Audio Workstation) preferido and e use! Também é possível rodar uma versão standalone, seu um host, no arquivo `./Plugin/builds/Standalone/VocalSynth`



## Referências
- JUDE, Gretchen. [How Vocaloid Works](https://link.springer.com/book/10.1007/978-3-031-92727-0). Cham: Springer Nature Switzerland, 2025.
- KENMOCHI, Hideki. [Singing synthesis as a new musical instrument](https://ieeexplore.ieee.org/document/6289138). In: IEEE, mar. 2012.
- JACOBI, I. [On variation and change in diphthongs and long vowels of spoken Dutch](https://dare.uva.nl/id/39bfa671-db0f-4725-959e-83b8bec183ad). 