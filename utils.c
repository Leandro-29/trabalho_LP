/**
 * @file utils.c
 * @brief Implementacao das funcoes de leitura, datas e logs.
 */

#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

/**
 * @brief Limpa o buffer do teclado ate encontrar '\n' ou EOF.
 */
void cleanBuffer(void) {
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

/**
 * @brief Preenche buf com a data e hora atual (DD-MM-YYYY  HH:MM:SS).
 * @param[out] buf String onde sera guardada a data/hora.
 * @param[in] size Tamanho da string buf.
 */
void getTimestamp(char *buf, int size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t != NULL) {
        strftime(buf, (size_t)size, "%d-%m-%Y  %H:%M:%S", t);
    } else {
        strcpy(buf, "00-00-0000  00:00:00");
    }
}

/**
 * @brief Devolve a data atual do computador.
 * @return Estrutura Date com dia, mes e ano atuais.
 */
Date getTodayDate(void) {
    Date d;
    d.day = 1;
    d.month = 1;
    d.year = 2026;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t != NULL) {
        d.day = t->tm_mday;
        d.month = t->tm_mon + 1;
        d.year = t->tm_year + 1900;
    }
    return d;
}

/**
 * @brief Escreve uma mensagem com data/hora no ficheiro logs.txt.
 * @param[in] msg Mensagem a registar.
 */
void writeLog(const char *msg) {
    char ts[32];
    getTimestamp(ts, 32);

    FILE *fp = fopen(LOG_FILE, "a");
    if (fp != NULL) {
        fprintf(fp, "%s  %s\n", ts, msg);
        fclose(fp);
    }
}

/**
 * @brief Mostra a data/hora e a acao no ecra e grava no log.
 * @param[in] acao Descricao da acao executada.
 */
void logAction(const char *acao) {
    char ts[32];
    getTimestamp(ts, 32);
    printf("%s  %s\n", ts, acao);
    writeLog(acao);
}

/**
 * @brief Le uma string obrigatoria (nao pode ficar vazia).
 */
void readString(const char *prompt, char *buffer, int maxLen) {
    int valido = 0;

    do {
        buffer[0] = '\0';
        printf("%s", prompt);

        if (fgets(buffer, maxLen, stdin) != NULL) {
            int len = (int)strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
            } else {
                cleanBuffer();
            }

            if (strlen(buffer) > 0) {
                valido = 1;
            } else {
                printf(MENSAGEM_ERRO "Campo obrigatorio.\n");
            }
        } else {
            cleanBuffer();
            printf(MENSAGEM_ERRO "Campo obrigatorio.\n");
        }
    } while (!valido);
}

/**
 * @brief Le uma string opcional (pode ficar vazia).
 */
void readOptionalString(const char *prompt, char *buffer, int maxLen) {
    buffer[0] = '\0';
    printf("%s", prompt);

    if (fgets(buffer, maxLen, stdin) != NULL) {
        int len = (int)strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            cleanBuffer();
        }
    }
}

/**
 * @brief Le um numero inteiro entre minValue e maxValue.
 */
int readInt(const char *prompt, int minValue, int maxValue) {
    int val = minValue;
    int valido = 0;

    do {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1) {
            cleanBuffer();
            if (val >= minValue && val <= maxValue) {
                valido = 1;
            } else {
                printf(MENSAGEM_ERRO "somente entre (%d a %d)\n", minValue, maxValue);
            }
        } else {
            cleanBuffer();
            printf(MENSAGEM_ERRO "somente entre (%d a %d)\n", minValue, maxValue);
        }
    } while (!valido);

    return val;
}

/**
 * @brief Le um numero decimal (double) entre minValue e maxValue.
 */
double readDouble(const char *prompt, double minValue, double maxValue) {
    double val = minValue;
    int valido = 0;

    do {
        printf("%s", prompt);
        if (scanf("%lf", &val) == 1) {
            cleanBuffer();
            if (val >= minValue && val <= maxValue) {
                valido = 1;
            } else {
                printf(MENSAGEM_ERRO "somente entre (%.2f a %.2f)\n", minValue, maxValue);
            }
        } else {
            cleanBuffer();
            printf(MENSAGEM_ERRO "somente entre (%.2f a %.2f)\n", minValue, maxValue);
        }
    } while (!valido);

    return val;
}

/**
 * @brief Devolve quantos dias tem um determinado mes/ano.
 */
static int maxDaysInMonth(int month, int year) {
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int bissexto = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

    if (month == 2 && bissexto) {
        return 29;
    }
    return days[month - 1];
}

/**
 * @brief Le e valida uma data no formato dd/mm/aaaa.
 */
Date readDate(const char *prompt) {
    Date d;
    d.day = 1;
    d.month = 1;
    d.year = 2000;
    int valido = 0;

    do {
        valido = 1;
        printf("%s (dd/mm/aaaa): ", prompt);

        if (scanf("%d/%d/%d", &d.day, &d.month, &d.year) == 3) {
            cleanBuffer();
            if (d.month < 1 || d.month > 12) {
                printf("Mes invalido.\n");
                valido = 0;
            } else if (d.year < 1700 || d.year > 2100) {
                printf("Ano invalido.\n");
                valido = 0;
            } else if (d.day < 1 || d.day > maxDaysInMonth(d.month, d.year)) {
                printf("Dia invalido.\n");
                valido = 0;
            }
        } else {
            cleanBuffer();
            printf(MENSAGEM_ERRO "formato dd/mm/aaaa\n");
            valido = 0;
        }
    } while (!valido);

    return d;
}

/**
 * @brief Compara duas datas (-1 se a < b, 0 se iguais, 1 se a > b).
 */
int compareDates(Date a, Date b) {
    if (a.year < b.year) return -1;
    if (a.year > b.year) return 1;
    if (a.month < b.month) return -1;
    if (a.month > b.month) return 1;
    if (a.day < b.day) return -1;
    if (a.day > b.day) return 1;
    return 0;
}

/**
 * @brief Calcula a diferenca aproximada em dias entre duas datas.
 */
int diffDays(Date start, Date end) {
    int totalStart = start.year * 365 + start.month * 30 + start.day;
    int totalEnd = end.year * 365 + end.month * 30 + end.day;
    return totalEnd - totalStart;
}