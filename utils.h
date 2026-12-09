//
// Created by leand on 09/12/2026.
//

/**
 *@file utils.h
 **/
#ifndef CLIONPROJECTS_UTILS_H
#define CLIONPROJECTS_UTILS_H

#include "types.h"


#define MENSAGEM_ERRO "Entra invalida"


/**
 * @brief
 */
void clearInputBuffer(void);

void readString(const char *prompt, char *buffer, int maxLen);

int readInt(const char *prompt, int minVal, int maxVal );

double readDouble(const char *prompt, double minval, double maxval );

Date readDate(const char *prompt);

int compareDates(Date a, Date b);

#endif //CLIONPROJECTS_UTILS_H
