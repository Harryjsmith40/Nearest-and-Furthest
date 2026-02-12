#include <iostream>
#include <omp.h>
#include <random>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>

using std::vector, std::pair;

// Generates a filled vector of random numbers between 0.0 and 1.0
pair<vector<float>, vector<float>> generateRandomCoordinates(size_t size)
{
    std::mt19937 rng;
    std::uniform_real_distribution<float> udist(0.0, 1.0);

    // Defines x and y vectors of specified size
    std::vector<float> xCoordinates(size);
    std::vector<float> yCoordinates(size);

    // Seed the RNG
    std::random_device rd; // Create random device instance
    rng.seed(rd());

    // Populates the vector
    for (size_t i = 0; i < size; ++i)
    {
        xCoordinates[i] = udist(rng);
        yCoordinates[i] = udist(rng);
    }
    return {xCoordinates, yCoordinates};
}

// Opens, Reads, and Saves CSV file to vector
pair<vector<float>, vector<float>> parseCoordinatesFromCSV(const std::string& filename)
{
    // Opens CSV file 
    std::ifstream file(filename);

    // Check if the file is opened correctly
    if (!file.is_open())
    {
        throw std::runtime_error("Error opening file: " + filename);
    }

    std::string line;
    vector<float> xCoordinates;
    vector<float> yCoordinates;

    // Read the file line by line
    while (std::getline(file, line)) 
    {
        std::stringstream ss(line);
        std::string value;

        // Read the first column (A)
        std::getline(ss, value, ',');  // Comma is the delimiter for CSV
        xCoordinates.push_back(std::stof(value)); // Converts string to float

        // Read the second column (B)
        std::getline(ss, value, ',');
        yCoordinates.push_back(std::stof(value)); // Converts string to float
    }
    file.close();

    return {xCoordinates, yCoordinates};
}

std::string getFileNameFromUser()
{
    // Defines the filename
    std::string filename;
    std::cout << "Enter the CSV filename (include the full path if needed): ";
    std::cin.ignore(); // Clear any leftover input from previous cin
    std::getline(std::cin, filename); // Read the entire line, including spaces
    return filename;
}

// Outputs first few coordinates and total number of coordinates for verification
void verifyCoordinates(const vector<float>& coordinates, const std::string& label)
{
    std::cout << "Size of Coordinates: " << coordinates.size() << std::endl;
    
    std::cout << "First few " << label << ":" << std::endl;
    for (size_t i = 0; i < 5 && i < coordinates.size(); ++i)
    {
        std::cout << coordinates[i] << " " << std::endl;
    }
}

// Function to calculate Euclidean distance
float calculateStandardDistance(float x1, float y1, float x2, float y2)
{
    return std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// Function to calculate Wraparound distance
float calculateWraparoundDistance(float x1, float y1, float x2, float y2)
{
    // Calculate minimal distances in x and y directions
    float dx = std::min(std::abs(x2 - x1), 1.0f - std::abs(x2 - x1));
    float dy = std::min(std::abs(y2 - y1), 1.0f - std::abs(y2 - y1));

    // Return Euclidean distance
    return std::sqrt(dx * dx + dy * dy);
}

// Function to compute nearest and furthest distances for all objects
double computeDistances(
    const vector<float>& xCoordinates,
    const vector<float>& yCoordinates,
    const std::string& nearestFile,
    const std::string& furthestFile,
    bool useWraparound)
{
    size_t size = xCoordinates.size();
    vector<float> nearestDistances(size, std::numeric_limits<float>::max());
    vector<float> furthestDistances(size, std::numeric_limits<float>::lowest());

    double startTime = omp_get_wtime();
    for (size_t i = 0; i < size; ++i)
    {
        for (size_t j = 0; j < size; ++j)
        {
            if (i == j) continue; // Skip self-distance

            float distance = useWraparound
                ? calculateWraparoundDistance(
                      xCoordinates[i], yCoordinates[i],
                      xCoordinates[j], yCoordinates[j])
                : calculateStandardDistance(
                      xCoordinates[i], yCoordinates[i],
                      xCoordinates[j], yCoordinates[j]);

            if (distance < nearestDistances[i])
                nearestDistances[i] = distance;

            if (distance > furthestDistances[i])
                furthestDistances[i] = distance;
        }
    }
    double totalTime = omp_get_wtime() - startTime;

     // Calculate and display average distances
    float sumNearest = 0.0f;
    float sumFurthest = 0.0f;

    for (size_t i = 0; i < size; ++i) {
        sumNearest += nearestDistances[i];
        sumFurthest += furthestDistances[i];
    }

    float averageNearest = sumNearest / static_cast<float>(size);
    float averageFurthest = sumFurthest / static_cast<float>(size);

    std::cout << "Average nearest distance: " << averageNearest << std::endl;
    std::cout << "Average furthest distance: " << averageFurthest << std::endl;

    // Write results to files
    std::ofstream nearestOut(nearestFile);
    for (float dist : nearestDistances)
        nearestOut << dist << "\n";
    nearestOut.close();

    std::ofstream furthestOut(furthestFile);
    for (float dist : furthestDistances)
        furthestOut << dist << "\n";
    furthestOut.close();

    return totalTime;
}

// Function to compute nearest and furthest distances for all objects using parallel computing
double computeDistancesParallel(
    const vector<float>& xCoordinates,
    const vector<float>& yCoordinates,
    const std::string& nearestFile,
    const std::string& furthestFile,
    bool useWraparound)
{
    size_t size = xCoordinates.size();
    vector<float> nearestDistances(size, std::numeric_limits<float>::max());
    vector<float> furthestDistances(size, std::numeric_limits<float>::lowest());

    double startTime = omp_get_wtime();
    omp_set_num_threads(8);
    #pragma omp parallel for schedule(dynamic)
    for (size_t i = 0; i < size; ++i)
    {
        #pragma omp parallel for schedule(dynamic)
        for (size_t j = 0; j < size; ++j)
        {
            if (i == j) continue; // Skip self-distance

            float distance = useWraparound
                ? calculateWraparoundDistance(
                      xCoordinates[i], yCoordinates[i],
                      xCoordinates[j], yCoordinates[j])
                : calculateStandardDistance(
                      xCoordinates[i], yCoordinates[i],
                      xCoordinates[j], yCoordinates[j]);
            #pragma omp critial
            if (distance < nearestDistances[i])
                nearestDistances[i] = std::sqrt(distance);

            if (distance > furthestDistances[i])
                furthestDistances[i] = std::sqrt(distance);
        }
    }
    double totalTime = omp_get_wtime() - startTime;

    // Calculate and display average distances
    float sumNearest = 0.0f;
    float sumFurthest = 0.0f;

    for (size_t i = 0; i < size; ++i) {
        sumNearest += nearestDistances[i];
        sumFurthest += furthestDistances[i];
    }

    float averageNearest = sumNearest / static_cast<float>(size);
    float averageFurthest = sumFurthest / static_cast<float>(size);

    std::cout << "Average nearest distance: " << averageNearest << std::endl;
    std::cout << "Average furthest distance: " << averageFurthest << std::endl;

    // Write results to files
    std::ofstream nearestOut(nearestFile);
    for (float dist : nearestDistances)
        nearestOut << dist << "\n";
    nearestOut.close();

    std::ofstream furthestOut(furthestFile);
    for (float dist : furthestDistances)
        furthestOut << dist << "\n";
    furthestOut.close();

    return totalTime;
}

// Function to compute nearest and furthest distances for all objects using divide and conquer parallel computing
double computeDistancesDNC(
    const vector<double>& xCoordinates,
    const vector<double>& yCoordinates,
    const std::string& nearestFile,
    const std::string& furthestFile,
    bool useWraparound)
{
    size_t size = xCoordinates.size();
    vector<double> nearestDistances(size, std::numeric_limits<double>::max());
    vector<double> furthestDistances(size, std::numeric_limits<double>::lowest());

    double startTime = omp_get_wtime();
    omp_set_num_threads(6);
    #pragma omp parallel for schedule(static)
    for (size_t i = 0; i < size; ++i) {
        float nearest = std::numeric_limits<float>::max();
        float furthest = std::numeric_limits<float>::lowest();

        for (size_t j = 0; j < size; ++j) {
            if (i == j) continue; // Skip self-distance

            float distance = useWraparound
                ? calculateWraparoundDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j])
                : calculateStandardDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j]);

            if (distance < nearest)
                nearest = distance;

            if (distance > furthest)
                furthest = distance;
        }

        nearestDistances[i] = nearest;
        furthestDistances[i] = furthest;
    }

    double totalTime = omp_get_wtime() - startTime;

    // Calculate and display average distances
    double sumNearest = 0.0f;
    double sumFurthest = 0.0f;

    for (size_t i = 0; i < size; ++i) {
        sumNearest += nearestDistances[i];
        sumFurthest += furthestDistances[i];
    }

    double averageNearest = sumNearest / static_cast<double>(size);
    double averageFurthest = sumFurthest / static_cast<double>(size);

    std::cout << "Average nearest distance: " << averageNearest << std::endl;
    std::cout << "Average furthest distance: " << averageFurthest << std::endl;

    // Write results to files
    std::ofstream nearestOut(nearestFile);
    for (double dist : nearestDistances)
        nearestOut << dist << "\n";
    nearestOut.close();

    std::ofstream furthestOut(furthestFile);
    for (double dist : furthestDistances)
        furthestOut << dist << "\n";
    furthestOut.close();

    return totalTime;
}

// Function to compute nearest and furthest distances for all objects using SIMD parallel computing
double computeDistances(
    const vector<float>& xCoordinates,
    const vector<float>& yCoordinates,
    const std::string& nearestFile,
    const std::string& furthestFile,
    bool useWraparound)
{
    size_t size = xCoordinates.size();
    vector<float> nearestDistances(size, std::numeric_limits<float>::max());
    vector<float> furthestDistances(size, std::numeric_limits<float>::lowest());

    double startTime = omp_get_wtime();
    omp_set_num_threads(8);
    #pragma omp parallel for schedule(static)
    for (size_t i = 0; i < size; ++i) {
        float nearest = std::numeric_limits<float>::max();
        float furthest = std::numeric_limits<float>::lowest();

        #pragma omp simd reduction(min : nearest) reduction(max : furthest)
        for (size_t j = 0; j < size; ++j) {
            if (i == j) continue;

            float distance = useWraparound
                ? calculateWraparoundDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j])
                : calculateStandardDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j]);

            nearest = std::min(nearest, distance);
            furthest = std::max(furthest, distance);
        }

        nearestDistances[i] = nearest;
        furthestDistances[i] = furthest;
    }

    double totalTime = omp_get_wtime() - startTime;

    // Calculate and display average distances
    float sumNearest = 0.0f;
    float sumFurthest = 0.0f;

    for (size_t i = 0; i < size; ++i) {
        sumNearest += nearestDistances[i];
        sumFurthest += furthestDistances[i];
    }

    float averageNearest = sumNearest / static_cast<float>(size);
    float averageFurthest = sumFurthest / static_cast<float>(size);

    std::cout << "Average nearest distance: " << averageNearest << std::endl;
    std::cout << "Average furthest distance: " << averageFurthest << std::endl;

    // Write results to files
    std::ofstream nearestOut(nearestFile);
    for (float dist : nearestDistances)
        nearestOut << dist << "\n";
    nearestOut.close();

    std::ofstream furthestOut(furthestFile);
    for (float dist : furthestDistances)
        furthestOut << dist << "\n";
    furthestOut.close();

    return totalTime;
}

// Function to compute nearest and furthest distances for all objects using divide and conquer parallel computing
double computeDistances(
    const vector<float>& xCoordinates,
    const vector<float>& yCoordinates,
    const std::string& nearestFile,
    const std::string& furthestFile,
    bool useWraparound)
{
    size_t size = xCoordinates.size();
    vector<float> nearestDistances(size, std::numeric_limits<float>::max());
    vector<float> furthestDistances(size, std::numeric_limits<float>::lowest());

    double startTime = omp_get_wtime();
    omp_set_num_threads(8);
    #pragma omp parallel for schedule(static)
    for (size_t i = 0; i < size - 1; ++i) {
        for (size_t j = i + 1; j < size; ++j) {
            float distance = useWraparound
                ? calculateWraparoundDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j])
                : calculateStandardDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j]);

            #pragma omp critical
            {
                if (distance < nearestDistances[i])
                    nearestDistances[i] = distance;

                if (distance > furthestDistances[i])
                    furthestDistances[i] = distance;

                if (distance < nearestDistances[j])
                    nearestDistances[j] = distance;

                if (distance > furthestDistances[j])
                    furthestDistances[j] = distance;
            }
        }
    }


    double totalTime = omp_get_wtime() - startTime;

    // Calculate and display average distances
    float sumNearest = 0.0f;
    float sumFurthest = 0.0f;

    for (size_t i = 0; i < size; ++i) {
        sumNearest += nearestDistances[i];
        sumFurthest += furthestDistances[i];
    }

    float averageNearest = sumNearest / static_cast<float>(size);
    float averageFurthest = sumFurthest / static_cast<float>(size);

    std::cout << "Average nearest distance: " << averageNearest << std::endl;
    std::cout << "Average furthest distance: " << averageFurthest << std::endl;

    // Write results to files
    std::ofstream nearestOut(nearestFile);
    for (float dist : nearestDistances)
        nearestOut << dist << "\n";
    nearestOut.close();

    std::ofstream furthestOut(furthestFile);
    for (float dist : furthestDistances)
        furthestOut << dist << "\n";
    furthestOut.close();

    return totalTime;
}

// Function to compute nearest and furthest distances for all objects using custom parallel computing techniques
double computeDistances(
    const vector<float>& xCoordinates,
    const vector<float>& yCoordinates,
    const std::string& nearestFile,
    const std::string& furthestFile,
    bool useWraparound)
{
    size_t size = xCoordinates.size();
    vector<float> nearestDistances(size, std::numeric_limits<float>::max());
    vector<float> furthestDistances(size, std::numeric_limits<float>::lowest());

    double startTime = omp_get_wtime();
    omp_set_num_threads(6);
    #pragma omp parallel
    {
        vector<float> localNearest(size, std::numeric_limits<float>::max());
        vector<float> localFurthest(size, std::numeric_limits<float>::lowest());

        #pragma omp for nowait
        for (size_t i = 0; i < size; ++i) {
            for (size_t j = 0; j < size; ++j) {
                if (i == j) continue;

                float distance = useWraparound
                    ? calculateWraparoundDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j])
                    : calculateStandardDistance(xCoordinates[i], yCoordinates[i], xCoordinates[j], yCoordinates[j]);

                if (distance < localNearest[i])
                    localNearest[i] = distance;

                if (distance > localFurthest[i])
                    localFurthest[i] = distance;
            }
        }

        #pragma omp critical
        {
            for (size_t i = 0; i < size; ++i) {
                nearestDistances[i] = std::min(nearestDistances[i], localNearest[i]);
                furthestDistances[i] = std::max(furthestDistances[i], localFurthest[i]);
            }
        }
    }



    double totalTime = omp_get_wtime() - startTime;

    // Calculate and display average distances
    float sumNearest = 0.0f;
    float sumFurthest = 0.0f;

    for (size_t i = 0; i < size; ++i) {
        sumNearest += nearestDistances[i];
        sumFurthest += furthestDistances[i];
    }

    float averageNearest = sumNearest / static_cast<float>(size);
    float averageFurthest = sumFurthest / static_cast<float>(size);

    std::cout << "Average nearest distance: " << averageNearest << std::endl;
    std::cout << "Average furthest distance: " << averageFurthest << std::endl;

    // Write results to files
    std::ofstream nearestOut(nearestFile);
    for (float dist : nearestDistances)
        nearestOut << dist << "\n";
    nearestOut.close();

    std::ofstream furthestOut(furthestFile);
    for (float dist : furthestDistances)
        furthestOut << dist << "\n";
    furthestOut.close();

    return totalTime;
}

int main()
{
    using std::cout, std::cin, std::endl, std::vector;
    double computeTotalTime;

    int option;
    cout << "Would you like to\n 1:Generate positions\n 2:Read from csv file?" << endl;
    cin >> option;

    vector<float> xCoordinates, yCoordinates;

    if (option == 1)
    {
        size_t size;
        cout << "Enter the number of objects: ";
        cin >> size;

        auto [xCoords, yCoords] = generateRandomCoordinates(size);
        xCoordinates = xCoords;
        yCoordinates = yCoords;
    }
    else if (option == 2)
    {
        try
        {
            std::string filename;
            std::cout << "Enter the CSV filename (include the full path if needed): ";
            std::cin.ignore(); // Clear any leftover input from previous cin
            std::getline(std::cin, filename); // Read the entire line, including spaces
            
            auto [xCoords, yCoords] = parseCoordinatesFromCSV(filename);
            xCoordinates = xCoords;
            yCoordinates = yCoords;
        }
        catch (const std::exception& e)
        {
            cout << e.what() << endl;
            return 1;
        }
    }
    else
    {
        cout << "Invalid Option" << endl;
        return 1;
    }

    bool useWraparound;
    cout << "Use wraparound geometry?\n 1:yes\n 0:no" << endl;
    cin >> useWraparound;

    try
    {
        computeTotalTime = computeDistances(
            xCoordinates, yCoordinates, 
            "nearest_distances.txt", "furthest_distances.txt", 
            useWraparound
        );
    }
    catch (const std::exception& e)
    {
        cout << "Error: " << e.what() << endl;
        return 1;
    }

    cout << "Time taken to compute distances: " << computeTotalTime << " seconds" << endl;

    return 0;
}