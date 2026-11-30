<div align="center">

# 🧵 Codexion

### Objetivo: simular el uso compartido de recursos sin deadlocks, trabajando con hilos y mutexes

<br>

<img src="https://skillicons.dev/icons?i=c,linux" height="48" alt="C y Linux">

![pthreads](https://img.shields.io/badge/pthreads-POSIX-blue?style=flat-square)
![Planificadores](https://img.shields.io/badge/planificadores-fifo_%C2%B7_edf-8A2BE2?style=flat-square)
![Flags](https://img.shields.io/badge/cc-Wall_Wextra_Werror_pthread-A42E2B?style=flat-square)
![Plataforma](https://img.shields.io/badge/plataforma-Linux_%C2%B7_macOS-lightgrey?style=flat-square&logo=linux&logoColor=white)

**Español** · [English](README.md) · [Português](README.pt.md)

</div>

---

## 📌 Descripción

> Objetivo: simular el uso compartido de recursos sin deadlocks, trabajando con hilos y mutexes

**Lenguaje:** C

---

### 🎭 Escenario

El proyecto se centra en la simulación de una sala de programadores (coders) que comparten recursos escasos sin bloquear el sistema ni dejar que alguien sufra burnout.

El escenario es el siguiente: varios coders están sentados en una mesa circular y en el centro hay un Compilador Cuántico compartido. En esa mesa cada coder pasa continuamente por las fases **Compilar -> Depurar -> Refactorizar**. Para poder compilar, el coder necesita sujetar 2 dongles USB al mismo tiempo (uno en la mano izquierda y otro en la derecha), pero solo hay 1 dongle colocado entre cada par de vecinos de la mesa.

Cuando el coder termina de compilar, deja ambos dongles de vuelta en la mesa y empieza a depurar, y después de eso empieza a refactorizar. La simulación se detiene cuando un coder sufre burnout por falta de compilación, o cuando todos los coders completan el número de compilaciones exigido.

Los coders no se comunican entre sí, por lo que no saben si otro coder está a punto de sufrir burnout. Por eso hay un monitor que los analiza.

---

### 🏗️ Estructura del Proyecto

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

#### ⚙️ Core e Inicialización ( src/core/ )

- **`src/core/main.c`** — Punto de entrada del programa. Coordina la secuencia global: parsing de los argumentos -> inicialización del programa -> lanzamiento de los hilos -> espera a que terminen -> liberación de recursos.
- **`src/core/parse.c`** — Validación y conversión de los 8 argumentos de entrada.
- **`src/core/time_utils.c`** — Funciones utilitarias de tiempo en milisegundos.
- **`src/core/init.c`** — Asignación de memoria e inicialización de las estructuras principales y de sus respectivos mutexes.
- **`src/core/state.c`** — Getters y setters protegidos por mutex para controlar el estado de la simulación y señalar la parada de los hilos.
- **`src/core/coder_state.c`** — Getters y setters protegidos por el mutex del coder para el contador de compilaciones y el instante de la última compilación.

#### 🗃️ Cola de Prioridad / Heap ( src/heap/ )

- **`src/heap/heap.c`** — Funciones de inicialización, destrucción e inspección del min-heap de peticiones.
- **`src/heap/heap_ops.c`** — Operaciones de inserción y eliminación en el heap.
- **`src/heap/heap_sift.c`** — Reorganización de los nodos en el array del heap e intercambio de posiciones.
- **`src/heap/cmp.c`** — Comparadores deterministas para los planificadores FIFO y EDF con desempate por ID.

#### 🧵 Hilos de Coders y Logs ( src/threads/ )

- **`src/threads/log.c`** — Función de salida unificada y protegida por mutex para garantizar que los mensajes de cambio de estado salgan serializados sin entrelazado de líneas.
- **`src/threads/routine.c`** — Ciclo de vida del hilo del coder, que ejecuta las fases *compile -> debug -> refactor* y la barrera de arranque para sincronizar el inicio.
- **`src/threads/monitor.c`** — Hilo de monitorización independiente, responsable de verificar si algún coder ha sufrido *burnout* o si todos han alcanzado el número necesario de compilaciones.

#### 🔒 Sincronización ( src/sync/ )

- **`src/sync/dongle.c`** — Gestión de acceso y arbitraje de los dongles USB con mutex y variables de condición.
- **`src/sync/dongle_ops.c`** — Adquisición y liberación del par de dongles de un coder, siempre en orden creciente de `id`.
- **`src/sync/cleanup.c`** — Destrucción de los mutexes/cond vars y liberación completa de la memoria asignada, incluyendo el tratamiento de fallos parciales.

---

### 🚧 Casos de bloqueo gestionados - Blocking cases handled

| Problema | Cómo se ha tratado |
| --- | --- |
| **Deadlock** (espera circular de Coffman) | Los dongles se adquieren siempre en orden creciente de `id`, nunca en el orden izquierda/derecha. Sin ciclo de espera, no hay deadlock. |
| **Retención y espera** (*hold and wait*) | El coder registra **ambas** peticiones antes de esperar por cualquiera de ellas, por lo que el arbitraje decide el orden en vez de que cada coder retenga un dongle y bloquee al vecino. |
| **Inanición** (*starvation*) | Cada dongle tiene una cola de prioridad (min-heap) con política `fifo` o `edf`, así que nadie se adelanta a quien ya esperaba. Un retardo de 10 ms en el arranque de los coders pares evita que la primera ronda se convierta en una fila india. |
| **Cooldown** | Al liberarlo, el dongle guarda `free_at_ms = now + cooldown`. Quien espera usa `pthread_cond_timedwait` hasta ese instante, en vez de consultar el reloj en un bucle. |
| **Burnout** | Un hilo monitor recorre los coders cada 1 ms comparando `now - last_compile_start` con el `time_to_burnout`, bien dentro de la tolerancia de 10 ms exigida. |
| **Log entrelazado** | Todo mensaje sale de una única función, bajo el `log_mutex`. Ninguna línea se mezcla con otra, y nada se imprime después del fin de la simulación, excepto el propio `burned out`. |
| **Aviso perdido** (*lost wakeup*) | Todo `pthread_cond_broadcast` ocurre con el mutex del dongle bloqueado, incluido el del monitor al declarar el burnout. Así ningún coder se duerme justo después de un aviso que debería haberlo despertado. |
| **Despertar espurio** | La espera está siempre dentro de un `while` que reevalúa el predicado, nunca de un `if`. |
| **Caso `n == 1`** | Con un único dongle el segundo nunca existe, así que el coder espera de forma pasiva en una variable de condición hasta que el monitor declara el burnout, sin espera activa y sin bloquear el programa. |
| **Cierre** | La bandera `simulation_over` se comprueba dentro de las esperas y de los sleeps, por lo que la simulación se detiene en el instante del burnout en vez de aguardar el fin de los tiempos ya iniciados. |

---

### 🔗 Mecanismos de sincronización de hilos - Thread synchronization mechanisms

- **`pthread_mutex_t`** — hay un mutex por dato compartido, nunca un mutex general: cuatro en la `t_table` (`stop_lock` para la bandera de parada, `log_mutex` para la salida, `ready_lock` para el arranque y `seq_lock` para el contador de llegada), uno por coder (que protege `last_compile_start` y `compiles_done`) y uno por dongle (que protege el dueño, el cooldown y la cola). Como cada dongle tiene su propio mutex, los coders en lados opuestos de la mesa no compiten entre sí.

- **`pthread_cond_t`** — hay una variable de condición por dongle, donde los coders esperan de forma pasiva en vez de consultar el reloj en un bucle. Usamos `pthread_cond_wait` cuando el dongle está ocupado y `pthread_cond_timedwait` cuando está libre pero en cooldown, despertando en el instante exacto de `free_at_ms`. El aviso es siempre `broadcast` y nunca `signal`, porque varios coders pueden esperar por el mismo dongle con predicados diferentes, y despertar solo a uno dejaría el predicado correcto sin respuesta.

- **Evento de arranque** — la bandera `ready`, protegida por el `ready_lock`, funciona como una barrera de inicio: cada hilo espera por ella antes de disputar cualquier dongle. Esto garantiza que el cronómetro del burnout solo empiece después de que todos los hilos existan, lo que importa cuando la creación de 200 hilos lleva algunas decenas de milisegundos.

- **Cómo se evitan las condiciones de carrera** — ningún campo compartido se lee ni se escribe fuera de su mutex, y todo acceso pasa por una función de acceso (`sim_is_over`, `get_compiles_done`, `next_seq`, entre otras). Quien bloquea es siempre quien toca el dato directamente, así que el llamador nunca bloquea de nuevo — bloquear dos veces un mutex no recursivo bloquearía el propio hilo. La espera está siempre dentro de un `while` que reevalúa el predicado, nunca de un `if`.

- **Comunicación coder ↔ monitor** — ambos lados no intercambian mensajes, solo comparten estado protegido. El coder escribe `last_compile_start` bajo su propio mutex al empezar a compilar; el monitor lee ese mismo campo bajo el mismo mutex en cada barrido. Al detectar el burnout, el monitor escribe `simulation_over` bajo el `stop_lock` y hace `broadcast` en todos los dongles, cada uno con su mutex bloqueado, para que ningún coder siga durmiendo. Los coders, por su parte, consultan esa bandera dentro de las esperas y de los sleeps, y terminan por sí solos.

---

### 🧮 Política de planificación

**FIFO**: ordena por `seq` (secuencia por orden de llegada) creciente. Como `seq` es único y monotónico, nunca hay empate — la política es determinista de forma gratuita.

**EDF** (*Earliest Deadline First*): ordena por `deadline` creciente. Aquí sí es posible el empate, porque dos coders pueden haber empezado a compilar en el mismo milisegundo. Para que la política sea *fully deterministic*, el desempate sigue tres criterios:

1. Menor `deadline`
2. En caso de empate, menor `seq` — quien pidió primero
3. En caso de nuevo empate, menor `coder_id`

El `deadline` de un coder cambia en cada compilación. Se calcula en el momento de la petición (`last_compile_start + time_to_burnout`), por lo que la petición entra en la cola ya con el valor correcto y no cambia mientras espera.

---

## 🚀 Instrucciones

### 🔨 Compilación

```bash
make
```

---

### ▶️ Ejecución

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

- **`number_of_coders`**
    - Número de personas/coders que programan y también el número de dongles
    - De tipo `int` >= 1

- **`time_to_burnout`**
    - Tiempo máximo que un coder puede estar sin **empezar** a compilar
    - Contado desde el inicio de su última compilación, o desde el inicio de la simulación. Si ese tiempo se agota, el coder sufre burnout y la simulación termina
    - De tipo `int` (en milisegundos) >= 1

- **`time_to_compile`**
    - Tiempo que un coder tarda en compilar
    - Durante ese tiempo, debe sujetar dos dongles
    - De tipo `int` (en milisegundos) >= 1

- **`time_to_debug`**
    - Tiempo que un coder tarda en depurar
    - De tipo `int` (en milisegundos) >= 1

- **`time_to_refactor`**
    - Tiempo que un coder tarda en refactorizar
    - De tipo `int` (en milisegundos) >= 1

- **`number_of_compiles_required`**
    - Número de ciclos que cada coder debe cumplir
    - De tipo `int` >= 1

- **`dongle_cooldown`**
    - Tiempo que un dongle queda indisponible, para enfriamiento, después de ser liberado por un coder
    - De tipo `int` (en milisegundos) >= 0

- **`scheduler`**
    - Política de arbitraje usada por cada dongle para decidir quién lo obtiene cuando más de una persona lo solicita
    - De tipo:
        - `fifo` (*First In, First Out*): el dongle se concede al coder que lo solicitó primero
        - `edf` (*Earliest Deadline First*): el dongle se concede al coder que está más cerca del burnout (deadline = last_compile_start + time_to_burnout)

> ⚠️ Cualquier entrada inválida — número de argumentos distinto de 8, valor negativo, valor no entero o scheduler distinto de `fifo` y `edf` — hace que el programa escriba `Error` en la salida de error y termine con código 1.

---

### 🧪 Ejemplos

**Nivel 1:**

```bash
./codexion 5 800 200 200 100 5 0 fifo
./codexion 5 800 200 200 100 5 0 fifo | grep -c "comp"
```
> Pasa: nadie sufre burnout y los 5 coders completan las 5 compilaciones.

```bash
./codexion 2 400 100 100 100 10 0 edf
```
> Pasa: los 2 coders se alternan y completan las 10 compilaciones.

**Nivel 2:**

```bash
./codexion 5 800 200 200 100 7 60 fifo
```
> Pasa: el cooldown de 60 ms se respeta y aún hay margen en el plazo.

```bash
./codexion 200 800 200 200 100 5 0 edf
```
> Pasa: 200 hilos sin deadlock y sin entrelazado de líneas en el log.

**Nivel 3:**

```bash
./codexion 1 800 200 200 100 5 0 fifo
```
> No pasa: con 1 dongle el coder espera el segundo para siempre y sufre burnout en ~800 ms.

```bash
./codexion 4 310 200 100 10 5 0 edf
```
> No pasa: el ciclo de 310 ms no deja margen en el plazo y alguien sufre burnout en ~310 ms.

```bash
./codexion 5 800 200 200 100 5 300 fifo
```
> No pasa: el ciclo de 500 ms más 300 ms de cooldown supera el plazo de 800 ms.

**Verificar diferencia:**

```bash
./codexion 15 350 200 200 100 5 0 fifo > fifo.txt
./codexion 15 350 200 200 100 5 0 edf > edf.txt
```

---

### 🧯 Verificar fugas de memoria

```bash
valgrind --leak-check=full <ejecucion>
valgrind --tool=helgrind <ejecucion>
```

---

## 📚 Recursos

### 🔖 Documentación y enlaces útiles

- [Threads na linguagem C](https://dev.to/pliniohr/threads-na-linguagem-c-598k)
- [Programação de Threads POSIX](https://hpc-tutorials.llnl.gov/posix/#note-this-tutorial-is-no-longer-supported-it-remains-for-archival-purposes)
- [Programa C para implementar o Binary Heap](https://www.geeksforgeeks.org/c/c-program-to-implement-binary-heap/)
- [Implement Heap in C](https://ssojet.com/data-structures/implement-heap-in-c#heap-data-structure-fundamentals-in-c)

**Libros, artículos y textos**

- The Linux Programming Interface, Kerrisk
- Operating Systems: Three Easy Pieces (OSTEP), Remzi H. Arpaci-Dusseau y Andrea C. Arpaci-Dusseau
- Texto original del Problema de los Filósofos Comensales, Hierarchical ordering of sequential processes — Edsger W. Dijkstra (1971)
- System Deadlocks — E. G. Coffman Jr. (1971)

---

### 🤖 Uso de la IA

El agente de IA Sonnet, de Claude, se utilizó para ayudar en la estructuración del proyecto (carpetas y subcarpetas, así como su nomenclatura correcta). Ayuda indicando qué pruebas unitarias se podrían hacer. Traducción de todas las variables, funciones y comentarios al inglés. Así como la traducción de este README.

---

<div align="center">

### ✨ Nota

*Este proyecto ha sido creado como parte del currículo de 42 por [gabde-so](https://profile-v3.intra.42.fr/users/gabde-so)*

![42](https://img.shields.io/badge/42-Codexion-000000?style=for-the-badge&logo=42&logoColor=white)

</div>
