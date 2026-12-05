//
// Created by leand on 05/12/2026.
//

#ifndef TRABALHO_GRUPO_TYPES_H
#define TRABALHO_GRUPO_TYPES_H


/**
 * @file types.h
 * @brief Definicao de constantes, enumeracoes e estruturas do sistema de gestao de ginasio.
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
 * @brief Representa uma data de calendario.
 */
typedef struct {
    int day;   /**< Dia do mes */
    int month; /**< Mes do ano */
    int year;  /**< Ano */
} Date;

/**
 * @brief Estado ativo ou inativo de uma entidade.
 */
typedef enum {
    STATUS_INACTIVE = 0, /**< Entidade inativa */
    STATUS_ACTIVE = 1    /**< Entidade ativa */
} EntityStatus;

/**
 * @brief Estado de uma atribuicao de plano de treino.
 */
typedef enum {
    ASSIGN_ACTIVE = 1,    /**< Atribuicao ativa */
    ASSIGN_COMPLETED = 2, /**< Atribuicao concluida */
    ASSIGN_CANCELED = 3   /**< Atribuicao cancelada */
} AssignmentStatus;

/**
 * @brief Estado de pagamento de uma mensalidade.
 */
typedef enum {
    PAY_PAID = 1,    /**< Mensalidade paga */
    PAY_PENDING = 2, /**< Mensalidade pendente */
    PAY_OVERDUE = 3  /**< Mensalidade em atraso */
} PaymentStatus;

/**
 * @brief Grupos musculares do catalogo de exercicios.
 */
typedef enum {
    MG_PEITO = 1, /**< Grupo muscular Peito */
    MG_COSTAS,    /**< Grupo muscular Costas */
    MG_PERNAS,    /**< Grupo muscular Pernas */
    MG_OMBROS,    /**< Grupo muscular Ombros */
    MG_BRACOS,    /**< Grupo muscular Bracos */
    MG_CORE,      /**< Grupo muscular Core */
    MG_CARDIO     /**< Grupo muscular Cardio */
} MuscleGroup;

/**
 * @brief Focos de treino de um plano.
 */
typedef enum {
    FOCUS_PEITO = 1, /**< Foco Peito */
    FOCUS_COSTAS,    /**< Foco Costas */
    FOCUS_PERNAS,    /**< Foco Pernas */
    FOCUS_OMBROS,    /**< Foco Ombros */
    FOCUS_BRACOS,    /**< Foco Bracos */
    FOCUS_FULL_BODY, /**< Foco Full Body */
    FOCUS_PUSH,      /**< Foco Push */
    FOCUS_PULL,      /**< Foco Pull */
    FOCUS_CARDIO,    /**< Foco Cardio */
    FOCUS_CORE       /**< Foco Core */
} WorkoutFocus;

/**
 * @brief Dados de um Personal Trainer.
 */
typedef struct {
    int id;                                /**< Identificador unico sequencial */
    char name[MAX_PT_NAME];                /**< Nome do PT */
    char specialties[MAX_SPECIALTIES_LEN]; /**< Especialidades */
    Date admissionDate;                    /**< Data de admissao */
    EntityStatus status;                   /**< Estado do PT */
} PersonalTrainer;

/**
 * @brief Dados de contacto de um cliente.
 */
typedef struct {
    char email[MAX_EMAIL_LEN]; /**< E-mail do cliente */
    char phone[MAX_PHONE_LEN]; /**< Telefone do cliente */
} Contact;

/**
 * @brief Dados de um Cliente.
 */
typedef struct {
    int id;                        /**< Identificador unico sequencial */
    char name[MAX_CLIENT_NAME];    /**< Nome do cliente */
    Date birthDate;                /**< Data de nascimento */
    Contact contact;               /**< Contacto do cliente */
    Date registrationDate;         /**< Data de inscricao */
    EntityStatus status;           /**< Estado do cliente */
    int ptId;                      /**< ID do PT atribuido */
} Client;

/**
 * @brief Dados de uma Avaliacao Fisica.
 */
typedef struct {
    int id;                    /**< Identificador unico sequencial */
    int clientId;              /**< ID do cliente */
    Date assessmentDate;       /**< Data da avaliacao */
    double weight;             /**< Peso em kg */
    double height;             /**< Altura em metros */
    double waterPct;           /**< Percentagem de agua */
    double bodyFatPct;         /**< Percentagem de massa gorda */
    double leanMassPct;        /**< Percentagem de massa magra */
    double bmi;                /**< Indice de massa corporal */
    char notes[MAX_NOTES_LEN]; /**< Observacoes */
} PhysicalAssessment;

/**
 * @brief Dados de um Exercicio do catalogo.
 */
typedef struct {
    int id;                             /**< Identificador unico sequencial */
    char name[MAX_EXERCISE_NAME];       /**< Nome do exercicio */
    MuscleGroup muscleGroup;            /**< Grupo muscular */
    char equipment[MAX_EQUIPMENT_NAME]; /**< Equipamento necessario */
    EntityStatus status;                /**< Estado do exercicio */
} Exercise;

/**
 * @brief Item de um Plano de Treino.
 */
typedef struct {
    int exerciseId;  /**< ID do exercicio */
    int series;      /**< Numero de series */
    int repetitions; /**< Numero de repeticoes */
    double weight;   /**< Carga em kg */
} PlanItem;

/**
 * @brief Dados de um Plano de Treino reutilizavel.
 */
typedef struct {
    int id;                   /**< Identificador unico sequencial */
    char name[MAX_PLAN_NAME]; /**< Nome do plano */
    WorkoutFocus focus;       /**< Foco do plano */
    int ptId;                 /**< ID do PT criador */
    Date creationDate;        /**< Data de criacao */
    EntityStatus status;      /**< Estado do plano */
    PlanItem *items;          /**< Itens do plano */
    int itemCount;            /**< Quantidade de itens */
} WorkoutPlan;

/**
 * @brief Comentario associado a um item de plano atribuido.
 */
typedef struct {
    char text[MAX_COMMENT_LEN]; /**< Texto do comentario */
    Date date;                  /**< Data do comentario */
} ItemComment;

/**
 * @brief Comentarios de um item especifico numa atribuicao.
 */
typedef struct {
    int itemIndex;         /**< Indice do item no plano */
    ItemComment *comments; /**< Lista dinamica de comentarios */
    int commentCount;      /**< Numero de comentarios */
} AssignedItemFeedback;

/**
 * @brief Dados de uma Atribuicao de Plano a Cliente.
 */
typedef struct {
    int id;                            /**< Identificador unico sequencial */
    int clientId;                      /**< ID do cliente */
    int planId;                        /**< ID do plano de treino */
    Date assignmentDate;               /**< Data de atribuicao */
    Date startDate;                    /**< Data de inicio */
    AssignmentStatus status;           /**< Estado da atribuicao */
    AssignedItemFeedback *feedbacks; /**< Feedbacks por item */
    int feedbackCount;                 /**< Numero de itens com feedback */
} PlanAssignment;

/**
 * @brief Dados de uma Mensalidade / Pagamento.
 */
typedef struct {
    int id;              /**< Identificador unico sequencial */
    int clientId;        /**< ID do cliente */
    int refMonth;        /**< Mes de referencia */
    int refYear;         /**< Ano de referencia */
    double amount;       /**< Valor em EUR */
    Date paymentDate;    /**< Data de pagamento */
    int hasPaymentDate;  /**< Flag de data de pagamento existente */
    PaymentStatus status; /**< Estado do pagamento */
} Payment;




#endif //TRABALHO_GRUPO_TYPES_H
