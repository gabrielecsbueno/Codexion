<div align="center">

# 🧵 Codexion

### Objetivo: simular o compartilhamento de recursos sem deadlocks, trabalhando com threads e mutexes

<br>

<img src="https://skillicons.dev/icons?i=c,linux" height="48" alt="C e Linux">

![pthreads](https://img.shields.io/badge/pthreads-POSIX-blue?style=flat-square)
![Escalonadores](https://img.shields.io/badge/escalonadores-fifo_%C2%B7_edf-8A2BE2?style=flat-square)
![Flags](https://img.shields.io/badge/cc-Wall_Wextra_Werror_pthread-A42E2B?style=flat-square)
![Plataforma](https://img.shields.io/badge/plataforma-Linux_%C2%B7_macOS-lightgrey?style=flat-square&logo=linux&logoColor=white)

**Português** · [English](README.md) · [Español](README.es.md)

</div>

---

## 📌 Descrição

> Objetivo: simular o compartilhamento de recursos sem deadlocks, trabalhando com threads e mutexes

**Linguagem:** C

---

### 🎭 Cenário

O projeto tem como foco a simulação de uma sala de programadores (coders) compartilhando recursos escassos sem travar o sistema ou deixar alguém ter burnout.

Temos o seguinte cenário: vários coders estão sentados em uma mesa circular e no centro há um Compilador Quântico compartilhado. Nessa mesa cada coder passa continuamente pelas fases **Compilar -> Debugar -> Refatorar**. Para poder compilar, o coder precisa segurar 2 dongles USB ao mesmo tempo (um na mão esquerda e outro na direita), no entanto há 1 dongle colocado entre cada par de vizinhos da mesa.

Quando o coder termina de compilar, ele coloca ambos os dongles de volta na mesa e começa a depurar e após isso ele começa a refatorar. A simulação para quando um coder entra em burnout por falta de compilação, ou quando todos os coders completam o número de compilações exigido.

Os coders não se comunicam entre si, então eles não sabem se outro coder está prestes a entrar em burnout. Por isso há um monitor que analisa os coders.

---

### 🏗️ Estrutura do Projeto

```bash
codexion/
├── Makefile
├── inc/
│   └── codexion.h
├── src/
│   ├── core/
│   │   ├── main.c
│   │   ├── parse.c
│   │   ├── time_utils.c
│   │   ├── init.c
│   │   ├── state.c
│   │   └── coder_state.c
│   ├── heap/
│   │   ├── heap.c
│   │   ├── heap_ops.c
│   │   ├── heap_sift.c
│   │   └── cmp.c
│   ├── threads/
│   │   ├── log.c
│   │   ├── routine.c
│   │   └── monitor.c
│   └── sync/
│       ├── dongle.c
│       ├── dongle_ops.c
│       └── cleanup.c
│
├── README.md         # English
├── README.es.md      # Español
└── README.pt.md      # Português
```

#### ⚙️ Core e Inicialização ( src/core/ )

- **`src/core/main.c`** — Ponto de entrada do programa. Coordena a sequência global: parsing dos argumentos -> inicialização do programa -> disparo das threads -> espera pelo término -> liberação de recursos.
- **`src/core/parse.c`** — Validação e conversão dos 8 argumentos de entrada.
- **`src/core/time_utils.c`** — Funções utilitárias de tempo em milissegundos.
- **`src/core/init.c`** — Alocação de memória e inicialização das estruturas principais e dos seus respectivos mutexes.
- **`src/core/state.c`** — Getters e setters protegidos por mutex para controlar o estado da simulação e sinalizar a parada das threads.
- **`src/core/coder_state.c`** — Getters e setters protegidos pelo mutex do coder para o contador de compilações e o instante da última compilação.

#### 🗃️ Fila de Prioridade / Heap ( src/heap/ )

- **`src/heap/heap.c`** — Funções de inicialização, destruição e inspeção do min-heap de requisições.
- **`src/heap/heap_ops.c`** — Operações de inserção e remoção no heap.
- **`src/heap/heap_sift.c`** — Reorganização dos nós no array do heap e troca de posições.
- **`src/heap/cmp.c`** — Comparadores determinísticos para os escalonadores FIFO e EDF com desempate por ID.

#### 🧵 Threads de Coders e Logs ( src/threads/ )

- **`src/threads/log.c`** — Função de saída unificada e protegida por mutex para garantir que as mensagens de mudança de estado saiam serializadas sem entrelaçamento de linhas.
- **`src/threads/routine.c`** — Ciclo de vida da thread do coder, executando as fases *compile -> debug -> refactor* e a barreira de largada para sincronizar o início.
- **`src/threads/monitor.c`** — Thread de monitoramento independente responsável por verificar se algum coder sofreu *burnout* ou se todos atingiram o número necessário de compilações.

#### 🔒 Sincronização ( src/sync/ )

- **`src/sync/dongle.c`** — Gerenciamento de acesso e arbitragem dos dongles USB com mutex e variáveis de condição.
- **`src/sync/dongle_ops.c`** — Aquisição e liberação do par de dongles de um coder, sempre em ordem crescente de `id`.
- **`src/sync/cleanup.c`** — Destruição dos mutexes/cond vars e liberação completa de memória alocada, incluindo tratamento de falhas parciais.

---

### 🚧 Casos de bloqueio gerenciados - Blocking cases handled

| Problema | Como foi tratado |
| --- | --- |
| **Deadlock** (espera circular de Coffman) | Os dongles são sempre adquiridos em ordem crescente de `id`, nunca na ordem esquerda/direita. Sem ciclo de espera, não há deadlock. |
| **Posse e espera** (*hold and wait*) | O coder registra as **duas** requisições antes de esperar por qualquer uma delas, então a arbitragem decide a ordem em vez de cada coder segurar um dongle e travar o vizinho. |
| **Inanição** (*starvation*) | Cada dongle tem uma fila de prioridade (min-heap) com política `fifo` ou `edf`, então ninguém passa na frente de quem já esperava. Um atraso de 10 ms na largada dos coders pares evita que a primeira rodada vire fila indiana. |
| **Cooldown** | Ao liberar, o dongle grava `free_at_ms = now + cooldown`. Quem espera usa `pthread_cond_timedwait` até esse instante, em vez de consultar o relógio em laço. |
| **Burnout** | Uma thread monitora varre os coders a cada 1 ms comparando `now - last_compile_start` com o `time_to_burnout`, bem dentro da tolerância de 10 ms exigida. |
| **Log entrelaçado** | Toda mensagem sai de uma única função, sob o `log_mutex`. Nenhuma linha se mistura com outra, e nada é impresso depois do fim da simulação, exceto o próprio `burned out`. |
| **Aviso perdido** (*lost wakeup*) | Todo `pthread_cond_broadcast` acontece com o mutex do dongle trancado, inclusive o do monitor ao declarar o burnout. Assim nenhum coder dorme logo depois de um aviso que deveria tê-lo acordado. |
| **Despertar espúrio** | A espera fica sempre dentro de um `while` que reavalia o predicado, nunca de um `if`. |
| **Caso `n == 1`** | Com um único dongle o segundo nunca existe, então o coder espera passivamente numa variável de condição até o monitor declarar o burnout, sem espera ativa e sem travar o programa. |
| **Encerramento** | A flag `simulation_over` é checada dentro das esperas e dos sleeps, então a simulação para no instante do burnout em vez de aguardar o fim dos tempos já iniciados. |

---

### 🔗 Mecanismos de sincronização de threads - Thread synchronization mechanisms

- **`pthread_mutex_t`** — há um mutex por dado compartilhado, nunca um mutex geral: quatro na `t_table` (`stop_lock` para a flag de parada, `log_mutex` para a saída, `ready_lock` para a largada e `seq_lock` para o contador de chegada), um por coder (protegendo `last_compile_start` e `compiles_done`) e um por dongle (protegendo o dono, o cooldown e a fila). Como cada dongle tem o seu próprio mutex, coders em lados opostos da mesa não competem entre si.

- **`pthread_cond_t`** — há uma variável de condição por dongle, onde os coders esperam de forma passiva em vez de consultar o relógio em laço. Usamos `pthread_cond_wait` quando o dongle está ocupado e `pthread_cond_timedwait` quando ele está livre mas em cooldown, acordando no instante exato de `free_at_ms`. O aviso é sempre `broadcast` e nunca `signal`, porque vários coders podem esperar pelo mesmo dongle com predicados diferentes, e acordar apenas um deixaria o predicado correto sem resposta.

- **Evento de largada** — a flag `ready`, protegida pelo `ready_lock`, funciona como uma barreira de início: cada thread espera por ela antes de disputar qualquer dongle. Isso garante que o cronômetro do burnout só comece depois que todas as threads existirem, o que importa quando a criação de 200 threads leva algumas dezenas de milissegundos.

- **Como as condições de corrida são evitadas** — nenhum campo compartilhado é lido ou escrito fora do seu mutex, e todo acesso passa por uma função de acesso (`sim_is_over`, `get_compiles_done`, `next_seq`, entre outras). Quem tranca é sempre quem toca o dado direto, então o chamador nunca tranca de novo — trancar duas vezes um mutex não recursivo travaria a própria thread. A espera fica sempre dentro de um `while` que reavalia o predicado, nunca de um `if`.

- **Comunicação coder ↔ monitor** — os dois lados não trocam mensagens, apenas compartilham estado protegido. O coder escreve `last_compile_start` sob o seu próprio mutex ao começar a compilar; o monitor lê esse mesmo campo sob o mesmo mutex a cada varredura. Ao detectar o burnout, o monitor escreve `simulation_over` sob o `stop_lock` e faz `broadcast` em todos os dongles, cada um com o seu mutex trancado, para que nenhum coder continue dormindo. Os coders, por sua vez, consultam essa flag dentro das esperas e dos sleeps, e encerram sozinhos.

---

### 🧮 Política de escalonamento

**FIFO**: ordena por `seq` (sequência por ordem de chegada) crescente. Como `seq` é único e monotônico, nunca há empate — a política é determinística de graça.

**EDF** (*Earliest Deadline First*): ordena por `deadline` crescente. Aqui há empate possível, porque dois coders podem ter começado a compilar no mesmo milissegundo. Para a política ser *fully deterministic*, o desempate segue três critérios:

1. Menor `deadline`
2. Em caso de empate, menor `seq` — quem pediu primeiro
3. Em caso de novo empate, menor `coder_id`

O `deadline` de um coder muda a cada compilação. Ele é calculado na hora do pedido (`last_compile_start + time_to_burnout`), então a requisição entra na fila já com o valor correto e não muda enquanto espera.

---

## 🚀 Instruções

### 🔨 Compilação

```bash
make
```

---

### ▶️ Execução

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

- **`number_of_coders`**
    - Número de pessoas/coders que programam e também o número de dongles
    - De tipo `int` >= 1

- **`time_to_burnout`**
    - Tempo máximo que um coder pode ficar sem **começar** a compilar
    - Contado desde o início da sua última compilação, ou desde o início da simulação. Se esse tempo se esgota, o coder entra em burnout e a simulação encerra
    - De tipo `int` (em milissegundos) >= 1

- **`time_to_compile`**
    - Tempo que um coder leva para compilar
    - Durante esse tempo, deve segurar dois dongles
    - De tipo `int` (em milissegundos) >= 1

- **`time_to_debug`**
    - Tempo que um coder leva para debugar
    - De tipo `int` (em milissegundos) >= 1

- **`time_to_refactor`**
    - Tempo que um coder leva para refatorar
    - De tipo `int` (em milissegundos) >= 1

- **`number_of_compiles_required`**
    - Número de ciclos que cada coder precisa cumprir
    - De tipo `int` >= 1

- **`dongle_cooldown`**
    - Tempo que um dongle fica indisponível, para esfriamento, depois de ser liberado por um coder
    - De tipo `int` (em milissegundos) >= 0

- **`scheduler`**
    - Política de arbitragem usada por cada dongle para decidir quem o obtém quando mais de uma pessoa o solicita
    - De tipo:
        - `fifo` (*First In, First Out*): o dongle concede ao coder que solicitou primeiro
        - `edf` (*Earliest Deadline First*): o dongle concede ao coder que está mais próximo ao burnout (deadline = last_compile_start + time_to_burnout)

> ⚠️ Qualquer entrada inválida — número de argumentos diferente de 8, valor negativo, valor não inteiro ou scheduler diferente de `fifo` e `edf` — faz o programa escrever `Error` na saída de erro e encerrar com código 1.

---

### 🧪 Exemplos

**Nível 1:**

```bash
./codexion 5 800 200 200 100 5 0 fifo
./codexion 5 800 200 200 100 5 0 fifo | grep -c "comp"
```
> Passa: ninguém queima e os 5 coders completam as 5 compilações.

```bash
./codexion 2 400 100 100 100 10 0 edf
```
> Passa: os 2 coders se alternam e completam as 10 compilações.

**Nível 2:**

```bash
./codexion 5 800 200 200 100 7 60 fifo
```
> Passa: o cooldown de 60 ms é respeitado e ainda há folga no prazo.

```bash
./codexion 200 800 200 200 100 5 0 edf
```
> Passa: 200 threads sem deadlock e sem entrelaçamento de linhas no log.

**Nível 3:**

```bash
./codexion 1 800 200 200 100 5 0 fifo
```
> Não passa: com 1 dongle o coder espera o segundo para sempre e queima em ~800 ms.

```bash
./codexion 4 310 200 100 10 5 0 edf
```
> Não passa: o ciclo de 310 ms não deixa margem no prazo e alguém queima em ~310 ms.

```bash
./codexion 5 800 200 200 100 5 300 fifo
```
> Não passa: o ciclo de 500 ms mais 300 ms de cooldown estoura o prazo de 800 ms.

**Verificar diferença:**

```bash
./codexion 15 350 200 200 100 5 0 fifo > fifo.txt
./codexion 15 350 200 200 100 5 0 edf > edf.txt
```

---

### 🧯 Verificar vazamento de memória

```bash
valgrind --leak-check=full <execucao>
valgrind --tool=helgrind <execucao>
```

---

## 📚 Recursos

### 🔖 Documentações e links úteis

- [Threads na linguagem C](https://dev.to/pliniohr/threads-na-linguagem-c-598k)
- [Programação de Threads POSIX](https://hpc-tutorials.llnl.gov/posix/#note-this-tutorial-is-no-longer-supported-it-remains-for-archival-purposes)
- [Programa C para implementar o Binary Heap](https://www.geeksforgeeks.org/c/c-program-to-implement-binary-heap/)
- [Implement Heap in C](https://ssojet.com/data-structures/implement-heap-in-c#heap-data-structure-fundamentals-in-c)

**Livros, artigos e textos**

- The Linux Programming Interface, Kerrisk
- Operating Systems: Three Easy Pieces (OSTEP), Remzi H. Arpaci-Dusseau e Andrea C. Arpaci-Dusseau
- Texto original do Problema do Jantar dos Filósofos, Hierarchical ordering of sequential processes — Edsger W. Dijkstra (1971)
- System Deadlocks — E. G. Coffman Jr. (1971)

---

### 🤖 Uso da IA

O agente de IA Sonnet, do Claude, foi utilizado para auxiliar na estruturação do projeto (como pastas e subpastas, assim como suas nomenclaturas corretas). Auxílio indicando quais testes unitários poderiam ser feitos. Tradução de todas as variáveis, funções e comentários para inglês. Assim como a tradução deste README.

---

<div align="center">

### ✨ Nota

*Este projeto foi criado como parte do currículo da 42 por [gabde-so](https://profile-v3.intra.42.fr/users/gabde-so)*

![42](https://img.shields.io/badge/42-Codexion-000000?style=for-the-badge&logo=42&logoColor=white)

</div>
