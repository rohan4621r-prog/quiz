#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_LEN 256
#define MAX_OPTIONS 4
#define FILENAME "questions.txt"
#define SCORES_FILE "scores.txt"

// ─── Data Structure ───────────────────────────────────────────────────────────

typedef struct {
    char question[MAX_LEN];
    char options[MAX_OPTIONS][MAX_LEN];
    int  correct; // 1–4
} Question;

// ─── Save Questions to File ───────────────────────────────────────────────────

void saveQuestions(Question q[], int n) {
    FILE *fp = fopen(FILENAME, "w");
    if (!fp) { printf("Error saving questions.\n"); return; }

    fprintf(fp, "%d\n", n);
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s\n", q[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++)
            fprintf(fp, "%s\n", q[i].options[j]);
        fprintf(fp, "%d\n", q[i].correct);
    }
    fclose(fp);
    printf("Questions saved to '%s'.\n", FILENAME);
}

// ─── Load Questions from File ─────────────────────────────────────────────────

int loadQuestions(Question q[]) {
    FILE *fp = fopen(FILENAME, "r");
    if (!fp) return 0;

    int n = 0;
    fscanf(fp, "%d\n", &n);
    for (int i = 0; i < n; i++) {
        fgets(q[i].question, MAX_LEN, fp);
        q[i].question[strcspn(q[i].question, "\n")] = '\0';

        for (int j = 0; j < MAX_OPTIONS; j++) {
            fgets(q[i].options[j], MAX_LEN, fp);
            q[i].options[j][strcspn(q[i].options[j], "\n")] = '\0';
        }
        fscanf(fp, "%d\n", &q[i].correct);
    }
    fclose(fp);
    return n;
}

// ─── Add Questions Manually ───────────────────────────────────────────────────

int addQuestions(Question q[], int current) {
    int count;
    printf("How many questions do you want to add? ");
    scanf("%d", &count);
    getchar();

    for (int i = 0; i < count; i++) {
        int idx = current + i;
        printf("\nQuestion %d: ", idx + 1);
        fgets(q[idx].question, MAX_LEN, stdin);
        q[idx].question[strcspn(q[idx].question, "\n")] = '\0';

        char labels[] = {'A', 'B', 'C', 'D'};
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("  Option %c: ", labels[j]);
            fgets(q[idx].options[j], MAX_LEN, stdin);
            q[idx].options[j][strcspn(q[idx].options[j], "\n")] = '\0';
        }

        printf("  Correct option (1=A, 2=B, 3=C, 4=D): ");
        scanf("%d", &q[idx].correct);
        getchar();
    }
    return current + count;
}

// ─── Display All Questions (Admin View) ──────────────────────────────────────

void viewQuestions(Question q[], int n) {
    if (n == 0) { printf("No questions available.\n"); return; }
    char labels[] = {'A', 'B', 'C', 'D'};
    for (int i = 0; i < n; i++) {
        printf("\nQ%d: %s\n", i + 1, q[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++)
            printf("  %c) %s\n", labels[j], q[i].options[j]);
        printf("  Correct Answer: %c\n", labels[q[i].correct - 1]);
    }
}

// ─── Save Score to File ───────────────────────────────────────────────────────

void saveScore(const char *name, int score, int total) {
    FILE *fp = fopen(SCORES_FILE, "a");
    if (!fp) return;
    fprintf(fp, "Name: %-20s Score: %d / %d\n", name, score, total);
    fclose(fp);
}

// ─── View Score History ───────────────────────────────────────────────────────

void viewScores() {
    FILE *fp = fopen(SCORES_FILE, "r");
    if (!fp) { printf("No score records found.\n"); return; }

    printf("\n===== Score History =====\n");
    char line[256];
    while (fgets(line, sizeof(line), fp))
        printf("%s", line);
    fclose(fp);
}

// ─── Conduct the Quiz ─────────────────────────────────────────────────────────

void startQuiz(Question q[], int n) {
    if (n == 0) { printf("No questions available. Please add questions first.\n"); return; }

    char name[100];
    printf("\nEnter your name: ");
    getchar();
    fgets(name, 100, stdin);
    name[strcspn(name, "\n")] = '\0';

    int score = 0;

    printf("\n===== Quiz Started =====\n");
    printf("Total Questions: %d\n\n", n);

    for (int i = 0; i < n; i++) {
        printf("Q%d: %s\n", i + 1, q[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++)
            printf("  %d) %s\n", j + 1, q[i].options[j]);

        int ans;
        printf("Your answer (1-4): ");
        scanf("%d", &ans);

        if (ans == q[i].correct) {
            printf("  Correct!\n\n");
            score++;
        } else {
            printf("  Wrong! Correct answer: %d) %s\n\n",
                   q[i].correct, q[i].options[q[i].correct - 1]);
        }
    }

    // ── Result Summary ──
    printf("================================\n");
    printf("  Quiz Completed!\n");
    printf("  Name  : %s\n", name);
    printf("  Score : %d / %d\n", score, n);
    printf("  Grade : ");

    float percent = (float)score / n * 100;
    if      (percent >= 90) printf("A+ (Excellent!)\n");
    else if (percent >= 75) printf("A  (Very Good)\n");
    else if (percent >= 60) printf("B  (Good)\n");
    else if (percent >= 40) printf("C  (Average)\n");
    else                    printf("F  (Needs Improvement)\n");
    printf("================================\n");

    saveScore(name, score, n);
    printf("Score saved to '%s'.\n", SCORES_FILE);
}

// ─── Main Menu ────────────────────────────────────────────────────────────────

int main() {
    Question questions[MAX_QUESTIONS];
    int total = loadQuestions(questions);

    if (total > 0)
        printf("Loaded %d question(s) from '%s'.\n", total, FILENAME);
    else {
        // Seed with default questions on first run
        strcpy(questions[0].question, "What does CPU stand for?");
        strcpy(questions[0].options[0], "Central Process Unit");
        strcpy(questions[0].options[1], "Central Processing Unit");
        strcpy(questions[0].options[2], "Computer Personal Unit");
        strcpy(questions[0].options[3], "Core Processing Unit");
        questions[0].correct = 2;

        strcpy(questions[1].question, "Which symbol is used for single-line comments in C?");
        strcpy(questions[1].options[0], "##");
        strcpy(questions[1].options[1], "//");
        strcpy(questions[1].options[2], "**");
        strcpy(questions[1].options[3], "$$");
        questions[1].correct = 2;

        strcpy(questions[2].question, "What is the size of int in C (32-bit system)?");
        strcpy(questions[2].options[0], "1 byte");
        strcpy(questions[2].options[1], "2 bytes");
        strcpy(questions[2].options[2], "4 bytes");
        strcpy(questions[2].options[3], "8 bytes");
        questions[2].correct = 3;

        total = 3;
        saveQuestions(questions, total);
        printf("Default questions loaded and saved.\n");
    }

    int choice;
    do {
        printf("\n====== Quiz Application ======\n");
        printf("  1. Start Quiz\n");
        printf("  2. Add Questions\n");
        printf("  3. View Questions\n");
        printf("  4. View Score History\n");
        printf("  5. Save & Exit\n");
        printf("==============================\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: startQuiz(questions, total);             break;
            case 2: total = addQuestions(questions, total);  break;
            case 3: viewQuestions(questions, total);         break;
            case 4: viewScores();                            break;
            case 5: saveQuestions(questions, total);
                    printf("Goodbye!\n");                    break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}