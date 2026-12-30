#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void collect_sensor_records(void);
void sensor_init(void);

typedef struct {
    uint8_t sensor_id : 8;//sensor_id 0->255, 2^8, 8bit->256
    int8_t temperature : 8; //-128->127, 2^8, 8bit->128 1 for neg
    uint8_t humidity : 7; //0->100(%), 2^7, 7bit->128
    _Bool battery_low : 1; //batter_low 0||1, 1 bit-> 0, 1 
    uint8_t error_code : 3;//error_code 0->7, 2^3, 8bit.
    uint16_t timestamp_seconds : 12;//timestamp_seconds 0->4095, 2^14
}  __attribute__((packed)) SensorRecord;

// static SensorRecord sensor_record[5] = {
//     {   
//         .sensor_id = 1,
//         .temperature = 35,
//         .humidity = 0,
//         .battery_low = 0,
//         .error_code = 0,
//         .timestamp_seconds = 0
//     },
//     {   
//         .sensor_id = 2,
//         .temperature = 60,
//         .humidity = 0,
//         .battery_low = 0,
//         .error_code = 0,
//         .timestamp_seconds = 0
//     },
//     {   
//         .sensor_id = 3,
//         .temperature = -2,
//         .humidity = 0,
//         .battery_low = 0,
//         .error_code = 0,
//         .timestamp_seconds = 0
//     },
//     {   
//         .sensor_id = 4,
//         .temperature = 25,
//         .humidity = 0,
//         .battery_low = 0,
//         .error_code = 0,
//         .timestamp_seconds = 0
//     },
//     {   
//         .sensor_id = 5,
//         .temperature = 120,
//         .humidity = 0,
//         .battery_low = 1,
//         .error_code = 0,
//         .timestamp_seconds = 0
//     }

// };

SensorRecord *open_file(const char *filename)
{
    FILE *file = fopen(filename, "rb");

    if (file == NULL)
    {
        perror("Error opening file");
        return NULL;
    }

    SensorRecord *records = malloc(5 * sizeof(SensorRecord));

    if (records == NULL)
    {
        fclose(file);
        return NULL;
    }

    size_t count = fread(records, sizeof(SensorRecord), 5, file);

    fclose(file);

    if (count != 5)
    {
        fprintf(stderr, "Error: Expected 5 records, read %zu\n", count);
        free(records);
        return NULL;
    }

    return records;
}

void read_records(const char *filename)
{
    SensorRecord *temp = open_file(filename);

    if (temp == NULL)
        return;

    for (int i = 0; i < 5; i++)
    {
        printf("Sensor ID: %u\n", temp[i].sensor_id);
        printf("Temperature: %d\n", temp[i].temperature);
        printf("Humidity: %u\n", temp[i].humidity);
        printf("Battery low: %d\n", temp[i].battery_low);
        printf("Error code: %u\n", temp[i].error_code);
        printf("Timestamp: %u\n\n", temp[i].timestamp_seconds);
    }

    free(temp);
}


void temp_warnings(const char *filename) {
    SensorRecord *temp = open_file(filename);
    
    if (temp == NULL) return;
    
    SensorRecord warning_sensor_temp = temp[0];
    SensorRecord warning_sensor_hum = temp[0];

    for (int i = 1; i < 5; i++)
    {
            
        if( temp[i].temperature > warning_sensor_temp.temperature) {
            warning_sensor_temp = temp[i];
        }

        if (temp[i].humidity > warning_sensor_hum.humidity)
        {
            warning_sensor_hum = temp[i];
        }
        
    }

    printf("Highest temperature\tSensor id\ttimestamp\n");
    printf("%d\t\t\t%d\t\t%u\n", warning_sensor_temp.temperature, warning_sensor_temp.sensor_id, warning_sensor_temp.timestamp_seconds);
    
    printf("Highest humidity\tSensor id\ttimestamp\n");
    printf("%d\t\t\t%d\t\t%u\n\n", warning_sensor_hum.humidity, warning_sensor_hum.sensor_id, warning_sensor_hum.timestamp_seconds);

    free(temp);
}

int main() {
    sensor_init();
    
    for (int clock = 0; clock < 1000; clock+=3)
    {
        collect_sensor_records();
        read_records("test.bin");

        temp_warnings("test.bin");
    }
    
}