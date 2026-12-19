# ThermoMonitor

**Monitor de sensores de temperatura** · UNISOM · Programação II · 2026

O ThermoMonitor é um programa em C que acompanha a temperatura de várias salas. Lê dados simulados de ficheiros CSV, compara cada medição com o limite da sala e regista os alarmes. Funciona no terminal, sem ligação a sensores físicos.

[Relatório académico (PDF)](docs/ThermoMonitor_Relatorio_Academico.pdf) · [Exemplo de saída (TXT)](docs/relatorio-exemplo.txt) · [Guia técnico](docs/guia-tecnico.md)

## O que revelam as leituras?

No Laboratório A, a média foi de **31 °C**, abaixo do limite de 35 °C. Às 12h, a temperatura atingiu **39 °C**. O programa detectou esse excesso porque verifica cada leitura antes de calcular a média.

![Medições das 08h, 10h e 12h em quatro salas. A Sala de Servidores excedeu o limite às 10h, com 43 °C, e o Laboratório A às 12h, com 39 °C.](docs/temperaturas.png)

## Funcionalidades

- Inserir, listar, pesquisar e remover sensores por identificador.
- Processar as leituras por ordem de chegada e consultar a matriz de 24 horas.
- Calcular a média, o mínimo e o máximo por sensor e ordenar as salas por média decrescente.
- Consultar ou retirar o alarme mais recente sem apagar o histórico em `alarmes.log`.
- Exportar as estatísticas para `relatorio.txt`.

## Como executar

Abre a pasta que contém [main.c](main.c), [sensores.csv](sensores.csv) e [leituras.csv](leituras.csv). Se descarregaste o ZIP, extrai-o primeiro. Para compilar, precisas do GCC com suporte a C11.

### Windows com VS Code e MinGW-w64

No terminal PowerShell do VS Code, executa o primeiro comando. Quando a compilação terminar, prime uma tecla para fechar o script e executa o segundo comando.

```powershell
.\compilar.bat
.\monitor.exe
```

### Linux com GCC e Make

```sh
make
./monitor
```

O [guia técnico](docs/guia-tecnico.md) inclui os comandos directos do GCC e a descrição de cada módulo.

## Demonstração

Escolhe cada opção no menu e prime Enter. Carrega os sensores antes das leituras.

| Opção | Acção | Resultado com os CSV incluídos |
|:---:|---|---|
| **1** | Carregar os sensores | 4 sensores aceites |
| **5** | Processar as leituras | 10 normais, 2 alarmes e 0 rejeições |
| **6** | Consultar as estatísticas | Média, mínimo e máximo de cada sala |
| **7** | Ver o último alarme | Laboratório A, 12h, 39 °C |
| **8** | Retirar esse alarme | O histórico continua em `alarmes.log` |
| **7** | Consultar novamente | Sala de Servidores, 10h, 43 °C |
| **11** | Gravar o relatório | O programa cria ou substitui `relatorio.txt` |
| **0** | Sair | O programa liberta a memória |

Cada execução da opção **5** volta a processar o ficheiro e acrescenta os alarmes ao histórico. Para reproduzir os resultados acima, usa essa opção uma vez.

## Testes

No Windows, executa `.\testar.bat` no PowerShell. No Linux, executa `make check`. Os [testes](testes.c) verificam a gestão de sensores, a fila, a pilha, as estatísticas e o tratamento de ficheiros.

Durante o teste de validação, é normal ver três leituras rejeitadas e um aviso de ficheiro inexistente. A última linha deve indicar `TODOS OS 5 GRUPOS DE TESTES PASSARAM.`

## Autores e instituição

**Responsável pelo repositório** — Consorte Jaime

| Identificação | Dados do trabalho |
|---|---|
| Autores | Larson Joao, Alexandre Lumbela e Consorte Jaime |
| Docente | Dr. Daniel Gimo |
| Universidade | Universidade Sociotécnica de Moçambique (UNISOM) |
| Faculdade | Faculdade de Ciências e Tecnologias |
| Curso | Engenharia Electrónica e Computação em Nuvens |
| Disciplina | Programação II · 1.º ano |
| Local e ano | Beira, Moçambique · 2026 |

O trabalho aplica fundamentos de Programação I, como funções, ciclos, condições e vectores. Em Programação II, o grupo utilizou listas ligadas, uma fila circular, uma pilha, recursividade, pesquisa binária e ordenação.
