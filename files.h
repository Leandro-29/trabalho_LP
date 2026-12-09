//
// Created by leand on 09/12/2026.
//

#ifndef TRABALHO_GRUPO_FILES_H
#define TRABALHO_GRUPO_FILES_H


/**
 * @file files.h
 * @brief Funcoes de gravacao e leitura dos dados em ficheiro binario
 */

#include "types.h"

/**
 * @brief Guarda os dados no ficheiro
 * @param sys Sistema de ginasio
 * @param filename Nome do ficheiro
 */
void saveSystem(const GymSystem *sys, const char *filename);

/**
 * @brief Carrega os dados do ficheiro
 * @param sys Sistema de ginasio
 * @param filename Nome do ficheiro
 */
void loadSystem(GymSystem *sys, const char *filename);



#endif //TRABALHO_GRUPO_FILES_H
