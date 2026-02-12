import pandas as pd
import matplotlib.pyplot as plt

# Load the data
file_path = r"..\Data\6 LP vs 8 LP.xlsx"
excel_data = pd.ExcelFile(file_path)
sheet_data = excel_data.parse('Sheet1')

# Transpose the data for easier plotting
data_transposed = sheet_data.set_index('Logical Processors').T
data_transposed.columns = ['6 LP @ 4.9 GHz', '8 LP @ 1.8 GHz']

# Plot the data as a line chart
plt.figure(figsize=(14, 8))

# Plot each configuration as a line
plt.plot(data_transposed.index, data_transposed['6 LP @ 4.9 GHz'], marker='o', label='6 LP @ 4.9 GHz')
plt.plot(data_transposed.index, data_transposed['8 LP @ 1.8 GHz'], marker='o', label='8 LP @ 1.8 GHz')

# Add chart details
plt.title('Performance Comparison: 6 LP @ 4.9 GHz vs 8 LP @ 1.8 GHz')
plt.xlabel('Performance Metrics')
plt.ylabel('Values')
plt.xticks(rotation=45, ha='right')
plt.legend(title='Logical Processors')
plt.grid(axis='y', linestyle='--', alpha=0.7)
plt.tight_layout()
plt.show()
