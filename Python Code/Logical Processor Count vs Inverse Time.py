import pandas as pd
import matplotlib.pyplot as plt

# Load the data
file_path = r"..\Data\Logical Processors Count.xlsx"
excel_data = pd.ExcelFile(file_path)
sheet_data = excel_data.parse('Sheet1')

# Clean the data
cleaned_data = sheet_data.iloc[1:, 1:3]
cleaned_data.columns = ['Logical Processors', 'Time (s)']
cleaned_data = cleaned_data.dropna()

# Convert data types for plotting
cleaned_data['Logical Processors'] = cleaned_data['Logical Processors'].astype(int)
cleaned_data['Time (s)'] = cleaned_data['Time (s)'].astype(float)

# Add a new column for 1 / Time
cleaned_data['1/Time (1/s)'] = 1 / cleaned_data['Time (s)']

# Plot the data
plt.figure(figsize=(10, 6))
plt.plot(cleaned_data['Logical Processors'], cleaned_data['1/Time (1/s)'], marker='o', linestyle='-')
plt.title('1/Time vs Logical Processors')
plt.xlabel('Logical Processors')
plt.ylabel('1/Time (1/s)')
plt.grid(True)
plt.show()
