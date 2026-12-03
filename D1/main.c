
#include <stdio.h>

int main(void) {
    FILE *datei = fopen("data", "r");

    if (datei == NULL) {
        printf("Datei konnte nicht geöffnet werden.\n");
        return 1;
    }

    int haeufigkeit[1000] = {0};
    int zahl;

    // Zahlen aus der Datei lesen und zählen
    while (fscanf(datei, "%d", &zahl) == 1) {
        if (zahl >= 0 && zahl < 1000) {
            haeufigkeit[zahl]++;
        }
    }

    fclose(datei);

    int top[3] = {-1, -1, -1};

    // Drei häufigste Zahlen finden
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 1000; j++) {
            if (haeufigkeit[j] > 0 &&
                (top[i] == -1 ||
                    // für am meisten vorkommende >
                 haeufigkeit[j] < haeufigkeit[top[i]])) {
                top[i] = j;
            }
        }

        if (top[i] == -1) {
            printf("Zu wenige verschiedene Zahlen.\n");
            return 1;
        }

        // Bereits ausgewählte Zahl ausschließen
        haeufigkeit[top[i]] = 0;
    }

    long long produkt = 1;

    for (int i = 0; i < 3; i++) {
        printf("Zahl: %d\n", top[i]);
        produkt *= top[i];
    }

    printf("Produkt: %lld\n", produkt);

    return 0;
}
