# Infinity Train

Infinity Train é uma cena 3D de um vagão de trem deteriorado visto de dentro, cercado por um túnel escuro. O projeto combina iluminação instável, neblina e texturas gastas para reproduzir uma atmosfera abandonada e pouco iluminada.

## O que foi implementado

O projeto apresenta um vagão abandonado modelado proceduralmente em C++ e OpenGL, incluindo piso, teto, paredes, porta, pilares, luminárias, bancos laterais, costuras, trilhos, presilhas e alças suspensas. Foram criadas formas 3D por código, bem como um atlas de materiais com texturas procedurais de metal, tecido, vidro, piso, ferrugem, sujeira e desgaste. A renderização utiliza até seis lâmpadas animadas, neblina baseada em profundidade, transparência no vidro, segmentos móveis de túnel e pós-processamento com vinheta, granulação, poeira, bloom, aberração cromática e dithering.

## Vídeo de demonstração

> Insira aqui o vídeo ou GIF da aplicação em execução.

<!-- Exemplo: <video src="demo.mp4" controls width="800"></video> -->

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

Utilizei o GitHub Copilot com o modelo MAI Code 2 Flash para gerar e revisar partes do código C++ e dos shaders GLSL, criar comentários explicativos em arquivos do projeto, elaborar a documentação deste README e sugerir correções para erros de compilação. Os conteúdos gerados pela ferramenta foram revisados, ajustados e testados por mim durante a implementação.