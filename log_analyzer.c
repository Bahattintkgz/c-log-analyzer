#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 2048

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Kullanim: %s <log_dosyasi> [aranacak_kelime]\n", argv[0]);
        return 1;
    }

    const char *log_path = argv[1];
    const char *keyword = (argc == 3) ? argv[2] : NULL;

    FILE *fp = fopen(log_path, "r");
    if (!fp) {
        perror("Log dosyasi acilamadi");
        return 1;
    }

    char line[MAX_LINE];
    unsigned long total_lines = 0;
    unsigned long info_count = 0;
    unsigned long warn_count = 0;
    unsigned long err_count = 0;
    unsigned long crit_count = 0;
    unsigned long match_count = 0;

    if (keyword) {
        printf("--- '%s' Icin Eslesen Satirlar ---\n", keyword);
    }

    while (fgets(line, sizeof(line), fp)) {
        total_lines++;

        if (strstr(line, "INFO"))     info_count++;
        if (strstr(line, "WARNING") || strstr(line, "WARN")) warn_count++;
        if (strstr(line, "ERROR"))    err_count++;
        if (strstr(line, "CRITICAL") || strstr(line, "FATAL")) crit_count++;

        if (keyword && strstr(line, keyword)) {
            match_count++;
            printf("[Satir %lu] %s", total_lines, line);
            // Satir sonunda yeni satir karakteri yoksa ekle
            if (line[strlen(line) - 1] != '\n') {
                printf("\n");
            }
        }
    }

    fclose(fp);

    printf("\n========== LOG ANALIZ RAPORU ==========\n");
    printf("Dosya        : %s\n", log_path);
    printf("Toplam Satir : %lu\n", total_lines);
    printf("---------------------------------------\n");
    printf("INFO         : %lu\n", info_count);
    printf("WARNING      : %lu\n", warn_count);
    printf("ERROR        : %lu\n", err_count);
    printf("CRITICAL     : %lu\n", crit_count);
    if (keyword) {
        printf("---------------------------------------\n");
        printf("'%s' Eslesme : %lu\n", keyword, match_count);
    }
    printf("=======================================\n");

    return 0;
}
