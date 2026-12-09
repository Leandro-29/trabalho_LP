/**
* @file ges_gym.h
 * @brief Funcoes de gestao do ginasio (CRUD, regras de negocio e relatorios).
 */

#ifndef GES_GYM_H
#define GES_GYM_H

#include "types.h"

/**
 * @brief Inicializa o sistema vazio.
 * @param sys Estrutura principal do sistema.
 */
void initSystem(GymSystem *sys);

/**
 * @brief Liberta toda a memoria dinamica alocada.
 * @param sys Estrutura principal do sistema.
 */
void freeSystem(GymSystem *sys);

/* Personal Trainers */
void insertPT(GymSystem *sys);
void listPTs(const GymSystem *sys);
void updatePT(GymSystem *sys);
void togglePT(GymSystem *sys);
void reportPTs(const GymSystem *sys);

/* Clientes */
void insertClient(GymSystem *sys);
void listClients(const GymSystem *sys);
void updateClient(GymSystem *sys);
void toggleClient(GymSystem *sys);
void reportClients(const GymSystem *sys);

/* Avaliacoes Fisicas */
void insertAssessment(GymSystem *sys);
void reportAssessments(const GymSystem *sys);

/* Exercicios */
void insertExercise(GymSystem *sys);
void listExercises(const GymSystem *sys);
void updateExercise(GymSystem *sys);
void toggleExercise(GymSystem *sys);
void reportExercises(const GymSystem *sys);

/* Planos de Treino */
void insertPlan(GymSystem *sys);
void listPlans(const GymSystem *sys);
void togglePlan(GymSystem *sys);
void reportPlans(const GymSystem *sys);

/* Atribuicoes e Comentarios */
void insertAssignment(GymSystem *sys);
void updateAssignmentState(GymSystem *sys);
void insertComment(GymSystem *sys);
void reportAssignments(const GymSystem *sys);

/* Pagamentos */
void insertPayment(GymSystem *sys);
void payMonthlyFee(GymSystem *sys);
void reportPayments(const GymSystem *sys);

/* Extra e Relatorios Estrategicos */
void extraFollowUpAlert(const GymSystem *sys);
void strategicReports(const GymSystem *sys);

#endif /* GES_GYM_H */