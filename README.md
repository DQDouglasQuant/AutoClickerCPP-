# Auto Clicker em C++ - Gamer Auto Clicker

Ferramenta de automacao de cliques feita em C++ para Windows, criada especialmente para jogos como Tibia e MU Online.

## A historia por tras do projeto

Naquela epoca eu jogava muito Tibia e MU Online. Quem jogou sabe que nesses jogos existem tarefas repetitivas que exigem centenas de cliques, como pescar no Tibia, usar magia de cura repetidamente ou farmear em certas areas do MU Online.

No Tibia por exemplo, para pescar voce precisa ficar clicando no anzol o tempo todo. No MU Online certos builds precisam spammar habilidades ou itens constantemente. Fazer isso na mao por horas e cansativo e machuca o pulso.

Foi ai que pensei: "eu sei programar, por que nao faço minha propria ferramenta?". Esse foi meu projeto mais util ate entao porque eu realmente usava no dia a dia enquanto jogava.

## Como funciona

O programa cria uma thread separada que fica executando os cliques em loop enquanto esta ativo. A tecla F8 liga e desliga o auto clicker de qualquer lugar, mesmo com o jogo em primeiro plano, porque uso um Hotkey Global do Windows (RegisterHotKey).

## Funcionalidades

- Liga e desliga com a tecla F8 (atalho global, funciona com o jogo na frente)
- Tres modos de acao:
  - Clique com botao esquerdo do mouse (pescar no Tibia, usar itens)
  - Clique com botao direito do mouse
  - Spammar a barra de espaco (pular, atacar em alguns jogos)
- Intervalo configuravel em milissegundos (quanto menor, mais rapido)
- Status na tela mostrando se esta rodando ou parado

## Como usar

1. Abra o programa
2. Configure o intervalo de tempo desejado e clique em "Salvar Tempo"
3. Selecione qual acao quer repetir
4. Coloque o cursor onde quiser ou deixe o jogo aberto
5. Pressione F8 para iniciar
6. Pressione F8 novamente para parar

## Como compilar

Precisa do Dev-C++ ou MinGW instalado.

No Dev-C++ abra o `main.cpp` como projeto Win32 e compile.

Ou pelo terminal:
```
g++ -o AutoClicker.exe main.cpp -lgdi32 -luser32 -mwindows
```

Ou use o `build.bat` incluido.

## Tecnologias usadas

- C++
- Win32 API
- Threads do Windows (CreateThread)
- Hotkey Global (RegisterHotKey)
- mouse_event e keybd_event para simular entrada

## O que aprendi

Aprendi a criar threads no Windows para rodar codigo em paralelo, como registrar atalhos globais de teclado que funcionam mesmo com outra janela na frente, e como simular cliques e teclas usando as funcoes da API do Windows.

---

Autor: Douglas Machado
