//
// Created by leand on 09/12/2026.
//
/**
 *@file utils.c
 **/
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


void cleanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF){}
}

void readString(const char *prompt, char *buffer, int maxLen) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, maxLen, stdin) != '\0') {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[ len - 1 ] == '\n') {
                buffer[len - 1] = '\0';
            } else {
                cleanBuffer();
            }
        }
        printf(MENSAGEM_ERRO);
    }
}

int readInt(const char *prompt, int minValue, int maxValue) {
    int val;
    do{
        printf("%s", prompt);
        if (scanf("%d", &val)) {
            cleanBuffer();
        }
        if (val >= minValue && val <= maxValue) {
            return val;
        }


        printf(MENSAGEM_ERRO "somente entre (%d a %d)", minValue, maxValue);
    }   while (val < minValue && val > maxValue);
}

float readFloat(const char *prompt, float minValue, float maxValue) {
    float val;
    do{
        printf("%s", prompt);
        if (scanf("%f", &val) == 1) {
            cleanBuffer();
        }
        if (val >= minValue && val <= maxValue) {
            return val;
        }

        printf(MENSAGEM_ERRO "somente entre (%.2f a %.2f)", minValue, maxValue);

    }while (val < minValue && val > maxValue);
}



Date readDate( const char *prompt) {
    Date d;
    int isValid = 1;


    do{
        printf("%s, dd/mm/yy", prompt);
        if (scanf("%d/%d/%d", &d.day, &d.month, &d.year) == 3) {
            if (d.day < 1 || d.day > 31) {
                printf("Dia invalido");
                isValid = 0;
            } else if (d.month < 1 || d.month > 12) {
                printf("Mes invalido");
                isValid = 0;
            } else if (d.year < 1700 || d.year > 2100 ) {
                printf("Ano invalido");
                isValid = 0;
            }
        }
    } while (isValid == 0);

    return d;
}
