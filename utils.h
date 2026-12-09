/**
 * @file utils.h
 * @brief Funcoes utilitarias de leitura validada, datas e logs.
 */

#ifndef CLIONPROJECTS_UTILS_H
#define CLIONPROJECTS_UTILS_H

#include "types.h"
#include <stddef.h>

#define MENSAGEM_ERRO "Entrada invalida! "
#define LOG_FILE "logs.txt"

/**
 * @brief Limpa o buffer de entrada (stdin).
 */
void cleanBuffer(void);

/**
 * @brief Le uma string obrigatoria do teclado com validacao
 * @param prompt Mensagem a mostrar
 * @param buffer Buffer de destino
 * @param maxLen Tamanho maximo do buffer
 */
void readString(const char *prompt, char *buffer, int maxLen);

/**
 * @brief Le uma string opcional (pode ficar vazia)
 * @param prompt Mensagem a mostrar
 * @param buffer Buffer de destino
 * @param maxLen Tamanho maximo do buffer
 */
void readOptionalString(const char *prompt, char *buffer, int maxLen);

/**
 * @brief Le um inteiro dentro de [minValue, maxValue]
 * @param prompt Mensagem a mostrar
 * @param minValue Valor minimo
 * @param maxValue Valor maximo
 * @return Valor inteiro validado
 */
int readInt(const char *prompt, int minValue, int maxValue);

/**
 * @brief Le um float dentro de [minValue, maxValue]
 * @param prompt Mensagem a mostrar
 * @param minValue Valor minimo
 * @param maxValue Valor maximo
 * @return Valor float validado
 */
float readFloat(const char *prompt, float minValue, float maxValue);

/**
 * @brief Le um double dentro de [minValue, maxValue]
 * @param prompt Mensagem a mostrar
 * @param minValue Valor minimo
 * @param maxValue Valor maximo
 * @return Valor double validado
 */
double readDouble(const char *prompt, double minValue, double maxValue);

/**
 * @brief Le uma data valida no formato dd/mm/aaaa
 * @param prompt Mensagem a mostrar
 * @return Estrutura Date valida
 */
Date readDate(const char *prompt);

/**
 * @brief Compara duas datas
 * @param a Primeira data
 * @param b Segunda data
 * @return -1 se a < b, 0 se a == b, 1 se a > b
 */
int compareDates(Date a, Date b);

/**
 * @brief Calcula diferenca aproximada em dias entre duas datas (end - start).
 * @param[in] start Data inicial.
 * @param[in] end Data final.
 * @return Diferenca em dias.
 */
int diffDays(Date start, Date end);

/**
 * @brief Obtem a data atual do sistema.
 * @return Data atual.
 */
Date getTodayDate(void);

/**
 * @brief Obtem data e hora formatada
 * @param buf Buffer de destino
 * @param size Tamanho do buffer
 */
void getTimestamp(char *buf, int size);

/**
 * @brief Escreve uma linha no ficheiro de logs com data e hora
 * @param msg Mensagem a registar
 */
void writeLog(const char *msg);

/**
 * @brief Mostra no ecra e regista no log uma acao com data e hora
 * @param acao Texto da acao
 */
void logAction(const char *acao);

#endif /* CLIONPROJECTS_UTILS_H */