#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>   // For sleep() function

// Function to generate simulated temperature and humidity
float generateTemperature() {
    return (rand() % 4000) / 100.0;  // Random temperature between 0.00 and 40.00 °C
}

float generateHumidity() {
    return (rand() % 10000) / 100.0; // Random humidity between 0.00 and 100.00 %
}

// Function to get current timestamp
void getTimestamp(char *buffer, int length) {
    time_t now;
    struct tm *timeinfo;
    time(&now);
    timeinfo = localtime(&now);
    strftime(buffer, length, "%Y-%m-%d %H:%M:%S", timeinfo);
}

int main() {
    FILE *file;
    char timestamp[30];
    float temperature, humidity;
    int i;

    // Open file for writing (append mode)
    file = fopen("data_log.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    printf("Real-Time Data Logger Started...\n");
    printf("---------------------------------\n");
    srand(time(0));  // Seed random number generator

    // Simulate logging for 10 samples (you can increase it)
    for (i = 1; i <= 10; i++) {
        temperature = generateTemperature();
        humidity = generateHumidity();
        getTimestamp(timestamp, sizeof(timestamp));

        // Display data on terminal
        printf("[%s] Temperature: %.2f °C | Humidity: %.2f %%\n", timestamp, temperature, humidity);

        // Save data to file
        fprintf(file, "[%s] Temperature: %.2f °C | Humidity: %.2f %%\n", timestamp, temperature, humidity);
        fflush(file); // Ensure data is written immediately

        sleep(2); // Delay to simulate real-time logging (2 seconds)
    }

    fclose(file);
    printf("\nData logging complete. Check 'data_log.txt' file for saved data.\n");

    return 0;
}