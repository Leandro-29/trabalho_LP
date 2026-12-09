/**
 * @file ges_gym.c
 * @brief Implementacao basica e direta das operacoes do ginasio
 */

#include "ges_gym.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Inicializa o sistema vazio (ponteiros a NULL e contadores a 0)
 */
void initSystem(GymSystem *sys) {
    sys->pts = NULL;
    sys->ptCount = 0;
    sys->nextPtId = 1;

    sys->clients = NULL;
    sys->clientCount = 0;
    sys->nextClientId = 1;

    sys->assessments = NULL;
    sys->assessmentCount = 0;
    sys->nextAssessmentId = 1;

    sys->exercises = NULL;
    sys->exerciseCount = 0;
    sys->nextExerciseId = 1;

    sys->plans = NULL;
    sys->planCount = 0;
    sys->nextPlanId = 1;

    sys->assignments = NULL;
    sys->assignmentCount = 0;
    sys->nextAssignmentId = 1;

    sys->payments = NULL;
    sys->paymentCount = 0;
    sys->nextPaymentId = 1;
}

/**
 * @brief Liberta toda a memoria dinamica alocada durante o programa
 */
void freeSystem(GymSystem *sys) {
    free(sys->pts);
    free(sys->clients);
    free(sys->assessments);
    free(sys->exercises);

    for (int i = 0; i < sys->planCount; i++) {
        free(sys->plans[i].items);
    }
    free(sys->plans);

    for (int i = 0; i < sys->assignmentCount; i++) {
        for (int j = 0; j < sys->assignments[i].feedbackCount; j++) {
            free(sys->assignments[i].feedbacks[j].comments);
        }
        free(sys->assignments[i].feedbacks);
    }
    free(sys->assignments);
    free(sys->payments);

    initSystem(sys);
}

/**
 * @brief Conta quantos clientes ativos estao associados a um PT
 */
static int countPTClients(const GymSystem *sys, int ptId) {
    int total = 0;
    for (int i = 0; i < sys->clientCount; i++) {
        if (sys->clients[i].status == ACTIVE && sys->clients[i].ptId == ptId) {
            total++;
        }
    }
    return total;
}

/**
 * @brief Escolhe o PT ativo com menos clientes (empate -> menor ID)
 */
static int choosePT(const GymSystem *sys) {
    int bestId = -1;
    int minClients = 999999;

    for (int i = 0; i < sys->ptCount; i++) {
        if (sys->pts[i].status == ACTIVE) {
            int count = countPTClients(sys, sys->pts[i].id);
            if (count < minClients) {
                minClients = count;
                bestId = sys->pts[i].id;
            } else if (count == minClients && sys->pts[i].id < bestId) {
                bestId = sys->pts[i].id;
            }
        }
    }
    return bestId;
}

/* PERSONAL TRAINERS */

void insertPT(GymSystem *sys) {
    PersonalTrainer *novoArray = realloc(sys->pts, (sys->ptCount + 1) * sizeof(PersonalTrainer));
    if (novoArray == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    sys->pts = novoArray;

    PersonalTrainer pt;
    pt.id = sys->nextPtId;
    sys->nextPtId++;

    readString("Nome do PT: ", pt.name, MAX_NAME);
    readString("Especialidades: ", pt.specialties, MAX_TEXT);
    pt.admissionDate = readDate("Data de admissao");
    pt.status = ACTIVE;

    sys->pts[sys->ptCount] = pt;
    sys->ptCount++;

    logAction("Inserido novo Personal Trainer");
    printf("PT registado com ID %d.\n", pt.id);
}

void listPTs(const GymSystem *sys) {
    printf("\n--- LISTA DE PTs ---\n");
    for (int i = 0; i < sys->ptCount; i++) {
        printf("ID: %d | Nome: %s | Especialidades: %s | Clientes ativos: %d | Estado: ",
               sys->pts[i].id, sys->pts[i].name, sys->pts[i].specialties,
               countPTClients(sys, sys->pts[i].id));
        if (sys->pts[i].status == ACTIVE) {
            printf("Ativo\n");
        } else {
            printf("Inativo\n");
        }
    }
}

void updatePT(GymSystem *sys) {
    int id = readInt("ID do PT a editar: ", 1, sys->nextPtId);
    for (int i = 0; i < sys->ptCount; i++) {
        if (sys->pts[i].id == id) {
            readString("Novo nome: ", sys->pts[i].name, MAX_NAME);
            readString("Novas especialidades: ", sys->pts[i].specialties, MAX_TEXT);
            logAction("PT atualizado");
            printf("PT atualizado com sucesso.\n");
            return;
        }
    }
    printf("PT nao encontrado.\n");
}

void togglePT(GymSystem *sys) {
    int id = readInt("ID do PT: ", 1, sys->nextPtId);
    for (int i = 0; i < sys->ptCount; i++) {
        if (sys->pts[i].id == id) {
            if (sys->pts[i].status == ACTIVE) {
                sys->pts[i].status = INACTIVE;
            } else {
                sys->pts[i].status = ACTIVE;
            }
            logAction("Estado do PT alterado");
            printf("Estado alterado.\n");
            return;
        }
    }
    printf("PT nao encontrado.\n");
}

void reportPTs(const GymSystem *sys) {
    int ativos = 0;
    int inativos = 0;

    for (int i = 0; i < sys->ptCount; i++) {
        if (sys->pts[i].status == ACTIVE) {
            ativos++;
        } else {
            inativos++;
        }
    }

    printf("\n=== RELATORIO DE PTs ===\n");
    printf("Ativos: %d | Inativos: %d\n", ativos, inativos);

    for (int i = 0; i < sys->ptCount; i++) {
        int ptId = sys->pts[i].id;
        double somaGordura = 0.0;
        int clientesComEvolucao = 0;

        for (int c = 0; c < sys->clientCount; c++) {
            if (sys->clients[c].ptId == ptId) {
                int primeiraIdx = -1;
                int ultimaIdx = -1;

                for (int a = 0; a < sys->assessmentCount; a++) {
                    if (sys->assessments[a].clientId == sys->clients[c].id) {
                        if (primeiraIdx == -1 ||
                            compareDates(sys->assessments[a].assessmentDate, sys->assessments[primeiraIdx].assessmentDate) < 0) {
                            primeiraIdx = a;
                        }
                        if (ultimaIdx == -1 ||
                            compareDates(sys->assessments[a].assessmentDate, sys->assessments[ultimaIdx].assessmentDate) > 0) {
                            ultimaIdx = a;
                        }
                    }
                }

                if (primeiraIdx != -1 && ultimaIdx != -1 && primeiraIdx != ultimaIdx) {
                    somaGordura += (sys->assessments[ultimaIdx].bodyFatPct - sys->assessments[primeiraIdx].bodyFatPct);
                    clientesComEvolucao++;
                }
            }
        }

        double media = 0.0;
        if (clientesComEvolucao > 0) {
            media = somaGordura / clientesComEvolucao;
        }

        printf("PT #%d (%s) -> Clientes: %d | Media evolucao gordura: %.2f%%\n",
               ptId, sys->pts[i].name, countPTClients(sys, ptId), media);
    }
}

/* ==================== CLIENTES ==================== */

void insertClient(GymSystem *sys) {
    Client *novoArray = realloc(sys->clients, (sys->clientCount + 1) * sizeof(Client));
    if (novoArray == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    sys->clients = novoArray;

    Client c;
    c.id = sys->nextClientId;
    sys->nextClientId++;

    readString("Nome do cliente: ", c.name, MAX_NAME);
    c.birthDate = readDate("Data de nascimento");
    readString("Email: ", c.contact.email, MAX_EMAIL_LEN);
    readString("Telefone: ", c.contact.phone, MAX_PHONE_LEN);
    c.registrationDate = readDate("Data de inscricao");
    c.status = ACTIVE;
    c.ptId = choosePT(sys);

    sys->clients[sys->clientCount] = c;
    sys->clientCount++;

    logAction("Inserido novo Cliente");
    printf("Cliente registado com ID %d (PT atribuido: %d).\n", c.id, c.ptId);
}

void listClients(const GymSystem *sys) {
    printf("\n--- LISTA DE CLIENTES ---\n");
    for (int i = 0; i < sys->clientCount; i++) {
        printf("ID: %d | Nome: %s | PT ID: %d | Estado: ",
               sys->clients[i].id, sys->clients[i].name, sys->clients[i].ptId);
        if (sys->clients[i].status == ACTIVE) {
            printf("Ativo\n");
        } else {
            printf("Inativo\n");
        }
    }
}

void updateClient(GymSystem *sys) {
    int id = readInt("ID do cliente a editar: ", 1, sys->nextClientId);
    for (int i = 0; i < sys->clientCount; i++) {
        if (sys->clients[i].id == id) {
            readString("Novo nome: ", sys->clients[i].name, MAX_NAME);
            readString("Novo email: ", sys->clients[i].contact.email, MAX_EMAIL_LEN);
            readString("Novo telefone: ", sys->clients[i].contact.phone, MAX_PHONE_LEN);
            logAction("Cliente atualizado");
            printf("Cliente atualizado.\n");
            return;
        }
    }
    printf("Cliente nao encontrado.\n");
}

void toggleClient(GymSystem *sys) {
    int id = readInt("ID do cliente: ", 1, sys->nextClientId);
    for (int i = 0; i < sys->clientCount; i++) {
        if (sys->clients[i].id == id) {
            if (sys->clients[i].status == ACTIVE) {
                sys->clients[i].status = INACTIVE;
            } else {
                sys->clients[i].status = ACTIVE;
            }
            logAction("Estado do cliente alterado");
            printf("Estado alterado.\n");
            return;
        }
    }
    printf("Cliente nao encontrado.\n");
}

void reportClients(const GymSystem *sys) {
    int ativos = 0;
    int inativos = 0;
    Date hoje = getTodayDate();

    for (int i = 0; i < sys->clientCount; i++) {
        if (sys->clients[i].status == ACTIVE) {
            ativos++;
        } else {
            inativos++;
        }
    }

    printf("\n=== RELATORIO DE CLIENTES ===\n");
    printf("Ativos: %d | Inativos: %d\n", ativos, inativos);
    printf("Clientes ativos sem avaliacao ha mais de 60 dias:\n");

    for (int i = 0; i < sys->clientCount; i++) {
        if (sys->clients[i].status == ACTIVE) {
            int encontrou = 0;
            Date ultimaData;
            ultimaData.day = 0;
            ultimaData.month = 0;
            ultimaData.year = 0;

            for (int a = 0; a < sys->assessmentCount; a++) {
                if (sys->assessments[a].clientId == sys->clients[i].id) {
                    if (!encontrou || compareDates(sys->assessments[a].assessmentDate, ultimaData) > 0) {
                        ultimaData = sys->assessments[a].assessmentDate;
                        encontrou = 1;
                    }
                }
            }

            if (!encontrou || diffDays(ultimaData, hoje) > 60) {
                printf("  - Cliente #%d (%s)\n", sys->clients[i].id, sys->clients[i].name);
            }
        }
    }
}

/* ==================== AVALIACOES FISICAS ==================== */

void insertAssessment(GymSystem *sys) {
    int cid = readInt("ID do cliente: ", 1, sys->nextClientId);
    int existe = 0;

    for (int i = 0; i < sys->clientCount; i++) {
        if (sys->clients[i].id == cid) {
            existe = 1;
        }
    }

    if (!existe) {
        printf("Cliente nao encontrado.\n");
        return;
    }

    PhysicalAssessment *novoArray = realloc(sys->assessments, (sys->assessmentCount + 1) * sizeof(PhysicalAssessment));
    if (novoArray == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    sys->assessments = novoArray;

    PhysicalAssessment pa;
    pa.id = sys->nextAssessmentId;
    sys->nextAssessmentId++;
    pa.clientId = cid;
    pa.assessmentDate = readDate("Data da avaliacao");
    pa.weight = readDouble("Peso (kg): ", 20.0, 350.0);
    pa.height = readDouble("Altura (m): ", 0.8, 2.5);
    pa.waterPct = readDouble("Agua (%): ", 0.0, 100.0);
    pa.bodyFatPct = readDouble("Massa gorda (%): ", 0.0, 100.0);
    pa.leanMassPct = readDouble("Massa magra (%): ", 0.0, 100.0);
    pa.bmi = pa.weight / (pa.height * pa.height);
    pa.notes[0] = '\0';
    readOptionalString("Observacoes: ", pa.notes, MAX_TEXT);

    sys->assessments[sys->assessmentCount] = pa;
    sys->assessmentCount++;

    logAction("Avaliacao fisica registada");
    printf("Avaliacao registada! IMC calculado: %.2f\n", pa.bmi);
}

void reportAssessments(const GymSystem *sys) {
    int cid = readInt("ID do cliente para ver evolucao: ", 1, sys->nextClientId);
    int primeiraIdx = -1;
    int anteriorIdx = -1;

    printf("\n=== EVOLUCAO DO CLIENTE #%d ===\n", cid);
    for (int i = 0; i < sys->assessmentCount; i++) {
        if (sys->assessments[i].clientId == cid) {
            if (primeiraIdx == -1) {
                primeiraIdx = i;
            }

            double diffAnterior = 0.0;
            if (anteriorIdx != -1) {
                diffAnterior = sys->assessments[i].weight - sys->assessments[anteriorIdx].weight;
            }
            double diffPrimeira = sys->assessments[i].weight - sys->assessments[primeiraIdx].weight;

            printf("%02d/%02d/%04d | Peso: %.1f kg (Ant: %+.1f | 1a: %+.1f) | Gordura: %.1f%% | IMC: %.2f\n",
                   sys->assessments[i].assessmentDate.day,
                   sys->assessments[i].assessmentDate.month,
                   sys->assessments[i].assessmentDate.year,
                   sys->assessments[i].weight, diffAnterior, diffPrimeira,
                   sys->assessments[i].bodyFatPct, sys->assessments[i].bmi);

            anteriorIdx = i;
        }
    }

    printf("\n--- Evolucao Geral (1a vs Ultima avaliacao) ---\n");
    for (int c = 0; c < sys->clientCount; c++) {
        int f = -1;
        int l = -1;
        for (int a = 0; a < sys->assessmentCount; a++) {
            if (sys->assessments[a].clientId == sys->clients[c].id) {
                if (f == -1) {
                    f = a;
                }
                l = a;
            }
        }
        if (f != -1 && l != -1 && f != l) {
            printf("Cliente #%d (%s): Diferenca Gordura = %+.1f%%\n",
                   sys->clients[c].id, sys->clients[c].name,
                   sys->assessments[l].bodyFatPct - sys->assessments[f].bodyFatPct);
        }
    }
}

/* ==================== EXERCICIOS ==================== */

void insertExercise(GymSystem *sys) {
    Exercise *novoArray = realloc(sys->exercises, (sys->exerciseCount + 1) * sizeof(Exercise));
    if (novoArray == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    sys->exercises = novoArray;

    Exercise e;
    e.id = sys->nextExerciseId;
    sys->nextExerciseId++;

    readString("Nome do exercicio: ", e.name, MAX_NAME);
    e.muscleGroup = (MuscleGroup)readInt("Grupo (1-Peito 2-Costas 3-Pernas 4-Ombros 5-Bracos 6-Core 7-Cardio): ", 1, 7);
    e.equipment[0] = '\0';
    readOptionalString("Equipamento: ", e.equipment, MAX_NAME);
    e.status = ACTIVE;

    sys->exercises[sys->exerciseCount] = e;
    sys->exerciseCount++;

    logAction("Exercicio inserido");
    printf("Exercicio ID %d criado.\n", e.id);
}

void listExercises(const GymSystem *sys) {
    printf("\n--- LISTA DE EXERCICIOS ---\n");
    for (int i = 0; i < sys->exerciseCount; i++) {
        printf("ID: %d | Nome: %s | Grupo: %d | Estado: ",
               sys->exercises[i].id, sys->exercises[i].name, sys->exercises[i].muscleGroup);
        if (sys->exercises[i].status == ACTIVE) {
            printf("Ativo\n");
        } else {
            printf("Inativo\n");
        }
    }
}

void updateExercise(GymSystem *sys) {
    int id = readInt("ID do exercicio: ", 1, sys->nextExerciseId);
    for (int i = 0; i < sys->exerciseCount; i++) {
        if (sys->exercises[i].id == id) {
            readString("Novo nome: ", sys->exercises[i].name, MAX_NAME);
            readOptionalString("Novo equipamento: ", sys->exercises[i].equipment, MAX_NAME);
            logAction("Exercicio atualizado");
            printf("Exercicio atualizado.\n");
            return;
        }
    }
    printf("Exercicio nao encontrado.\n");
}

void toggleExercise(GymSystem *sys) {
    int id = readInt("ID do exercicio: ", 1, sys->nextExerciseId);
    for (int i = 0; i < sys->exerciseCount; i++) {
        if (sys->exercises[i].id == id) {
            if (sys->exercises[i].status == ACTIVE) {
                sys->exercises[i].status = INACTIVE;
            } else {
                sys->exercises[i].status = ACTIVE;
            }
            logAction("Estado do exercicio alterado");
            printf("Estado alterado.\n");
            return;
        }
    }
    printf("Exercicio nao encontrado.\n");
}

void reportExercises(const GymSystem *sys) {
    printf("\n=== RELATORIO DE EXERCICIOS ===\n");
    for (int g = 1; g <= 7; g++) {
        int count = 0;
        for (int i = 0; i < sys->exerciseCount; i++) {
            if ((int)sys->exercises[i].muscleGroup == g) {
                count++;
            }
        }
        printf("Grupo muscular %d: %d exercicio(s)\n", g, count);
    }

    for (int i = 0; i < sys->exerciseCount; i++) {
        int vezes = 0;
        for (int p = 0; p < sys->planCount; p++) {
            for (int k = 0; k < sys->plans[p].itemCount; k++) {
                if (sys->plans[p].items[k].exerciseId == sys->exercises[i].id) {
                    vezes++;
                }
            }
        }
        printf("Exercicio #%d (%s): usado %d vez(es)", sys->exercises[i].id, sys->exercises[i].name, vezes);
        if (vezes == 0) {
            printf(" [NUNCA USADO]");
        }
        printf("\n");
    }
}

/* PLANOS DE TREINO */

void insertPlan(GymSystem *sys) {
    WorkoutPlan *novoArray = realloc(sys->plans, (sys->planCount + 1) * sizeof(WorkoutPlan));
    if (novoArray == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    sys->plans = novoArray;

    WorkoutPlan p;
    p.id = sys->nextPlanId;
    sys->nextPlanId++;

    readString("Nome do plano: ", p.name, MAX_NAME);
    p.focus = (WorkoutFocus)readInt("Foco (1-Peito..10-Core): ", 1, 10);
    p.ptId = readInt("ID do PT criador: ", 1, sys->nextPtId);
    p.creationDate = readDate("Data de criacao");
    p.status = ACTIVE;
    p.itemCount = readInt("Quantos exercicios tem o plano (1 a 30): ", 1, 30);

    p.items = malloc(p.itemCount * sizeof(PlanItem));
    if (p.items == NULL) {
        printf("Erro ao alocar memoria para os itens!\n");
        return;
    }

    for (int i = 0; i < p.itemCount; i++) {
        printf("--- Exercicio %d de %d ---\n", i + 1, p.itemCount);
        p.items[i].exerciseId = readInt("ID do exercicio: ", 1, sys->nextExerciseId);
        p.items[i].series = readInt("Series: ", 1, 20);
        p.items[i].repetitions = readInt("Repeticoes: ", 1, 200);
        p.items[i].weight = readDouble("Peso (kg): ", 0.0, 500.0);
    }

    sys->plans[sys->planCount] = p;
    sys->planCount++;

    logAction("Plano de treino criado");
    printf("Plano ID %d criado.\n", p.id);
}

void listPlans(const GymSystem *sys) {
    printf("\n--- LISTA DE PLANOS ---\n");
    for (int i = 0; i < sys->planCount; i++) {
        printf("ID: %d | Nome: %s | Foco: %d | Exercicios: %d | Estado: ",
               sys->plans[i].id, sys->plans[i].name, sys->plans[i].focus, sys->plans[i].itemCount);
        if (sys->plans[i].status == ACTIVE) {
            printf("Ativo\n");
        } else {
            printf("Inativo\n");
        }
    }
}

void togglePlan(GymSystem *sys) {
    int id = readInt("ID do plano: ", 1, sys->nextPlanId);
    for (int i = 0; i < sys->planCount; i++) {
        if (sys->plans[i].id == id) {
            if (sys->plans[i].status == ACTIVE) {
                sys->plans[i].status = INACTIVE;
            } else {
                sys->plans[i].status = ACTIVE;
            }
            logAction("Estado do plano alterado");
            printf("Estado alterado.\n");
            return;
        }
    }
    printf("Plano nao encontrado.\n");
}

void reportPlans(const GymSystem *sys) {
    printf("\n=== RELATORIO DE PLANOS ===\n");
    for (int i = 0; i < sys->planCount; i++) {
        int pid = sys->plans[i].id;
        int clientesDistintos = 0;

        for (int c = 0; c < sys->clientCount; c++) {
            int usou = 0;
            for (int a = 0; a < sys->assignmentCount; a++) {
                if (sys->assignments[a].planId == pid && sys->assignments[a].clientId == sys->clients[c].id) {
                    usou = 1;
                }
            }
            if (usou) {
                clientesDistintos++;
            }
        }

        printf("Plano #%d (%s) [Foco %d] -> %d cliente(s) distinto(s)\n",
               pid, sys->plans[i].name, sys->plans[i].focus, clientesDistintos);
    }
}

/* ATRIBUICOES E COMENTARIOS */

void insertAssignment(GymSystem *sys) {
    int cid = readInt("ID do cliente: ", 1, sys->nextClientId);
    int pid = readInt("ID do plano: ", 1, sys->nextPlanId);
    int itemCount = 0;

    for (int i = 0; i < sys->planCount; i++) {
        if (sys->plans[i].id == pid) {
            itemCount = sys->plans[i].itemCount;
        }
    }

    if (itemCount == 0) {
        printf("Plano nao encontrado.\n");
        return;
    }

    PlanAssignment *novoArray = realloc(sys->assignments, (sys->assignmentCount + 1) * sizeof(PlanAssignment));
    if (novoArray == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    sys->assignments = novoArray;

    PlanAssignment pa;
    pa.id = sys->nextAssignmentId;
    sys->nextAssignmentId++;
    pa.clientId = cid;
    pa.planId = pid;
    pa.assignmentDate = readDate("Data de atribuicao");
    pa.startDate = readDate("Data de inicio");
    pa.status = ASSIGN_ACTIVE;
    pa.feedbackCount = itemCount;

    pa.feedbacks = malloc(itemCount * sizeof(AssignedItemFeedback));
    if (pa.feedbacks == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    for (int i = 0; i < itemCount; i++) {
        pa.feedbacks[i].itemIndex = i;
        pa.feedbacks[i].comments = NULL;
        pa.feedbacks[i].commentCount = 0;
    }

    sys->assignments[sys->assignmentCount] = pa;
    sys->assignmentCount++;

    logAction("Plano atribuido a cliente");
    printf("Atribuicao ID %d criada.\n", pa.id);
}

void updateAssignmentState(GymSystem *sys) {
    int id = readInt("ID da atribuicao: ", 1, sys->nextAssignmentId);
    for (int i = 0; i < sys->assignmentCount; i++) {
        if (sys->assignments[i].id == id) {
            sys->assignments[i].status = (AssignmentStatus)readInt("Estado (1-Ativo 2-Concluido 3-Cancelado): ", 1, 3);
            logAction("Estado da atribuicao atualizado");
            printf("Estado atualizado.\n");
            return;
        }
    }
    printf("Atribuicao nao encontrada.\n");
}

void insertComment(GymSystem *sys) {
    int aid = readInt("ID da atribuicao: ", 1, sys->nextAssignmentId);
    for (int i = 0; i < sys->assignmentCount; i++) {
        if (sys->assignments[i].id == aid) {
            int idx = readInt("Numero do item (0 a N-1): ", 0, sys->assignments[i].feedbackCount - 1);
            AssignedItemFeedback *fb = &sys->assignments[i].feedbacks[idx];

            ItemComment *novoArray = realloc(fb->comments, (fb->commentCount + 1) * sizeof(ItemComment));
            if (novoArray == NULL) {
                printf("Erro ao alocar memoria!\n");
                return;
            }
            fb->comments = novoArray;

            ItemComment ic;
            readString("Comentario: ", ic.text, MAX_TEXT);
            ic.date = readDate("Data do comentario");

            fb->comments[fb->commentCount] = ic;
            fb->commentCount++;

            logAction("Comentario adicionado");
            printf("Comentario registado.\n");
            return;
        }
    }
    printf("Atribuicao nao encontrada.\n");
}

void reportAssignments(const GymSystem *sys) {
    printf("\n=== RELATORIO DE ATRIBUICOES & COMENTARIOS ===\n");
    for (int i = 0; i < sys->assignmentCount; i++) {
        int totalComentarios = 0;
        for (int j = 0; j < sys->assignments[i].feedbackCount; j++) {
            totalComentarios += sys->assignments[i].feedbacks[j].commentCount;
        }
        printf("Atribuicao #%d | Cliente: %d | Plano: %d | Estado: %d | Comentarios: %d\n",
               sys->assignments[i].id, sys->assignments[i].clientId,
               sys->assignments[i].planId, sys->assignments[i].status, totalComentarios);
    }
}

/* PAGAMENTOS */

void insertPayment(GymSystem *sys) {
    Payment *novoArray = realloc(sys->payments, (sys->paymentCount + 1) * sizeof(Payment));
    if (novoArray == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    sys->payments = novoArray;

    Payment p;
    p.id = sys->nextPaymentId;
    sys->nextPaymentId++;
    p.clientId = readInt("ID do cliente: ", 1, sys->nextClientId);
    p.refMonth = readInt("Mes (1 a 12): ", 1, 12);
    p.refYear = readInt("Ano: ", 2000, 2100);
    p.amount = readDouble("Valor (EUR): ", 1.0, 5000.0);
    p.status = (PaymentStatus)readInt("Estado (1-Pago 2-Pendente 3-Atrasado): ", 1, 3);

    p.paymentDate.day = 0;
    p.paymentDate.month = 0;
    p.paymentDate.year = 0;

    if (p.status == PAY_PAID) {
        p.hasPaymentDate = 1;
        p.paymentDate = readDate("Data de pagamento");
    } else {
        p.hasPaymentDate = 0;
    }

    sys->payments[sys->paymentCount] = p;
    sys->paymentCount++;

    logAction("Mensalidade registada");
    printf("Pagamento ID %d registado.\n", p.id);
}

void payMonthlyFee(GymSystem *sys) {
    int id = readInt("ID do pagamento: ", 1, sys->nextPaymentId);
    for (int i = 0; i < sys->paymentCount; i++) {
        if (sys->payments[i].id == id) {
            sys->payments[i].status = PAY_PAID;
            sys->payments[i].paymentDate = readDate("Data de pagamento");
            sys->payments[i].hasPaymentDate = 1;
            logAction("Mensalidade marcada como paga");
            printf("Pagamento atualizado.\n");
            return;
        }
    }
    printf("Pagamento nao encontrado.\n");
}

void reportPayments(const GymSystem *sys) {
    int m = readInt("Mes (1 a 12): ", 1, 12);
    int y = readInt("Ano: ", 2000, 2100);
    double totalPago = 0.0;
    double totalAtraso = 0.0;

    for (int i = 0; i < sys->paymentCount; i++) {
        if (sys->payments[i].refMonth == m && sys->payments[i].refYear == y) {
            if (sys->payments[i].status == PAY_PAID) {
                totalPago += sys->payments[i].amount;
            }
            if (sys->payments[i].status == PAY_OVERDUE) {
                totalAtraso += sys->payments[i].amount;
            }
        }
    }

    printf("\n=== FATURACAO %02d/%04d ===\n", m, y);
    printf("Total Pago: %.2f EUR | Total em Atraso: %.2f EUR\n", totalPago, totalAtraso);

    for (int p = 0; p < sys->ptCount; p++) {
        double receitaPT = 0.0;
        for (int i = 0; i < sys->paymentCount; i++) {
            if (sys->payments[i].refMonth == m && sys->payments[i].refYear == y && sys->payments[i].status == PAY_PAID) {
                for (int c = 0; c < sys->clientCount; c++) {
                    if (sys->clients[c].id == sys->payments[i].clientId && sys->clients[c].ptId == sys->pts[p].id) {
                        receitaPT += sys->payments[i].amount;
                    }
                }
            }
        }
        printf("Receita PT #%d (%s): %.2f EUR\n", sys->pts[p].id, sys->pts[p].name, receitaPT);
    }
}

/* EXTRA + 2 RELATORIOS ESTRATEGICOS */

void extraFollowUpAlert(const GymSystem *sys) {
    Date hoje = getTodayDate();
    printf("\n=== ALERTA DE ACOMPANHAMENTO (FUNCIONALIDADE EXTRA) ===\n");

    for (int i = 0; i < sys->clientCount; i++) {
        if (sys->clients[i].status == ACTIVE) {
            int avaliacaoAtrasada = 1;
            int pagamentoAtrasado = 0;

            for (int a = 0; a < sys->assessmentCount; a++) {
                if (sys->assessments[a].clientId == sys->clients[i].id &&
                    diffDays(sys->assessments[a].assessmentDate, hoje) <= 60) {
                    avaliacaoAtrasada = 0;
                }
            }

            for (int p = 0; p < sys->paymentCount; p++) {
                if (sys->payments[p].clientId == sys->clients[i].id && sys->payments[p].status == PAY_OVERDUE) {
                    pagamentoAtrasado = 1;
                }
            }

            if (avaliacaoAtrasada || pagamentoAtrasado) {
                printf("Cliente #%d (%s) -> ", sys->clients[i].id, sys->clients[i].name);
                if (avaliacaoAtrasada) printf("[Sem avaliacao > 60 dias] ");
                if (pagamentoAtrasado) printf("[Mensalidade em atraso]");
                printf("\n");
            }
        }
    }
    logAction("Executado Alerta de Acompanhamento");
}

void strategicReports(const GymSystem *sys) {
    printf("\n=== RELATORIO ESTRATEGICO 1: TAXA DE RETENCAO POR PT ===\n");
    for (int i = 0; i < sys->ptCount; i++) {
        int total = 0;
        int ativos = 0;

        for (int c = 0; c < sys->clientCount; c++) {
            if (sys->clients[c].ptId == sys->pts[i].id) {
                total++;
                if (sys->clients[c].status == ACTIVE) {
                    ativos++;
                }
            }
        }

        double taxa = 0.0;
        if (total > 0) {
            taxa = (100.0 * ativos) / total;
        }
        printf("PT #%d (%s): %d/%d clientes ativos (%.1f%%)\n",
               sys->pts[i].id, sys->pts[i].name, ativos, total, taxa);
    }

    printf("\n RELATORIO ESTRATEGICO 2: ADESAO E COMENTARIOS POR PLANO \n");
    for (int i = 0; i < sys->planCount; i++) {
        int atribuicoes = 0;
        int comentarios = 0;

        for (int a = 0; a < sys->assignmentCount; a++) {
            if (sys->assignments[a].planId == sys->plans[i].id) {
                atribuicoes++;
                for (int f = 0; f < sys->assignments[a].feedbackCount; f++) {
                    comentarios += sys->assignments[a].feedbacks[f].commentCount;
                }
            }
        }

        printf("Plano #%d (%s): %d atribuicoes | %d comentarios\n",
               sys->plans[i].id, sys->plans[i].name, atribuicoes, comentarios);
    }
}