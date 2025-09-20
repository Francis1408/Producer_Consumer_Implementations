#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <string>
#include <random>

// Função para verificar se o número é primo
bool isPrime(int num) {

    if (num <= 1) return false;

    // Verifica se algum valor menor que num é divisor
    for (int i = 2; i * i <= num; i++) {

        if (num % i == 0) 
            return false;
    }
    return true;

}


int main (int argc, char* argv[]) {

    int pid, pipefds[2], status;
    char buffer[20]; // Buffer que armazenará a string do número
    int total_sum = 1;
    

    status = pipe(pipefds);

    if (status == -1) {

        perror("Erro ao criar o PIPE");
        exit(1);
    }

    // Criação do processo filho
    // A partir daqui, o processo filho (CONSUMIDOR) e o processo pai (PRODUTOR)
    // podem se comunicar por meio do PIPE
    pid = fork();

    if (pid == -1) {
        perror("Erro ao criar o fork do processo");
        exit(2);
    }
    // Processo filho (CONSUMIDOR)
    if (pid == 0) {

        close(pipefds[1]); // Fecha a ponta de escrita do PIPE
        // Enquanto tiver informações chegando na ponta do PIPE, realiza a leitura
        while (read(pipefds[0], buffer, sizeof(buffer)) > 0) {
            
            // Converte o array de char para string
            std::string s(buffer);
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

        }
        
        std::cout << "[CONSUMIDOR] Encerrou o processo!" << "\n";
        close(pipefds[0]);  // Fecha a ponta de leitura do PIPE
    }
    // Processo pai (PRODUTOR)
    else {

        // Verifica se o numero de iterações foi passado
        if (argc < 2) {
            std::cerr << "Uso: " << argv[0] << " <numero_de_iteracoes>\n";
            exit(1);
        }       

        // Recebe o número de iterações como argumento e transfoma-o em inteiro
        // Transforma o valor novamente para int e avalia se ele é primo
        int iter = std::stoi(argv[1]);

        // Gera uma seed para o generator
        std::random_device seed;
        std::mt19937 gen{seed()};
        std::uniform_int_distribution<> dist{1, 100};

        close(pipefds[0]); // Fecha a ponta de leitura do PIPE
        int value;

        for(int i = 0; i < iter; i++) {

            int rand_num = dist(gen);
            total_sum += rand_num;

            std::cout << "[PRODUTOR] O número gerado foi: " << rand_num << "\n";
            std::cout << "[PRODUTOR] O número enviado foi: " << total_sum << "\n" << std::flush;

            // Converte o valor em string para ser enviado para o PIPE
            std::string str_int = std::to_string(total_sum);

            // Escreve número no PIPE
            write(pipefds[1], str_int.c_str(), str_int.size() + 1);

            // Pausa de 0.5 segundos para o consumidor acompanhar o produtor
            usleep(500000);
        }
        std::cout << "[PRODUTOR] Encerrou o processo!" << "\n";

        // Envia o valor 0 para o consumidor encerrar
        std::string str_int = std::to_string(0);
        write(pipefds[1], str_int.c_str(), str_int.size() + 1);

        close(pipefds[1]); // Fecha a ponta de escrita do PIPE
        wait(NULL); // Espera o processo filho terminar
    }
        
    return 0;

}
