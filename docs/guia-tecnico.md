# Guia técnico do ThermoMonitor

[Voltar ao projecto](../README.md) · [Relatório académico](ThermoMonitor_Relatorio_Academico.pdf) · [Saída da demonstração](relatorio-exemplo.txt)

## Compilar directamente com GCC

Executa os comandos na pasta do projecto. O programa principal e os testes têm funções `main` independentes. Se usares `gcc *.c`, o compilador vai tentar ligar os dois pontos de entrada no mesmo executável.

### Programa principal no Windows

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic main.c sensores.c fila.c pilha.c estatisticas.c algoritmos.c ficheiros.c -o monitor.exe -lm
.\monitor.exe
```

### Testes no Windows

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic testes.c sensores.c fila.c pilha.c estatisticas.c algoritmos.c ficheiros.c -o testes.exe -lm
.\testes.exe
```

No Linux, usa `make` para compilar, `./monitor` para executar e `make check` para testar. O comando `make clean` remove os executáveis e conserva os dados.

Os testes usam `assert`. Mantém essas verificações activas ao compilar, sem a opção `-DNDEBUG`. Os testes dependem dos CSV originais. Se quiseres experimentar outros valores, trabalha numa cópia da pasta.

## Dados de entrada

[**sensores.csv**](../sensores.csv) define o identificador, o nome e o limite em graus Celsius. Cada ID deve ser um inteiro positivo e único. Um nome pode ocupar entre 1 e 63 bytes e deve excluir o separador `;`.

```csv
id;nome;limite
1;Laboratorio A;35
```

[**leituras.csv**](../leituras.csv) associa um sensor registado a uma hora inteira de 0 a 23 e a uma temperatura em graus Celsius.

```csv
id;hora;valor
1;8;24
1;10;30
1;12;39
```

Os cabeçalhos são opcionais. Usa o ponto como separador decimal. O programa rejeita linhas com campos inválidos, horas fora do intervalo, sensores desconhecidos ou valores não finitos.

## Como o sistema processa os dados

1. A lista ligada guarda até 100 sensores. Um vector de ponteiros ordenado por ID permite encontrar cada sensor por pesquisa binária. Inserir ou remover um sensor afecta a sessão actual e mantém o CSV original.
2. A fila circular tem oito posições. Quando enche, o programa processa a leitura mais antiga para abrir espaço à seguinte. Assim, consegue receber as 12 leituras do exemplo pela ordem de chegada.
3. Cada sensor ocupa uma linha da matriz, com uma coluna por hora. Para a mesma sala e hora, a leitura mais recente substitui a anterior. A matriz `presente` distingue uma medição de 0 °C de uma hora sem dados, representada por `--`.
4. O programa cria um alarme quando a temperatura ultrapassa o limite. Uma leitura de exactamente 35 °C num sensor com limite de 35 °C fica dentro do intervalo. Cada excesso fica na pilha e é acrescentado a `alarmes.log`. Se a escrita falhar, o alarme continua na pilha e o programa comunica o erro.
5. As estatísticas consideram apenas as horas com dados. A função recursiva calcula o máximo. O Bubble Sort ordena as médias por ordem decrescente num vector separado, desempata por ID crescente e coloca no fim os sensores sem leituras.

Quando se remove um sensor, a linha da matriz fica livre para reutilização. Cada alarme conserva uma cópia da identificação e do limite que vigorava quando a leitura chegou.

## Verificar a demonstração

Após as opções **1** e **5**, consulta as estatísticas com **6**. As temperaturas da tabela estão em graus Celsius.

| ID | Sala | Horas com dados | Média | Mínimo | Máximo | Limite |
|---:|---|---:|---:|---:|---:|---:|
| 1 | Laboratório A | 3 | 31,00 | 24 | 39 | 35 |
| 2 | Sala de Servidores | 3 | 36,67 | 32 | 43 | 40 |
| 3 | Laboratório B | 3 | 25,33 | 22 | 28 | 30 |
| 4 | Sala de Equipamentos | 3 | 38,00 | 36 | 40 | 45 |

A opção **10** apresenta os IDs na ordem **4, 2, 1, 3**. A opção **12** mostra as posições das 24 horas. Para verificar a gestão de sensores, usa **2** para inserir um sensor temporário com ID 5 e limite de 50 °C, **4** para listar, **9** para pesquisar e **3** para remover o ID 5.

A primeira importação acrescenta estas linhas a `alarmes.log`, na ordem de chegada. Cada linha contém o ID, o nome, a hora, a temperatura e o limite.

```text
2;Sala de Servidores;10;43.00;40.00
1;Laboratorio A;12;39.00;35.00
```

A opção **7** mostra primeiro o alarme do Laboratório A porque foi o último a entrar na pilha. A opção **8** retira-o da pilha. O ficheiro de histórico conserva as duas linhas.

## Organização do código

| Ficheiro | Função |
|---|---|
| [main.c](../main.c) | Menu interactivo, leitura das opções e encerramento |
| [sensores.c](../sensores.c) e [sensores.h](../sensores.h) | Lista ligada, índice ordenado, pesquisa binária e memória |
| [fila.c](../fila.c) e [fila.h](../fila.h) | Fila circular de leituras (FIFO) |
| [pilha.c](../pilha.c) e [pilha.h](../pilha.h) | Consulta e remoção de alarmes (LIFO) |
| [estatisticas.c](../estatisticas.c) e [estatisticas.h](../estatisticas.h) | Matriz, média, mínimo e máximo recursivo |
| [algoritmos.c](../algoritmos.c) e [algoritmos.h](../algoritmos.h) | Ordenação por média |
| [ficheiros.c](../ficheiros.c) e [ficheiros.h](../ficheiros.h) | Validação dos CSV, processamento das leituras, histórico e relatório |
| [testes.c](../testes.c) | Cinco grupos de testes com `assert` |
| [compilar.bat](../compilar.bat), [testar.bat](../testar.bat) e [Makefile](../Makefile) | Compilação e execução dos testes |

## Complexidade temporal

A tabela considera o número de sensores activos (n), as horas por sensor (h = 24), o número de leituras (r), os alarmes na pilha (a) e a capacidade de sensores (m = 100). Os tempos de leitura e escrita no disco dependem do ambiente.

| Operação | Custo no pior caso |
|---|---|
| Inserir sensor | O(n + m + h) |
| Remover sensor | O(n + h) |
| Listar sensores | O(n) |
| Pesquisar no índice por ID | O(log n) |
| Inserir ou retirar um elemento da fila ou da pilha | O(1) |
| Consultar o topo da pilha | O(1) |
| Guardar uma leitura com pesquisa | O(log n) |
| Calcular as estatísticas de um sensor | O(h) |
| Obter o máximo por recursividade | O(h) em tempo e em espaço de chamadas |
| Ordenar por média | O(nh + n²) |
| Mostrar a matriz ou produzir o relatório | O(nh) |
| Importar as leituras | O(r log n) |
| Libertar a memória e reiniciar o sistema | O(n + a + mh) |
