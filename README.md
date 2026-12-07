# Infinity Train

Implementação em OpenGL puro de uma cena 3D feita de um vagão de trem deteriorado visto de dentro, cercado por um túnel escuro. O projeto combina iluminação instável, neblina e texturas gastas para reproduzir uma atmosfera abandonada e pouco iluminada.

## O que foi implementado

O projeto apresenta um vagão abandonado modelado proceduralmente em C++ e OpenGL, incluindo piso, teto, paredes, porta, pilares, luminárias, bancos laterais, costuras, trilhos, presilhas e alças suspensas. Foram criadas formas 3D por código, bem como um atlas de materiais com texturas procedurais de metal, tecido, vidro, piso, ferrugem, sujeira e desgaste. A renderização utiliza lâmpadas animadas, neblina baseada em profundidade, transparência no vidro, segmentos móveis de túnel e pós-processamento com vinheta, granulação, poeira, bloom, aberração cromática e dithering.

## Vídeo de demonstração

[Vídeo de demonstração](https://github.com/user-attachments/assets/007d08ec-5cd6-4455-b779-1614df7c3b54)

## Dependências

- CMake 3.16 ou superior
- Compilador C++17
- OpenGL
- GLFW 3.4
- GLEW
- GLM

## Como executar

```bash
cmake -S . -B build
cmake --build build -j
./build/InfinityTrain
```

## Controles

- `Esc`: fechar a aplicação.

## Declaração de uso de ferramentas de IA

Utilizei o GitHub Copilot com o modelo MAI Code 2 Flash como apoio à escrita e revisão de código C++/OpenGL e shaders GLSL, com sugestões para depuração e revisão da documentação (README e CMake); em alguns trechos, o Copilot sugeriu código ou shaders que foram posteriormente revisados, adaptados e testados por mim. A definição do tema, a arquitetura geral do projeto, as decisões de renderização,etc são de minha autoria; não foram usadas engines gráficas ou bibliotecas que escondam o OpenGL, nem código de terceiros.
