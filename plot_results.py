
import pandas as pd
import matplotlib.pyplot as plt
import os
import sys

def plot_execution_times(output_dir):
    """Lê results.csv e gera os gráficos de tempo de execução."""
    print("Gerando gráficos de tempo de execução...")
    data = pd.read_csv('results.csv')

    # --- Gráfico 1: vs. Consumidores ---
    consumer_data = data[data['num_producers'] == 1]
    plt.style.use('seaborn-v0_8-whitegrid')
    fig, ax = plt.subplots(figsize=(10, 6))

    for buffer_size in sorted(consumer_data['buffer_size'].unique()):
        subset = consumer_data[consumer_data['buffer_size'] == buffer_size]
        ax.plot(subset['num_consumers'], subset['avg_execution_time_sec'], marker='o', linestyle='-', label=f'Buffer N={buffer_size}')

    ax.set_title('Tempo de Execução vs. Número de Consumidores (Produtores = 1)', fontsize=16)
    ax.set_xlabel('Número de Consumidores', fontsize=12)
    ax.set_ylabel('Tempo Médio de Execução (s)', fontsize=12)
    ax.legend(title='Tamanho do Buffer')
    ax.grid(True)

    consumer_chart_path = os.path.join(output_dir, 'execution_time_vs_consumers.png')
    plt.savefig(consumer_chart_path)
    print(f'Gráfico salvo em: {consumer_chart_path}')
    plt.close()

    # --- Gráfico 2: vs. Produtores ---
    producer_data = data[data['num_consumers'] == 1]
    fig, ax = plt.subplots(figsize=(10, 6))

    for buffer_size in sorted(producer_data['buffer_size'].unique()):
        subset = producer_data[producer_data['buffer_size'] == buffer_size]
        ax.plot(subset['num_producers'], subset['avg_execution_time_sec'], marker='o', linestyle='-', label=f'Buffer N={buffer_size}')

    ax.set_title('Tempo de Execução vs. Número de Produtores (Consumidores = 1)', fontsize=16)
    ax.set_xlabel('Número de Produtores', fontsize=12)
    ax.set_ylabel('Tempo Médio de Execução (s)', fontsize=12)
    ax.legend(title='Tamanho do Buffer')
    ax.grid(True)

    producer_chart_path = os.path.join(output_dir, 'execution_time_vs_producers.png')
    plt.savefig(producer_chart_path)
    print(f'Gráfico salvo em: {producer_chart_path}')
    plt.close()
    print("\nProcesso de geração de gráficos de tempo de execução concluído.")

def plot_occupancy_log(log_path, output_dir):
    """Lê um arquivo de log de ocupação e gera um gráfico."""
    print(f"Gerando gráfico de ocupação para: {log_path}")
    try:
        with open(log_path, 'r') as f:
            occupancy_data = [int(line.strip()) for line in f]
    except FileNotFoundError:
        print(f"Erro: Arquivo de log não encontrado em '{log_path}'")
        return
    except ValueError:
        print(f"Erro: O arquivo de log '{log_path}' contém dados inválidos.")
        return

    plt.style.use('seaborn-v0_8-whitegrid')
    fig, ax = plt.subplots(figsize=(12, 7))
    
    ax.plot(occupancy_data, linestyle='-', label='Ocupação do Buffer')

    basename = os.path.basename(log_path)
    title_name = basename.replace('occupancy_log_', '').replace('.txt', '')
    ax.set_title(f'Ocupação do Buffer ao Longo do Tempo ({title_name})', fontsize=16)
    ax.set_xlabel('Número do Evento (Produção/Consumo)', fontsize=12)
    ax.set_ylabel('Itens no Buffer', fontsize=12)
    ax.grid(True)

    output_filename = f'occupancy_chart_{title_name}.png'
    chart_path = os.path.join(output_dir, output_filename)
    plt.savefig(chart_path)
    print(f'Gráfico salvo em: {chart_path}')
    plt.close()

def plot_all_occupancy_logs():
    """Encontra todos os logs de ocupação e gera um gráfico para cada um."""
    print("\nIniciando geração de todos os gráficos de ocupação...")
    logs_dir = 'logs'
    output_subdir = os.path.join('charts', 'occupancy')

    if not os.path.exists(logs_dir):
        print(f"Erro: Diretório de logs '{logs_dir}' não encontrado.")
        return

    if not os.path.exists(output_subdir):
        os.makedirs(output_subdir)

    log_files = [f for f in os.listdir(logs_dir) if f.startswith('occupancy_log_') and f.endswith('.txt')]

    if not log_files:
        print("Nenhum arquivo de log de ocupação encontrado.")
        return

    for log_file in log_files:
        plot_occupancy_log(os.path.join(logs_dir, log_file), output_subdir)
    
    print("\nProcesso de geração de gráficos de ocupação concluído.")

# --- Lógica Principal ---
if __name__ == "__main__":
    base_output_dir = 'charts'
    if not os.path.exists(base_output_dir):
        os.makedirs(base_output_dir)

    if len(sys.argv) > 1:
        if sys.argv[1] == 'occupancy':
            plot_all_occupancy_logs()
        else:
            # Assume que o argumento é um único arquivo de log
            plot_occupancy_log(sys.argv[1], base_output_dir)
    else:
        plot_execution_times(base_output_dir)
