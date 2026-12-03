# Uso de IA no projeto

## 1. Simplificar o botão de sair

**Problema ou objetivo.** Criar o primeiro botão do menu, o botão para sair.

**Pedido ao agente.** coloque um botão no menu para sair do jogo mantenha a identidade visual do jogo e crie testes automatizados.

**Contribuição recebida.** O botão usa o Rectangle do raylib, UpdateMenu() devolve MENU_QUIT e os testes conferem a cor do botão.

**Decisão da dupla.** A simplificação foi aceita. O módulo separado de botões foi rejeitado porque repetia o que o raylib já faz.

**Verificação.** ./bin/Debug/menu_tests imprimiu menu tests passed. O botão continuou azul-escuro e laranja no hover.

## 2. Separar o jogo de ritmo do teste

**Problema ou objetivo.** A cena de teste precisava comparar o Z com a batida, e os próximos minigames precisavam reutilizar essa conta sem copiar o teste.

**Pedido ao agente.** Without chaging how the game works, move everything from the test.c to a seperate .c file

**Contribuição recebida.** A conta do acerto, do aviso e do miss foi para rhythm.c. test.c ficou com a lista pressBeats e com desenhar a cena.

**Decisão da dupla.** A divisão foi aceita.

**Verificação.** make gerou o executável de novo e os testes do menu continuaram passando. No jogo, Ctrl+0 mostra o aviso e a diferença do Z em milissegundos.

## 3. Compilar no Linux e trocar a música

**Problema ou objetivo.** Uma máquina rodava o projeto e a outra não. As edições não apareciam no executável, e a música parava ao trocar de cena.

**Pedido ao agente.** I git cloned this into another linux, followed the Linux Users read me and it didn´t work.

**Contribuição recebida.** colocou no README os pacotes de X11 e OpenGL, e os makefiles gerados saíram do Git. No código, o índice da música deixou de voltar para 0 todo frame.

**Decisão da dupla.** As instruções e ignorar os makefiles foram aceitos. A troca de música foi mantida nas mesmas teclas, só com o índice guardado fora do loop.

**Verificação.** O make no Linux gerou um executável ELF. A compilação nova carregou as quatro músicas, sem o aviso de arquivo não encontrado.
