/**
 * @file files.c
 * @brief Implementacao da gravacao e leitura em ficheiro binario
 */

#include "files.h"
#include "ges_gym.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

void saveSystem(const GymSystem *sys, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        writeLog("Erro ao gravar ficheiro.");
        return;
    }

    /* Guardar proximos IDs */
    fwrite(&sys->nextPtId, sizeof(int), 1, fp);
    fwrite(&sys->nextClientId, sizeof(int), 1, fp);
    fwrite(&sys->nextAssessmentId, sizeof(int), 1, fp);
    fwrite(&sys->nextExerciseId, sizeof(int), 1, fp);
    fwrite(&sys->nextPlanId, sizeof(int), 1, fp);
    fwrite(&sys->nextAssignmentId, sizeof(int), 1, fp);
    fwrite(&sys->nextPaymentId, sizeof(int), 1, fp);

    /* Guardar PTs */
    fwrite(&sys->ptCount, sizeof(int), 1, fp);
    if (sys->ptCount > 0) {
        fwrite(sys->pts, sizeof(PersonalTrainer), sys->ptCount, fp);
    }

    /* Guardar Clientes */
    fwrite(&sys->clientCount, sizeof(int), 1, fp);
    if (sys->clientCount > 0) {
        fwrite(sys->clients, sizeof(Client), sys->clientCount, fp);
    }

    /* Guardar Avaliacoes */
    fwrite(&sys->assessmentCount, sizeof(int), 1, fp);
    if (sys->assessmentCount > 0) {
        fwrite(sys->assessments, sizeof(PhysicalAssessment), sys->assessmentCount, fp);
    }

    /* Guardar Exercicios */
    fwrite(&sys->exerciseCount, sizeof(int), 1, fp);
    if (sys->exerciseCount > 0) {
        fwrite(sys->exercises, sizeof(Exercise), sys->exerciseCount, fp);
    }

    /* Guardar Planos e seus itens */
    fwrite(&sys->planCount, sizeof(int), 1, fp);
    for (int i = 0; i < sys->planCount; i++) {
        fwrite(&sys->plans[i].id, sizeof(int), 1, fp);
        fwrite(sys->plans[i].name, sizeof(char), MAX_NAME, fp);
        fwrite(&sys->plans[i].focus, sizeof(WorkoutFocus), 1, fp);
        fwrite(&sys->plans[i].ptId, sizeof(int), 1, fp);
        fwrite(&sys->plans[i].creationDate, sizeof(Date), 1, fp);
        fwrite(&sys->plans[i].status, sizeof(Status), 1, fp);
        fwrite(&sys->plans[i].itemCount, sizeof(int), 1, fp);
        if (sys->plans[i].itemCount > 0) {
            fwrite(sys->plans[i].items, sizeof(PlanItem), sys->plans[i].itemCount, fp);
        }
    }

    /* Guardar Atribuicoes e comentarios */
    fwrite(&sys->assignmentCount, sizeof(int), 1, fp);
    for (int i = 0; i < sys->assignmentCount; i++) {
        fwrite(&sys->assignments[i].id, sizeof(int), 1, fp);
        fwrite(&sys->assignments[i].clientId, sizeof(int), 1, fp);
        fwrite(&sys->assignments[i].planId, sizeof(int), 1, fp);
        fwrite(&sys->assignments[i].assignmentDate, sizeof(Date), 1, fp);
        fwrite(&sys->assignments[i].startDate, sizeof(Date), 1, fp);
        fwrite(&sys->assignments[i].status, sizeof(AssignmentStatus), 1, fp);
        fwrite(&sys->assignments[i].feedbackCount, sizeof(int), 1, fp);

        for (int j = 0; j < sys->assignments[i].feedbackCount; j++) {
            fwrite(&sys->assignments[i].feedbacks[j].itemIndex, sizeof(int), 1, fp);
            fwrite(&sys->assignments[i].feedbacks[j].commentCount, sizeof(int), 1, fp);
            if (sys->assignments[i].feedbacks[j].commentCount > 0) {
                fwrite(sys->assignments[i].feedbacks[j].comments, sizeof(ItemComment),
                       sys->assignments[i].feedbacks[j].commentCount, fp);
            }
        }
    }

    /* Guardar Pagamentos */
    fwrite(&sys->paymentCount, sizeof(int), 1, fp);
    if (sys->paymentCount > 0) {
        fwrite(sys->payments, sizeof(Payment), sys->paymentCount, fp);
    }

    fclose(fp);
    writeLog("Dados guardados com sucesso.");
}

void loadSystem(GymSystem *sys, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        writeLog("Sem ficheiro anterior; sistema iniciado vazio.");
        return;
    }

    initSystem(sys);

    /* Carregar proximos IDs */
    fread(&sys->nextPtId, sizeof(int), 1, fp);
    fread(&sys->nextClientId, sizeof(int), 1, fp);
    fread(&sys->nextAssessmentId, sizeof(int), 1, fp);
    fread(&sys->nextExerciseId, sizeof(int), 1, fp);
    fread(&sys->nextPlanId, sizeof(int), 1, fp);
    fread(&sys->nextAssignmentId, sizeof(int), 1, fp);
    fread(&sys->nextPaymentId, sizeof(int), 1, fp);

    /* Carregar PTs */
    fread(&sys->ptCount, sizeof(int), 1, fp);
    if (sys->ptCount > 0) {
        sys->pts = malloc(sys->ptCount * sizeof(PersonalTrainer));
        fread(sys->pts, sizeof(PersonalTrainer), sys->ptCount, fp);
    }

    /* Carregar Clientes */
    fread(&sys->clientCount, sizeof(int), 1, fp);
    if (sys->clientCount > 0) {
        sys->clients = malloc(sys->clientCount * sizeof(Client));
        fread(sys->clients, sizeof(Client), sys->clientCount, fp);
    }

    /* Carregar Avaliacoes */
    fread(&sys->assessmentCount, sizeof(int), 1, fp);
    if (sys->assessmentCount > 0) {
        sys->assessments = malloc(sys->assessmentCount * sizeof(PhysicalAssessment));
        fread(sys->assessments, sizeof(PhysicalAssessment), sys->assessmentCount, fp);
    }

    /* Carregar Exercicios */
    fread(&sys->exerciseCount, sizeof(int), 1, fp);
    if (sys->exerciseCount > 0) {
        sys->exercises = malloc(sys->exerciseCount * sizeof(Exercise));
        fread(sys->exercises, sizeof(Exercise), sys->exerciseCount, fp);
    }

    /* Carregar Planos */
    fread(&sys->planCount, sizeof(int), 1, fp);
    if (sys->planCount > 0) {
        sys->plans = malloc(sys->planCount * sizeof(WorkoutPlan));
        for (int i = 0; i < sys->planCount; i++) {
            fread(&sys->plans[i].id, sizeof(int), 1, fp);
            fread(sys->plans[i].name, sizeof(char), MAX_NAME, fp);
            fread(&sys->plans[i].focus, sizeof(WorkoutFocus), 1, fp);
            fread(&sys->plans[i].ptId, sizeof(int), 1, fp);
            fread(&sys->plans[i].creationDate, sizeof(Date), 1, fp);
            fread(&sys->plans[i].status, sizeof(Status), 1, fp);
            fread(&sys->plans[i].itemCount, sizeof(int), 1, fp);

            sys->plans[i].items = NULL;
            if (sys->plans[i].itemCount > 0) {
                sys->plans[i].items = malloc(sys->plans[i].itemCount * sizeof(PlanItem));
                fread(sys->plans[i].items, sizeof(PlanItem), sys->plans[i].itemCount, fp);
            }
        }
    }

    /* Carregar Atribuicoes */
    fread(&sys->assignmentCount, sizeof(int), 1, fp);
    if (sys->assignmentCount > 0) {
        sys->assignments = malloc(sys->assignmentCount * sizeof(PlanAssignment));
        for (int i = 0; i < sys->assignmentCount; i++) {
            fread(&sys->assignments[i].id, sizeof(int), 1, fp);
            fread(&sys->assignments[i].clientId, sizeof(int), 1, fp);
            fread(&sys->assignments[i].planId, sizeof(int), 1, fp);
            fread(&sys->assignments[i].assignmentDate, sizeof(Date), 1, fp);
            fread(&sys->assignments[i].startDate, sizeof(Date), 1, fp);
            fread(&sys->assignments[i].status, sizeof(AssignmentStatus), 1, fp);
            fread(&sys->assignments[i].feedbackCount, sizeof(int), 1, fp);

            sys->assignments[i].feedbacks = NULL;
            if (sys->assignments[i].feedbackCount > 0) {
                sys->assignments[i].feedbacks = malloc(sys->assignments[i].feedbackCount * sizeof(AssignedItemFeedback));
                for (int j = 0; j < sys->assignments[i].feedbackCount; j++) {
                    fread(&sys->assignments[i].feedbacks[j].itemIndex, sizeof(int), 1, fp);
                    fread(&sys->assignments[i].feedbacks[j].commentCount, sizeof(int), 1, fp);
                    sys->assignments[i].feedbacks[j].comments = NULL;
                    if (sys->assignments[i].feedbacks[j].commentCount > 0) {
                        sys->assignments[i].feedbacks[j].comments = malloc(sys->assignments[i].feedbacks[j].commentCount * sizeof(ItemComment));
                        fread(sys->assignments[i].feedbacks[j].comments, sizeof(ItemComment),
                              sys->assignments[i].feedbacks[j].commentCount, fp);
                    }
                }
            }
        }
    }

    /* Carregar Pagamentos */
    fread(&sys->paymentCount, sizeof(int), 1, fp);
    if (sys->paymentCount > 0) {
        sys->payments = malloc(sys->paymentCount * sizeof(Payment));
        fread(sys->payments, sizeof(Payment), sys->paymentCount, fp);
    }

    fclose(fp);
    writeLog("Dados carregados com sucesso.");
}