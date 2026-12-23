#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    uint32_t id;
    float altitude;
    float speed;
    char model[24];
    uint8_t battery;
} DroneController;

int main(void) {
    FILE *file = fopen("database.bin", "rb+");
    if (file == NULL) {
        perror("Pomylka vidkryttya fajlu v rezhymi rb+");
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
    printf("Vsogo zapysiv u bazi: %zu (indeksy 0..%zu)\n", count, count - 1);

    size_t idx;
    printf("Vvedit indeks zapysu dlya zminy: ");
    if (scanf("%zu", &idx) != 1 || idx >= count) {
        fprintf(stderr, "Pomylka: nekorektnyj indeks.\n");
        fclose(file);
        return 1;
    }

    long offset = (long)(idx * sizeof(DroneController));
    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Pomylka pozycionuvannya fseek");
        fclose(file);
        return 1;
    }

    DroneController rec;
    if (fread(&rec, sizeof(DroneController), 1, file) != 1) {
        perror("Pomylka chytannya zapysu");
        fclose(file);
        return 1;
    }

    printf("\nPotochni dani zapysu #%zu (zmishennya %ld bajtiv):\n", idx, offset);
    printf("ID: %u | Model: %s | Vysota: %.1f | Shvydkist: %.1f | Batareya: %u%%\n\n",
           rec.id, rec.model, rec.altitude, rec.speed, rec.battery);

    printf("Vvedit novyj ID: ");
    scanf("%u", &rec.id);

    printf("Vvedit novu model: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    if (fgets(rec.model, sizeof(rec.model), stdin) != NULL) {
        rec.model[strcspn(rec.model, "\n")] = '\0';
    }

    printf("Vvedit novu vysotu: ");
    scanf("%f", &rec.altitude);

    printf("Vvedit novu shvydkist: ");
    scanf("%f", &rec.speed);

    unsigned int bat_temp;
    printf("Vvedit novyj zaryad batarei (0-100): ");
    scanf("%u", &bat_temp);
    if (bat_temp > 100) bat_temp = 100;
    rec.battery = (uint8_t)bat_temp;

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("Pomylka povtornogo fseek");
        fclose(file);
        return 1;
    }

    if (fwrite(&rec, sizeof(DroneController), 1, file) != 1) {
        perror("Pomylka zapysu onovlenoi struktury");
        fclose(file);
        return 1;
    }

    printf("\nZapys #%zu uspishno onovleno bezposeredno na dysku!\n", idx);
    fclose(file);
    return 0;
}