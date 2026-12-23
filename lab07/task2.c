#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint32_t id;
    float altitude;
    float speed;
    char model[24];
    uint8_t battery;
} DroneController;

int main(void) {
    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        perror("Pomylka vidkryttya fajlu dlya chytannya");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    if (file_size <= 0 || file_size % sizeof(DroneController) != 0) {
        fprintf(stderr, "Nekorektnyj rozmir fajlu database.bin\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(DroneController);

    DroneController *fleet = (DroneController *)malloc(count * sizeof(DroneController));
    if (fleet == NULL) {
        perror("Pomylka vydilennya pamyati");
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t read_count = fread(fleet, sizeof(DroneController), count, file);
    if (read_count != count) {
        fprintf(stderr, "Pomylka chytannya: prochytano %zu z %zu elementiv.\n", read_count, count);
        free(fleet);
        fleet = NULL;
        fclose(file);
        return 1;
    }

    printf("Vsogo zapysiv u bazi: %zu\n\n", count);
    printf("+------+--------------------+----------+----------+---------+\n");
    printf("|  ID  | Model              | Vysota   | Shvydk.  | Bat. %%  |\n");
    printf("+------+--------------------+----------+----------+---------+\n");
    for (size_t i = 0; i < count; i++) {
        printf("| %4u | %-18s | %8.1f | %8.1f | %7u |\n",
               fleet[i].id, fleet[i].model, fleet[i].altitude,
               fleet[i].speed, fleet[i].battery);
    }
    printf("+------+--------------------+----------+----------+---------+\n\n");

    printf("BPLA iz zaryadom batarei < 20%%:\n");
    printf("+------+--------------------+----------+----------+---------+\n");
    printf("|  ID  | Model              | Vysota   | Shvydk.  | Bat. %%  |\n");
    printf("+------+--------------------+----------+----------+---------+\n");
    int found = 0;
    for (size_t i = 0; i < count; i++) {
        if (fleet[i].battery < 20) {
            printf("| %4u | %-18s | %8.1f | %8.1f | %7u |\n",
                   fleet[i].id, fleet[i].model, fleet[i].altitude,
                   fleet[i].speed, fleet[i].battery);
            found = 1;
        }
    }
    if (!found) {
        printf("| Zapysiv ne znajdeno                                       |\n");
    }
    printf("+------+--------------------+----------+----------+---------+\n\n");

    size_t max_idx = 0;
    for (size_t i = 1; i < count; i++) {
        if (fleet[i].speed > fleet[max_idx].speed) {
            max_idx = i;
        }
    }

    printf("Bort iz maksymalnoyu shvydkistyu:\n");
    printf("ID: %u | Model: %s | Shvydkist: %.1f m/s | Batareya: %u%%\n",
           fleet[max_idx].id, fleet[max_idx].model,
           fleet[max_idx].speed, fleet[max_idx].battery);

    free(fleet);
    fleet = NULL;
    fclose(file);
    return 0;
}