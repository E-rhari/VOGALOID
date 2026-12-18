# 🗣️ ∿ VOGALOID ∿ 🇧🇷 

[English description](./readme-en.md)

Projeto para o trabalho final de Computação Científica e Análise de Dados de 2026.2 ministrada pelo professor João Paixão.

Este é um sintetizador vocal simples, renderizando artificialmente a voz de um humano cantando vogais do português brasileiro através da síntese de formantes. 

Por mais que o nome aluda ao sintetizador "VOCALOID", a tecnologia usada e os resultados são bem diferentes. 


## Dependências
### JUCE
JUCE é o framework de desenvolvimento de instrumentos virtuais utilizado nesse projeto. Ele é necessário para compilar o programa.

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
./build.sh -c   # Primeira vez executando, ou quando quiser um cleanbuild
./build.sh      # Próximas vezes executando
```

que é um arquivo bash com o extado comando acima.



## Execução
Coloca no seu DAW (Digital Audio Workstation) preferido and e use! Também é possível rodar uma versão standalone, seu um host, no arquivo `./Plugin/builds/Standalone/VocalSynth`



## Referências
### Livros
- JUDE, Gretchen. [**How Vocaloid Works**](https://link.springer.com/book/10.1007/978-3-031-92727-0). Cham: Springer Nature Switzerland, 2025.
- HOLLEMANS, Matthijs. [**Code Your Own Synth Plug-Ins With C++ and JUCE**](https://leanpub.com/synth-plugin). Leanpub, 2022.
- B.P. LATHI. **Sinais e Sistemas Lineares - 2.ed**. [S.l.]: Bookman, 2006.
- STRANG, Gilbert. **Linear Algebra and Learning from Data**. [S.l.]: Wellesley-Cambridge Press, 2019.
- STRANG, Gilbert. **Linear algebra and its applications**. Delhi: Cengage Learning, , Cop, 2017.

### Blogs
- MCFEE, Brian. [**Digital Signals Theory**](https://brianmcfee.net/dstbook-site/content/intro.html). Acesso em: 16 dez.. 2026.
- HOLLEMANS, Matthijs. [**FFT Processing in JUCE**](https://audiodev.blog/fft-processing/). Acesso em: 16 dez.. 2026.


### Artigos
- FAILS, Willis. [**An Acoustic Overview of Portuguese Vowels**](https://scholarsarchive.byu.edu/cgi/viewcontent.cgi?article=1117&context=dlls).
- KENMOCHI, Hideki. [**Singing synthesis as a new musical instrument**](https://ieeexplore.ieee.org/document/6289138). In: IEEE, mar. 2012.
- JACOBI, I. [**On variation and change in diphthongs and long vowels of spoken Dutch**](https://dare.uva.nl/id/39bfa671-db0f-4725-959e-83b8bec183ad). 

### Repositórios
- CARIOLA, Pietro; ESPADOTO, Mateus. [**Repository for JUCE projects**](https://github.com/pietrocariola/juce).