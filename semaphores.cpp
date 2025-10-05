#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <unistd.h>
#include <chrono>
#include <fstream>
#include <mutex>
#include <condition_variable>
#include <deque>

// --- Variáveis Globais ---
std::deque<int> buffer;
int buffer_size;

// Primitivas C++
std::mutex mtx;
std::condition_variable cv_producer;
std::condition_variable cv_consumer;

int total_numbers_to_produce;
bool production_finished = false;
bool logging_enabled = true;
std::ofstream log_file;

// --- Lógica do Programa ---
bool isPrime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return false;
    }
    return true;
}

void producer(int id, int items_to_produce_by_this_thread, unsigned int seed) {
    std::mt19937 gen{seed};
    std::uniform_int_distribution<> dist{1, 10000000};

    for (int i = 0; i < items_to_produce_by_this_thread; i++) {
        int random_number = dist(gen);
        
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_producer.wait(lock, []{ return buffer.size() < buffer_size; });
            buffer.push_back(random_number);
            if (logging_enabled) {
                log_file << buffer.size() << std::endl;
            }
        }
        cv_consumer.notify_one();
    }
}

void consumer(int id) {
    while (true) {
        int number_to_process = -1;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv_consumer.wait(lock, []{ return !buffer.empty() || production_finished; });

            if (buffer.empty() && production_finished) {
                break;
            }

            number_to_process = buffer.front();
            buffer.pop_front();
            if (logging_enabled) {
                log_file << buffer.size() << std::endl;
            }
        }
        
        cv_producer.notify_one();
        isPrime(number_to_process);
    }
}

// --- Main ---
int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cerr << "Uso: " << argv[0] << " <tamanho_buffer> <numeros_a_produzir> <num_produtores> <num_consumidores> [nolog]" << std::endl;
        return 1;
    }
    
    buffer_size = std::stoi(argv[1]);
    total_numbers_to_produce = std::stoi(argv[2]);
    int num_producers = std::stoi(argv[3]);
    int num_consumers = std::stoi(argv[4]);

    if (argc > 5 && std::string(argv[5]) == "nolog") {
        logging_enabled = false;
    }

    if (logging_enabled) {
        log_file.open("occupancy_log.txt");
    }

    std::vector<std::thread> producers;
    std::vector<std::thread> consumers;
    std::random_device rd;

    auto start_time = std::chrono::high_resolution_clock::now();

    int base_load = total_numbers_to_produce / num_producers;
    int remainder = total_numbers_to_produce % num_producers;

    for (int i = 0; i < num_producers; ++i) {
        int load = base_load + (i < remainder ? 1 : 0);
        producers.emplace_back(producer, i + 1, load, rd());
    }

    for (int i = 0; i < num_consumers; ++i) {
        consumers.emplace_back(consumer, i + 1);
    }
    
    for (auto& t : producers) {
        t.join();
    }

    {
        std::unique_lock<std::mutex> lock(mtx);
        production_finished = true;
    }
    cv_consumer.notify_all();

    for (auto& t : consumers) {
        t.join();
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << "Tempo de execução: " << elapsed.count() << " segundos" << std::endl;

    if (logging_enabled) {
        log_file.close();
    }
    
    return 0;
}