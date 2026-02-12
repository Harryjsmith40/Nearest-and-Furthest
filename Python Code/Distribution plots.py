import matplotlib.pyplot as plt

# Function to read distances from a text file
def read_distances(file_path):
    distances = []

    with open(file_path, 'r') as f:
        # Read the file line by line
        for line in f.readlines():
            # Skip empty lines
            if line.strip():
                # Convert each line to a float and add to the distances list
                distances.append(float(line.strip()))

    return distances

# Function to plot multiple graphs for different properties
def plot_multiple_graphs(nearest_distances, furthest_distances):
    # Create a 2x2 grid for subplots (2 rows, 2 columns)
    fig, axs = plt.subplots(2, 2, figsize=(12, 10))
    
    # Plot nearest and furthest distances on a line plot (top left)
    axs[0, 0].plot(nearest_distances, label='Nearest Distances', color='blue', marker='o', linestyle='-', markersize=4)
    axs[0, 0].plot(furthest_distances, label='Furthest Distances', color='red', marker='x', linestyle='-', markersize=4)
    axs[0, 0].set_title('Nearest and Furthest Distances Comparison')
    axs[0, 0].set_xlabel('Object Index')
    axs[0, 0].set_ylabel('Distance')
    axs[0, 0].grid(True, which='both', linestyle='--', linewidth=0.5)
    axs[0, 0].legend(loc='upper right')

    # Plot histogram of nearest distances (top right)
    axs[0, 1].hist(nearest_distances, bins=20, color='blue', alpha=0.7)
    axs[0, 1].set_title('Distribution of Nearest Distances')
    axs[0, 1].set_xlabel('Distance')
    axs[0, 1].set_ylabel('Frequency')
    axs[0, 1].grid(True, linestyle='--', linewidth=0.5)

    # Plot histogram of furthest distances (bottom left)
    axs[1, 0].hist(furthest_distances, bins=20, color='red', alpha=0.7)
    axs[1, 0].set_title('Distribution of Furthest Distances')
    axs[1, 0].set_xlabel('Distance')
    axs[1, 0].set_ylabel('Frequency')
    axs[1, 0].grid(True, linestyle='--', linewidth=0.5)

    # Plot scatter plot (bottom right) of nearest vs furthest distances
    axs[1, 1].scatter(nearest_distances, furthest_distances, color='green', alpha=0.5)
    axs[1, 1].set_title('Nearest vs Furthest Distances')
    axs[1, 1].set_xlabel('Nearest Distance')
    axs[1, 1].set_ylabel('Furthest Distance')
    axs[1, 1].grid(True, linestyle='--', linewidth=0.5)

    # Adjust the layout to make room for the labels
    plt.tight_layout()

    # Show the plots
    plt.show()

# Main function to read the files and plot the data
def main():
    # Path to the nearest and furthest distances files
    nearest_file = r"..\C++ Code\nearest_distances.txt"
    furthest_file = r"..\C++ Code\furthest_distances.txt"

    # Read the data from the text files
    nearest_distances = read_distances(nearest_file)
    furthest_distances = read_distances(furthest_file)

    # Plot the data with multiple graphs
    plot_multiple_graphs(nearest_distances, furthest_distances)

if __name__ == "__main__":
    main()
