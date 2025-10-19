import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# 读取数据
df = pd.read_csv('results.csv')

# 1. 时间对比图
plt.figure(figsize=(12, 8))
algorithms = df['algorithm'].unique()
optimizations = df['optimization'].unique()
markers = ['o', 's', '^', 'D', '*']
linestyles = ['-', '--', '-.', ':']

for i, alg in enumerate(algorithms):
    for j, opt in enumerate(optimizations):
        data = df[(df['algorithm'] == alg) & (df['optimization'] == opt)]
        plt.plot(data['size'], data['time'], 
                 marker=markers[i%len(markers)], 
                 linestyle=linestyles[j%len(linestyles)],
                 label=f'{alg} ({opt})')

plt.title('Sorting Algorithm Time Comparison')
plt.xlabel('Data Size')
plt.ylabel('Time (seconds)')
plt.legend(bbox_to_anchor=(1.05, 1), loc='upper left')
plt.tight_layout()
plt.savefig('time_comparison.png')
plt.close()

# 2. 内存对比图
plt.figure(figsize=(12, 8))
for i, alg in enumerate(algorithms):
    for j, opt in enumerate(optimizations):
        data = df[(df['algorithm'] == alg) & (df['optimization'] == opt)]
        plt.plot(data['size'], data['memory'], 
                 marker=markers[i%len(markers)], 
                 linestyle=linestyles[j%len(linestyles)],
                 label=f'{alg} ({opt})')

plt.title('Sorting Algorithm Memory Usage')
plt.xlabel('Data Size')
plt.ylabel('Memory (bytes)')
plt.legend(bbox_to_anchor=(1.05, 1), loc='upper left')
plt.tight_layout()
plt.savefig('memory_comparison.png')
plt.close()

print("已生成时间和内存对比图（不依赖seaborn）")