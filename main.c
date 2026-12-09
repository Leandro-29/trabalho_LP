/**
 * @file main.c
 * @brief Menu principal do Sistema de Gestao de Ginasio.
 */

#include <stdio.h>
#include "types.h"
#include "utils.h"
#include "ges_gym.h"
#include "files.h"

#define DB_FILE "ginasio.dat"

int main(void) {
    GymSystem sys;
    initSystem(&sys);
    loadSystem(&sys, DB_FILE);

    int op;
    do {
        char ts[32];
        getTimestamp(ts, 32);
        printf("\n=== GINASIO (%s) ===\n", ts);
        printf("1. Inserir PT       2. Listar PTs       3. Editar/Estado PT\n");
        printf("4. Inserir Cliente  5. Listar Clientes  6. Editar/Estado Cliente\n");
        printf("7. Avaliacao Fisica 8. Exercicios       9. Planos de Treino\n");
        printf("10. Atribuir Plano  11. Comentar Item   12. Mensalidades\n");
        printf("13. Relatorios      14. Extra & Estrategicos  0. Guardar e Sair\n");
        op = readInt("Opcao: ", 0, 14);

        switch (op) {
            case 1:
                logAction("Inserir PT");
                insertPT(&sys);
                break;
            case 2:
                logAction("Listar PTs");
                listPTs(&sys);
                break;
            case 3:
                logAction("Editar/Estado PT");
                if (readInt("1-Editar 2-Estado: ", 1, 2) == 1) {
                    updatePT(&sys);
                } else {
                    togglePT(&sys);
                }
                break;
            case 4:
                logAction("Inserir Cliente");
                insertClient(&sys);
                break;
            case 5:
                logAction("Listar Clientes");
                listClients(&sys);
                break;
            case 6:
                logAction("Editar/Estado Cliente");
                if (readInt("1-Editar 2-Estado: ", 1, 2) == 1) {
                    updateClient(&sys);
                } else {
                    toggleClient(&sys);
                }
                break;
            case 7:
                logAction("Avaliacao Fisica");
                insertAssessment(&sys);
                break;
            case 8: {
                logAction("Exercicios");
                int s = readInt("1-Inserir 2-Listar 3-Editar 4-Estado: ", 1, 4);
                if (s == 1) insertExercise(&sys);
                else if (s == 2) listExercises(&sys);
                else if (s == 3) updateExercise(&sys);
                else toggleExercise(&sys);
                break;
            }
            case 9: {
                logAction("Planos de Treino");
                int s = readInt("1-Criar 2-Listar 3-Estado: ", 1, 3);
                if (s == 1) insertPlan(&sys);
                else if (s == 2) listPlans(&sys);
                else togglePlan(&sys);
                break;
            }
            case 10:
                logAction("Atribuir Plano");
                if (readInt("1-Nova Atribuicao 2-Alterar Estado: ", 1, 2) == 1) {
                    insertAssignment(&sys);
                } else {
                    updateAssignmentState(&sys);
                }
                break;
            case 11:
                logAction("Comentar Item");
                insertComment(&sys);
                break;
            case 12:
                logAction("Mensalidades");
                if (readInt("1-Registar 2-Marcar Pago: ", 1, 2) == 1) {
                    insertPayment(&sys);
                } else {
                    payMonthlyFee(&sys);
                }
                break;
            case 13: {
                logAction("Relatorios");
                int r = readInt("1-PTs 2-Clientes 3-Avaliacoes 4-Exercicios 5-Planos 6-Atribuicoes 7-Pagamentos: ", 1, 7);
                if (r == 1) reportPTs(&sys);
                else if (r == 2) reportClients(&sys);
                else if (r == 3) reportAssessments(&sys);
                else if (r == 4) reportExercises(&sys);
                else if (r == 5) reportPlans(&sys);
                else if (r == 6) reportAssignments(&sys);
                else reportPayments(&sys);
                break;
            }
            case 14:
                logAction("Extra e Estrategicos");
                extraFollowUpAlert(&sys);
                strategicReports(&sys);
                break;
            case 0:
                logAction("Guardar e Sair");
                saveSystem(&sys, DB_FILE);
                break;
        }
    } while (op != 0);

    freeSystem(&sys);
    return 0;
}