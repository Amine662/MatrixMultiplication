#!/usr/bin/env python3
"""
Plot speedup and efficiency graphs for matrix multiplication benchmarks
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import sys
import os

def load_data(filename='benchmark_results.csv'):
    """Load benchmark results from CSV file"""
    if not os.path.exists(filename):
        print(f"Error: {filename} not found. Please run benchmarks first.")
        sys.exit(1)
    
    df = pd.read_csv(filename)
    return df

def plot_speedup_vs_threads(df, output_dir='plots'):
    """Plot speedup vs number of threads for different matrix sizes"""
    os.makedirs(output_dir, exist_ok=True)
    
    sizes = sorted(df['size'].unique())
    schedules = {0: 'static', 1: 'dynamic'}
    
    # Plot for each matrix size
    for size in sizes:
        fig, axes = plt.subplots(1, 2, figsize=(14, 6))
        
        for schedule_type in [0, 1]:
            schedule_name = schedules[schedule_type]
            ax = axes[schedule_type]
            
            # Filter data for this size and schedule
            data = df[(df['size'] == size) & (df['schedule'] == schedule_type)]
            
            if schedule_type == 0:
                # Static scheduling - one line
                static_data = data[data['chunk_size'] == 1]
                if not static_data.empty:
                    threads = static_data['threads'].values
                    speedup = static_data['speedup'].values
                    ax.plot(threads, speedup, 'o-', linewidth=2, markersize=8, 
                           label=f'Static', color='blue')
            else:
                # Dynamic scheduling - multiple lines for different chunk sizes
                chunks = sorted(data['chunk_size'].unique())
                colors = plt.cm.viridis(np.linspace(0, 1, len(chunks)))
                
                for chunk, color in zip(chunks, colors):
                    chunk_data = data[data['chunk_size'] == chunk]
                    if not chunk_data.empty:
                        threads = chunk_data['threads'].values
                        speedup = chunk_data['speedup'].values
                        ax.plot(threads, speedup, 'o-', linewidth=2, markersize=6,
                               label=f'Chunk={chunk}', color=color)
            
            # Ideal speedup line
            threads_range = np.array([1, 2, 4, 8, 12, 16])
            ideal_speedup = threads_range
            ax.plot(threads_range, ideal_speedup, '--', color='red', 
                   linewidth=1.5, alpha=0.7, label='Ideal')
            
            ax.set_xlabel('Number of Threads', fontsize=12)
            ax.set_ylabel('Speedup', fontsize=12)
            ax.set_title(f'{schedule_name.capitalize()} Scheduling - {size}x{size} Matrix', 
                        fontsize=13, fontweight='bold')
            ax.grid(True, alpha=0.3)
            ax.legend(loc='best')
            ax.set_xlim(left=0)
            ax.set_ylim(bottom=0)
        
        plt.tight_layout()
        filename = f'{output_dir}/speedup_{size}x{size}.png'
        plt.savefig(filename, dpi=300, bbox_inches='tight')
        print(f"Saved: {filename}")
        plt.close()

def plot_efficiency_vs_threads(df, output_dir='plots'):
    """Plot efficiency vs number of threads for different matrix sizes"""
    os.makedirs(output_dir, exist_ok=True)
    
    sizes = sorted(df['size'].unique())
    schedules = {0: 'static', 1: 'dynamic'}
    
    for size in sizes:
        fig, axes = plt.subplots(1, 2, figsize=(14, 6))
        
        for schedule_type in [0, 1]:
            schedule_name = schedules[schedule_type]
            ax = axes[schedule_type]
            
            data = df[(df['size'] == size) & (df['schedule'] == schedule_type)]
            
            if schedule_type == 0:
                static_data = data[data['chunk_size'] == 1]
                if not static_data.empty:
                    threads = static_data['threads'].values
                    efficiency = static_data['efficiency'].values
                    ax.plot(threads, efficiency, 'o-', linewidth=2, markersize=8,
                           label=f'Static', color='blue')
            else:
                chunks = sorted(data['chunk_size'].unique())
                colors = plt.cm.viridis(np.linspace(0, 1, len(chunks)))
                
                for chunk, color in zip(chunks, colors):
                    chunk_data = data[data['chunk_size'] == chunk]
                    if not chunk_data.empty:
                        threads = chunk_data['threads'].values
                        efficiency = chunk_data['efficiency'].values
                        ax.plot(threads, efficiency, 'o-', linewidth=2, markersize=6,
                               label=f'Chunk={chunk}', color=color)
            
            # Ideal efficiency line (100%)
            threads_range = np.array([1, 2, 4, 8, 12, 16])
            ideal_efficiency = np.ones_like(threads_range)
            ax.axhline(y=1.0, color='red', linestyle='--', linewidth=1.5, 
                      alpha=0.7, label='Ideal (100%)')
            
            ax.set_xlabel('Number of Threads', fontsize=12)
            ax.set_ylabel('Efficiency', fontsize=12)
            ax.set_title(f'{schedule_name.capitalize()} Scheduling - {size}x{size} Matrix',
                        fontsize=13, fontweight='bold')
            ax.grid(True, alpha=0.3)
            ax.legend(loc='best')
            ax.set_xlim(left=0)
            ax.set_ylim([0, 1.2])
        
        plt.tight_layout()
        filename = f'{output_dir}/efficiency_{size}x{size}.png'
        plt.savefig(filename, dpi=300, bbox_inches='tight')
        print(f"Saved: {filename}")
        plt.close()

def plot_comparison_all_sizes(df, output_dir='plots'):
    """Plot comparison of all matrix sizes on one graph"""
    os.makedirs(output_dir, exist_ok=True)
    
    sizes = sorted(df['size'].unique())
    schedules = {0: 'static', 1: 'dynamic'}
    
    for schedule_type in [0, 1]:
        schedule_name = schedules[schedule_type]
        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 6))
        
        colors = plt.cm.tab10(np.linspace(0, 1, len(sizes)))
        
        for size, color in zip(sizes, colors):
            data = df[(df['size'] == size) & (df['schedule'] == schedule_type)]
            
            if schedule_type == 0:
                data = data[data['chunk_size'] == 1]
            else:
                # Use best chunk size for each thread count
                data = data.groupby('threads').apply(
                    lambda x: x.loc[x['speedup'].idxmax()]
                ).reset_index(drop=True)
            
            if not data.empty:
                threads = data['threads'].values
                speedup = data['speedup'].values
                efficiency = data['efficiency'].values
                
                ax1.plot(threads, speedup, 'o-', linewidth=2, markersize=6,
                        label=f'{size}x{size}', color=color)
                ax2.plot(threads, efficiency, 'o-', linewidth=2, markersize=6,
                        label=f'{size}x{size}', color=color)
        
        # Ideal lines
        threads_range = np.array([1, 2, 4, 8, 12, 16])
        ax1.plot(threads_range, threads_range, '--', color='red', 
                linewidth=1.5, alpha=0.7, label='Ideal')
        ax2.axhline(y=1.0, color='red', linestyle='--', linewidth=1.5,
                   alpha=0.7, label='Ideal (100%)')
        
        ax1.set_xlabel('Number of Threads', fontsize=12)
        ax1.set_ylabel('Speedup', fontsize=12)
        ax1.set_title(f'Speedup - {schedule_name.capitalize()} Scheduling', 
                     fontsize=13, fontweight='bold')
        ax1.grid(True, alpha=0.3)
        ax1.legend(loc='best')
        ax1.set_xlim(left=0)
        ax1.set_ylim(bottom=0)
        
        ax2.set_xlabel('Number of Threads', fontsize=12)
        ax2.set_ylabel('Efficiency', fontsize=12)
        ax2.set_title(f'Efficiency - {schedule_name.capitalize()} Scheduling',
                     fontsize=13, fontweight='bold')
        ax2.grid(True, alpha=0.3)
        ax2.legend(loc='best')
        ax2.set_xlim(left=0)
        ax2.set_ylim([0, 1.2])
        
        plt.tight_layout()
        filename = f'{output_dir}/comparison_{schedule_name}.png'
        plt.savefig(filename, dpi=300, bbox_inches='tight')
        print(f"Saved: {filename}")
        plt.close()

def generate_summary_report(df, output_file='analysis_report.txt'):
    """Generate a text report with analysis"""
    with open(output_file, 'w') as f:
        f.write("=" * 80 + "\n")
        f.write("MATRIX MULTIPLICATION PARALLELIZATION ANALYSIS REPORT\n")
        f.write("=" * 80 + "\n\n")
        
        sizes = sorted(df['size'].unique())
        
        for size in sizes:
            f.write(f"\n{'='*80}\n")
            f.write(f"MATRIX SIZE: {size}x{size}\n")
            f.write(f"{'='*80}\n\n")
            
            # Sequential time
            seq_data = df[(df['size'] == size) & (df['threads'] == 1)]
            if not seq_data.empty:
                seq_time = seq_data.iloc[0]['seq_time']
                f.write(f"Sequential Time (1 thread): {seq_time:.3f} ms\n\n")
            
            # Static scheduling results
            f.write("STATIC SCHEDULING:\n")
            f.write("-" * 80 + "\n")
            static_data = df[(df['size'] == size) & (df['schedule'] == 0) & 
                            (df['chunk_size'] == 1)]
            if not static_data.empty:
                f.write(f"{'Threads':<10} {'Time (ms)':<15} {'Speedup':<12} {'Efficiency':<12}\n")
                f.write("-" * 80 + "\n")
                for _, row in static_data.iterrows():
                    f.write(f"{row['threads']:<10} {row['parallel_time']:<15.3f} "
                           f"{row['speedup']:<12.3f} {row['efficiency']:<12.3f}\n")
            
            # Dynamic scheduling results (best chunk size for each thread count)
            f.write("\nDYNAMIC SCHEDULING (Best Chunk Size):\n")
            f.write("-" * 80 + "\n")
            dynamic_data = df[(df['size'] == size) & (df['schedule'] == 1)]
            if not dynamic_data.empty:
                best_dynamic = dynamic_data.loc[dynamic_data.groupby('threads')['speedup'].idxmax()]
                f.write(f"{'Threads':<10} {'Chunk':<10} {'Time (ms)':<15} "
                       f"{'Speedup':<12} {'Efficiency':<12}\n")
                f.write("-" * 80 + "\n")
                for _, row in best_dynamic.iterrows():
                    f.write(f"{row['threads']:<10} {row['chunk_size']:<10} "
                           f"{row['parallel_time']:<15.3f} {row['speedup']:<12.3f} "
                           f"{row['efficiency']:<12.3f}\n")
        
        f.write("\n" + "=" * 80 + "\n")
        f.write("SCALING BEHAVIOR ANALYSIS\n")
        f.write("=" * 80 + "\n\n")
        f.write("""
Key Observations:

1. Speedup generally increases with the number of threads, but may plateau or decrease
   beyond a certain point due to:
   - Overhead from thread creation and synchronization
   - Memory bandwidth limitations
   - Cache contention
   - Load imbalance (especially with static scheduling)

2. Larger matrices typically show better scaling because:
   - More computation per thread reduces relative overhead
   - Better cache utilization
   - More work to distribute

3. Static vs Dynamic Scheduling:
   - Static: Lower overhead, but may have load imbalance
   - Dynamic: Higher overhead, but better load balancing, especially with smaller chunks

4. Chunk Size (Dynamic Scheduling):
   - Smaller chunks: Better load balancing, but higher synchronization overhead
   - Larger chunks: Lower overhead, but potential load imbalance
   - Optimal chunk size depends on matrix size and number of threads

5. Efficiency typically decreases as thread count increases due to:
   - Amdahl's Law: Sequential portions limit speedup
   - Overhead from parallelization
   - Resource contention

Expected Behavior:
- Speedup should be sub-linear (less than ideal)
- Efficiency should decrease with more threads
- Larger matrices should show better scaling
- Dynamic scheduling with appropriate chunk size may outperform static for some cases
""")
    
    print(f"Summary report saved to: {output_file}")

def main():
    print("Loading benchmark results...")
    df = load_data()
    
    print(f"Loaded {len(df)} benchmark results")
    print(f"Matrix sizes: {sorted(df['size'].unique())}")
    print(f"Thread counts: {sorted(df['threads'].unique())}")
    
    print("\nGenerating plots...")
    plot_speedup_vs_threads(df)
    plot_efficiency_vs_threads(df)
    plot_comparison_all_sizes(df)
    
    print("\nGenerating analysis report...")
    generate_summary_report(df)
    
    print("\nAll plots and reports generated successfully!")
    print("Check the 'plots' directory for visualization files.")

if __name__ == '__main__':
    main()

