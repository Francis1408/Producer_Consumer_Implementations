#!/bin/bash

# Script para automatizar a execução dos experimentos do Produtor-Consumidor

# --- Configuração ---
TOTAL_NUMBERS=100000
LOGGING_RUN_NUMBERS=1000
RUNS_PER_SCENARIO=10
RESULTS_FILE="results.csv"
LOGS_DIR="logs"

# --- Definição dos Cenários ---
N_values=(1 10 100 1000)
Np_values=(1 1 1 1 2 4 8)
Nc_values=(1 2 4 8 1 1 1)

# --- Início do Script ---
echo "Iniciando a execução dos experimentos..."

# 1. Compila o código C++
echo "Compilando o código C++ (semaphores.cpp)..."
g++ -std=c++11 -o semaphores semaphores.cpp -lpthread
if [ $? -ne 0 ]; then
    echo "Erro na compilação. Abortando."
    exit 1
fi
echo "Compilação bem-sucedida."

# 2. Prepara o ambiente
rm -f $RESULTS_FILE # Limpa resultados antigos
mkdir -p "$LOGS_DIR"
rm -f ${LOGS_DIR}/* # Limpa logs antigos
echo "buffer_size,num_producers,num_consumers,avg_execution_time_sec" > "$RESULTS_FILE"

# 3. Executa os experimentos
for N in "${N_values[@]}"; do
    for i in "${!Np_values[@]}"; do
        Np=${Np_values[$i]}
        Nc=${Nc_values[$i]}

        echo "-----------------------------------------------------"
        echo "Executando cenário: N=$N, Np=$Np, Nc=$Nc"
        echo "-----------------------------------------------------"

        # --- Fase 1: Captura do Log de Ocupação ---
        echo "  Fase 1: Gerando log de ocupação (com $LOGGING_RUN_NUMBERS itens)..."
        ./semaphores "$N" "$LOGGING_RUN_NUMBERS" "$Np" "$Nc" > /dev/null
        
        log_filename="${LOGS_DIR}/occupancy_log_N${N}_Np${Np}_Nc${Nc}.txt"
        mv occupancy_log.txt "$log_filename"
        echo "  Log salvo em: $log_filename"

        # --- Fase 2: Média de Tempo de Execução ---
        echo "  Fase 2: Calculando média de tempo de execução ($RUNS_PER_SCENARIO execuções, $TOTAL_NUMBERS itens)..."
        total_time=0

        for j in $(seq 1 $RUNS_PER_SCENARIO); do
            execution_time=$(./semaphores "$N" "$TOTAL_NUMBERS" "$Np" "$Nc" nolog | grep -oE '[0-9]+\.[0-9]+')
            
            total_time=$(echo "$total_time + $execution_time" | bc)
            echo "    Execução $j: $execution_time s"
        done

        avg_time=$(echo "scale=6; $total_time / $RUNS_PER_SCENARIO" | bc)
        echo "  Média de tempo: $avg_time s"

        echo "$N,$Np,$Nc,$avg_time" >> "$RESULTS_FILE"
        echo "  Resultado salvo em $RESULTS_FILE"

    done
done

echo "-----------------------------------------------------"
echo "Todos os experimentos foram concluídos com sucesso!"
echo "-----------------------------------------------------"
