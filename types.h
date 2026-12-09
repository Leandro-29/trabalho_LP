//
// Created by leand on 05/12/2026.
//

#ifndef TRABALHO_GRUPO_TYPES_H
#define TRABALHO_GRUPO_TYPES_H


/**
 * @file types.h
 * @brief Definicao de constantes, enumeracoes e estruturas do sistema de gestao de ginasio
 */

#define MAX_PT_NAME 50
#define MAX_SPECIALTIES_LEN 100
#define MAX_CLIENT_NAME 50
#define MAX_EMAIL_LEN 80
#define MAX_PHONE_LEN 25
#define MAX_NOTES_LEN 120
#define MAX_EXERCISE_NAME 50
#define MAX_EQUIPMENT_NAME 50
#define MAX_PLAN_NAME 60
#define MAX_COMMENT_LEN 150
#define MAX_LOG_MSG_LEN 256

/**
 * @brief Representa uma data de calendario
 */
typedef struct {
    int day;
    int month;
    int year;
} Date;

/**
 * @brief Estado ativo ou inativo de uma entidade
 */
typedef enum {
    STATUS_INACTIVE = 0,
    STATUS_ACTIVE = 1
} EntityStatus;

/**
 * @brief Estado de uma atribuicao de plano de treino
 */
typedef enum {
    ASSIGN_ACTIVE = 1,
    ASSIGN_COMPLETED = 2,
    ASSIGN_CANCELED = 3
} AssignmentStatus;

/**
 * @brief Estado de pagamento de uma mensalidade
 */
typedef enum {
    PAY_PAID = 1,
    PAY_PENDING = 2,
    PAY_OVERDUE = 3
} PaymentStatus;

/**
 * @brief Grupos musculares do catalogo de exercicios
 */
typedef enum {
    MG_PEITO = 1,
    MG_COSTAS,
    MG_PERNAS,
    MG_OMBROS,
    MG_BRACOS,
    MG_CORE,
    MG_CARDIO
} MuscleGroup;

/**
 * @brief Focos de treino de um plano
 */
typedef enum {
    FOCUS_PEITO = 1,
    FOCUS_COSTAS,
    FOCUS_PERNAS,
    FOCUS_OMBROS,
    FOCUS_BRACOS,
    FOCUS_FULL_BODY,
    FOCUS_PUSH,
    FOCUS_PULL,
    FOCUS_CARDIO,
    FOCUS_CORE
} WorkoutFocus;

/**
 * @brief Dados de um Personal Trainer
 */
typedef struct {
    int id;
    char name[MAX_PT_NAME];
    char specialties[MAX_SPECIALTIES_LEN];
    Date admissionDate;
    EntityStatus status;
} PersonalTrainer;

/**
 * @brief Dados de contacto de um cliente
 */
typedef struct {
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
} Contact;

/**
 * @brief Dados de um Cliente
 */
typedef struct {
    int id;
    char name[MAX_CLIENT_NAME];
    Date birthDate;
    Contact contact;
    Date registrationDate;
    EntityStatus status;
    int ptId;
} Client;

/**
 * @brief Dados de uma Avaliacao Fisica
 */
typedef struct {
    int id;
    int clientId;
    Date assessmentDate;
    double weight;
    double height;
    double waterPct;
    double bodyFatPct;
    double leanMassPct;
    double bmi;
    char notes[MAX_NOTES_LEN];
} PhysicalAssessment;

/**
 * @brief Dados de um Exercicio do catalogo
 */
typedef struct {
    int id;
    char name[MAX_EXERCISE_NAME];
    MuscleGroup muscleGroup;
    char equipment[MAX_EQUIPMENT_NAME];
    EntityStatus status;
} Exercise;

/**
 * @brief Item de um Plano de Treino
 */
typedef struct {
    int exerciseId;
    int series;
    int repetitions;
    double weight;
} PlanItem;

/**
 * @brief Dados de um Plano de Treino reutilizavel
 */
typedef struct {
    int id;
    char name[MAX_PLAN_NAME];
    WorkoutFocus focus;
    int ptId;
    Date creationDate;
    EntityStatus status;
    PlanItem *items;
    int itemCount;
} WorkoutPlan;

/**
 * @brief Comentario associado a um item de plano atribuido
 */
typedef struct {
    char text[MAX_COMMENT_LEN];
    Date date;
} ItemComment;

/**
 * @brief Comentarios de um item especifico numa atribuicao
 */
typedef struct {
    int itemIndex;
    ItemComment *comments;
    int commentCount;
} AssignedItemFeedback;

/**
 * @brief Dados de uma Atribuicao de Plano a Cliente
 */
typedef struct {
    int id;
    int clientId;
    int planId;
    Date assignmentDate;
    Date startDate;
    AssignmentStatus status;
    AssignedItemFeedback *feedbacks;
    int feedbackCount;
} PlanAssignment;

/**
 * @brief Dados de uma Mensalidade e pagamento
 */
typedef struct {
    int id;
    int clientId;
    int refMonth;
    int refYear;
    double amount;
    Date paymentDate;
    int hasPaymentDate;
    PaymentStatus status;
} Payment;

/**
 * @brief Estrutura principal de gestao de ginásio
 */
typedef struct {
    PersonalTrainer *pts;
    int ptCount;
    int nextPtId;

    Client *clients;
    int clientCount;
    int nextClientId;

    PhysicalAssessment *assessments;
    int assessmentCount;
    int nextAssessmentId;

    Exercise *exercises;
    int exerciseCount;
    int nextExerciseId;

    WorkoutPlan *plans;
    int planCount;
    int nextPlanId;

    PlanAssignment *assignments;
    int assignmentCount;
    int nextAssignmentId;

    Payment *payments;
    int paymentCount;
    int nextPaymentId;
} GymSystem;






#endif //TRABALHO_GRUPO_TYPES_H
