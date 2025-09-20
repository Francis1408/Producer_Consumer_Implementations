# Soluções para o Produtor Consumidor
Francisco Abreu Gonçalves

Pedro Veloso Inácio de Oliveira

## Definição
O problema do produtor-consumidor é um desafio clássico de sincronização em sistemas operacionais e programação multithreaded, onde um processo **(produtor)** gera dados para um buffer de tamanho fixo, e outro processo **(consumidor)** consome esses dados desse buffer.

Nesse repositório, apresentamos algumas soluções que resolvem esse problema.

### 1. PIPES

Conceitualmente, um **pipe** é uma conexão entre dois processos, de forma que a saída padrão de um processo se torna a entrada padrão do outro. No sistema operacional UNIX, pipes são úteis para a comunicação entre processos relacionados (comunicação entre processos).

![Fork](images/pipe.png)

```cpp
int pipefds[2]

pipefds[0] = Extremidade de leitura

pipefds[1] = Extremidade de escrita

```
Quando usamos **fork()** em qualquer processo, descritores de arquivos permanecem abertos tanto para os processos filhos, quanto para o processo pai. Se chamarmos o método fork após criar um pipe, então o pai e o filho podem se comunicar via pipe. 

![Fork](images/fork.jpg)

[Nesse código](https://github.com/Francis1408/Producer_Consumer_Implementations/Pipes.cpp), na parte do **Produtor**, o código realiza N iterações (N passado como argumento na linha de comando), as quais geram um número aleatório no limite [1, 100] e somam-o à varáivel total_sum.Essa varáivel é escrita em formato de string em uma ponta do Pipe ao final de cada iteração, para ser consumida pelo processo filho logo em seguida

```cpp
std::string str_int = std::to_string(total_sum);

// Escreve número no PIPE
write(pipefds[1], str_int.c_str(), str_int.size() + 1);
```
Ao final do loop, chamamos o método close() para fechar a porta de escrita e retornar EOF para o Consumidor, fazendo com que ele encerre seu processo. Ademais, ainda nessa parte, realizamos um escrita final do valor 0 no pipe, para informar ao Consumidor que a produção terminou.
```cpp
// Envia o valor 0 para o consumidor encerrar
std::string str_int = std::to_string(0);
write(pipefds[1], str_int.c_str(), str_int.size() + 1);

close(pipefds[1]); // Fecha a ponta de escrita do PIPE
wait(NULL); // Espera o processo filho terminar
```
Na parte do **Consumidor**, o código realiza leituras infinitas na extremidade do pipe dentro de um loop while, até que não se tenha mais nada para ler (EOF) ou o Produtor escreva o valor 0 nele.
Dentro do laço, o Consumidor pega a string passada e transfoma-a novamente em um inteiro, para avaliar, por meio da função isPrime(), se esse valor é um número primo.

```cpp
// Transforma o valor novamente para int e avalia se ele é primo
int num_int = std::stoi(s);


if (num_int == 0) break; // Protocolo de fim


std::cout << "====================================\n";
std::cout << "[CONSUMIDOR] Recebeu: " << num_int << "\n";

// Verifica se o numero passado é primo
if(isPrime(num_int))
    std::cout << "[CONSUMIDOR] Esse número é PRIMO!\n";
else
    std::cout << "[CONSUMIDOR] Esse número NÃO é PRIMO!\n" ;

std::cout << "====================================\n";
```

