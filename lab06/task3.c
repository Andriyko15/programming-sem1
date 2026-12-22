#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int n;

    printf("Vvedit kilkist sliv N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Pomylka: kilkist maie buty dodatnim chyslom.\n");
        return 1;
    }

    char **words = (char **)malloc((size_t)n * sizeof(char *));
    if (words == NULL) {
        printf("Krytychna pomylka: ne vystachaie pamiati RAM.\n");
        return 1;
    }

    char buffer[256];
    for (int i = 0; i < n; i++) {
        printf("Vvedit slovo %d: ", i + 1);
        if (scanf("%255s", buffer) != 1) {
            printf("Pomylka vvedennia.\n");
            for (int j = 0; j < i; j++) {
                free(words[j]);
                words[j] = NULL;
            }
            free(words);
            words = NULL;
            return 1;
        }

        size_t len = strlen(buffer);
        words[i] = (char *)malloc((len + 1) * sizeof(char));
        if (words[i] == NULL) {
            printf("Krytychna pomylka: ne vystachaie pamiati dlia slova.\n");
            for (int j = 0; j < i; j++) {
                free(words[j]);
                words[j] = NULL;
            }
            free(words);
            words = NULL;
            return 1;
        }

        strcpy(words[i], buffer);
    }

    printf("\nZberezheni slova:\n");
    for (int i = 0; i < n; i++) {
        printf("[%d]: %s (dovzhyna: %zu)\n", i + 1, words[i], strlen(words[i]));
    }

    for (int i = 0; i < n; i++) {
        free(words[i]);
        words[i] = NULL;
    }
    free(words);
    words = NULL;

    return 0;
}