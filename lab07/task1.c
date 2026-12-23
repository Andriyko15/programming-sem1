#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t id;
    float altitude;
    float speed;
    char model[24];
    uint8_t battery;
} DroneController;

int main(void) {
    printf("Rozmir struktury DroneController: %zu bajtiv\n\n", sizeof(DroneController));

    DroneController fleet[] = {
        {101, 120.5f, 18.2f, "DJI Mavic 3", 85},
        {102,  85.0f, 24.7f, "FPV Interceptor 7", 14},
        {103, 210.0f, 31.5f, "Shark-Mini", 62},
        {104,  45.2f, 15.0f, "Autel EVO II", 19},
        {105, 150.8f, 28.4f, "FPV Kamikaze 10", 11},
        {106, 300.0f, 22.1f, "Leleka-100", 94}
    };

    size_t count = sizeof(fleet) / sizeof(fleet[0]);

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        perror("Pomylka vidkryttya fajlu dlya zapysu");
        return 1;
    }

    size_t written = fwrite(fleet, sizeof(DroneController), count, file);
    if (written != count) {
        fprintf(stderr, "Pomylka zapysu: zapysano %zu z %zu elementiv.\n", written, count);
        fclose(file);
        return 1;
    }

    printf("Uspishno zapysano %zu zapysiv u database.bin (%zu bajtiv).\n",
           written, written * sizeof(DroneController));

    fclose(file);
    return 0;
}