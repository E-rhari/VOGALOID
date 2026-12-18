# 🗣️ ∿ VOGALOID ∿ 🇧🇷

[Brazilian Portuguese description](./readme.md)

A final project for the Scientific Computing and Data Analysis course (term 2026.2), taught by Professor João Paixão.

This is a simple vocal synthesizer that artificially renders a human voice singing Brazilian Portuguese vowels using formant synthesis.

Although the name alludes to the "VOCALOID" synthesizer, the technology employed and the resulting output are quite different.

## Dependencies
### JUCE
JUCE is the virtual instrument development framework used in this project. It is required to compile the program.

Download [JUCE](https://juce.com/download/) and place it in the `C:/install/JUCE` directory (for Windows users) or `~/JUCE` (for Mac and Linux users). Alternatively, you may install it in a location of your choice, provided that you update the `CMakeLists.txt` file to reflect this change.

### CMake
To facilitate compilation across different operating systems, this project uses [CMake](https://cmake.org/download/).

## Compilation

In the `Plugin` directory, run:

```shell
cmake -B builds
cmake --build builds -j4
```

Alternatively, if you are using Linux or Mac, you can run the following from the same directory:

```shell
./build.sh -c   # For the initial build, or to perform a clean build
./build.sh      # For subsequent builds
```

This is a bash script that executes the commands mentioned above.

## Usage
Load it into your preferred DAW (Digital Audio Workstation) and start using it! You can also run a standalone version—without a host—by executing the file located at `./Plugin/builds/Standalone/VocalSynth`.

## References
### Books
- JUDE, Gretchen. [**How ​​Vocaloid Works**](https://link.springer.com/book/10.1007/978-3-031-92727-0). Cham: Springer Nature Switzerland, 2025.
- HOLLEMANS, Matthijs. [**Code Your Own Synth Plug-Ins With C++ and JUCE**](https://leanpub.com/synth-plugin). Leanpub, 2021.
- B.P. LATHI. **Signals and Linear Systems - 2.ed**. [S.l.]: Bookman, 2006.
- STRANG, Gilbert. **Linear Algebra and Learning from Data**. [S.l.]: Wellesley-Cambridge Press, 2019.
- STRANG, Gilbert. **Linear algebra and its applications**. Delhi: Cengage Learning, , Cop, 2017.

### Blogs
- MCFEE, Brian. [**Digital Signals Theory**](https://brianmcfee.net/dstbook-site/content/intro.html). Accessed on: December 16, 2026.
- HOLLEMANS, Matthijs. [**FFT Processing in JUCE**](https://audiodev.blog/fft-processing/). Accessed on: December 16, 2026.


### Articles
- FAILS, Willis. [**An Acoustic Overview of Portuguese Vowels**](https://scholarsarchive.byu.edu/cgi/viewcontent.cgi?article=1117&context=dlls).
- KENMOCHI, Hideki. [**Singing synthesis as a new musical instrument**](https://ieeexplore.ieee.org/document/6289138). In: IEEE, Mar. 2012.
- JACOBI, I. [**On variation and change in diphthongs and long vowels of spoken Dutch**](https://dare.uva.nl/id/39bfa671-db0f-4725-959e-83b8bec183ad).

### Repositories
- CARIOLA, Pietro; ESPADOTO, Mateus. [**Repository for JUCE projects**](https://github.com/pietrocariola/juce).
Enviar feedback
Pressione a tecla Tab para ver as ações