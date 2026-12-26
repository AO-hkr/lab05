#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    uint8_t sensor_id : 8;//sensor_id 0->255, 2^8, 8bit->256
    int8_t temperature : 8; //-128->127, 2^8, 8bit->128 1 for neg
    uint8_t humidity : 7; //0->100(%), 2^7, 7bit->128
    _Bool battery_low : 1; //batter_low 0||1, 1 bit-> 0, 1 
    uint8_t error_code : 3;//error_code 0->7, 2^3, 8bit.
    uint16_t timestamp_seconds : 12;//timestamp_seconds 0->4095, 2^14
}  __attribute__((packed)) SensorRecord;

static struct timespec sensor_start_time;

void sensor_init(void) {
    clock_gettime(CLOCK_MONOTONIC, &sensor_start_time);
}

uint16_t get_timestamp_seconds(void)
{
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &now);

    int64_t elapsed = now.tv_sec - sensor_start_time.tv_sec;

    if (now.tv_nsec < sensor_start_time.tv_nsec)
        elapsed--;

    // Saturate at maximum 12-bit value
    if (elapsed > 4095)
        elapsed = 4095;

    return (uint16_t)elapsed;
}

void delay(int number_of_seconds)
{
    // Storing start time
    clock_t start_time = clock();

    // Looping till required time is not achieved
    while (clock() - start_time < number_of_seconds * CLOCKS_PER_SEC);
}

SensorRecord record[5] = {0};

void save_records(const char *filename)
{
    FILE *file = fopen(filename, "wb");

    if (file == NULL)
    {
        perror("Error opening file");
        return;
    }

    size_t written = fwrite(record,
    sizeof(SensorRecord),
    5,
    file);

    if (written != 5)
    {
        perror("Error writing records");
    }

    fclose(file);
}

int main() {
    
    sensor_init();

    srand(time(NULL));
    while(1) {
        delay(3);
        for (int i = 0; i < 5; i++)
        {            
            record[i].temperature = rand() % 256 - 128;
            record[i].humidity = rand() % 101;
            record[i].battery_low = rand() % 2;
            record[i].error_code = rand() % 8;
            record[i].timestamp_seconds = get_timestamp_seconds();
        }

        printf("Temperature: %d\n", record[0].temperature);
        printf("Humidity: %d\n", record[0].humidity);
        printf("Battery low: %d\n", record[0].battery_low);
        printf("Error code: %d\n", record[0].error_code);
        printf("Timestamp: %d\n\n", record[0].timestamp_seconds);
        
        save_records("test.bin");
                
        // randomize val for each sensor, keep id
        //save to binary file
    }

}