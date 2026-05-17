/*
 * ═══════════════════════════════════════════════════════════════
 *  TODO MINI GAME — game.c
 *  Console version of the Todo Mini Game written in C.
 *  Compile: gcc game.c -o todo_game
 *  Run:     ./todo_game
 * ═══════════════════════════════════════════════════════════════
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ── Constants ──────────────────────────────────────────────── */
#define TOTAL_ROUNDS   5
#define CHOICES_COUNT  3
#define MAX_TASKS      15
#define MAX_TASK_LEN   60

/* ── Task pools ─────────────────────────────────────────────── */
const char *easy_tasks[MAX_TASKS] = {
    "Drink a glass of water",
    "Stretch for 2 minutes",
    "Read 5 pages of a book",
    "Clean your desk",
    "Take a short walk outside",
    "Write down 3 things you are grateful for",
    "Do 10 jumping jacks",
    "Tidy up your room",
    "Reply to one pending message",
    "Make your bed",
    "Listen to a calming song",
    "Take 5 deep breaths",
    "Drink a cup of tea",
    "Step away from screens for 5 min",
    "Write a short journal entry"
};

const char *medium_tasks[MAX_TASKS] = {
    "Study for 20 minutes",
    "Solve 5 coding problems",
    "Meditate for 10 minutes",
    "Read 10 pages of a book",
    "Organize your files",
    "Complete one homework assignment",
    "Watch an educational video",
    "Review your weekly goals",
    "Practice a new skill for 15 min",
    "Summarize what you learned today",
    "Plan tomorrow's schedule",
    "Do 20 push-ups",
    "Solve a logic puzzle",
    "Write a 200-word reflection",
    "Learn 5 new vocabulary words"
};

const char *hard_tasks[MAX_TASKS] = {
    "Study for 45 minutes",
    "Solve 15 coding problems",
    "Workout for 30 minutes",
    "Write your assignment",
    "Complete a mini project",
    "Build a small program from scratch",
    "Revise an entire chapter",
    "Run 3 km without stopping",
    "Read and summarize a research paper",
    "Debug and fix a broken codebase",
    "Complete a timed mock test",
    "Write 500 words of creative writing",
    "Solve 5 algorithm challenges",
    "Record and review a self-study session",
    "Teach someone a concept you learned"
};

/* ── Game state struct ──────────────────────────────────────── */
typedef struct {
    int   difficulty;    /* 0=easy, 1=medium, 2=hard */
    int   lives;
    int   score;
    int   round;
    int   points_per_task;
    int   win_score;
    int   used[MAX_TASKS];  /* tracks used task indices */
    int   used_count;
} GameState;

/* ── Function prototypes ────────────────────────────────────── */
void   clear_screen(void);
void   print_banner(void);
int    choose_difficulty(void);
void   init_game(GameState *g, int diff);
void   pick_tasks(GameState *g, int *out_indices);
void   play_round(GameState *g, const char **pool);
void   show_hud(GameState *g);
void   end_game(GameState *g);

/* ── Helpers ────────────────────────────────────────────────── */
void clear_screen(void) {
    /* Works on Unix/Linux/Mac; use "cls" on Windows */
    printf("\033[H\033[J");
}

void print_banner(void) {
    printf("╔══════════════════════════════════╗\n");
    printf("║       TODO MINI GAME  📋          ║\n");
    printf("╚══════════════════════════════════╝\n\n");
}

/* ── DIFFICULTY SELECTION ───────────────────────────────────── */
int choose_difficulty(void) {
    int choice;
    printf("Select Difficulty:\n");
    printf("  1) Easy   — 5 lives, 10 pts/task, win at 30\n");
    printf("  2) Medium — 4 lives, 15 pts/task, win at 50\n");
    printf("  3) Hard   — 3 lives, 20 pts/task, win at 70\n");
    printf("\nEnter choice (1/2/3): ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3) {
        printf("Invalid input. Defaulting to Easy.\n");
        choice = 1;
    }
    return choice - 1;  /* 0-indexed */
}

/* ── INIT GAME STATE ────────────────────────────────────────── */
void init_game(GameState *g, int diff) {
    g->difficulty = diff;
    g->round      = 0;
    g->score      = 0;
    g->used_count = 0;
    memset(g->used, 0, sizeof(g->used));

    if (diff == 0)      { g->lives = 5; g->points_per_task = 10; g->win_score = 30; }
    else if (diff == 1) { g->lives = 4; g->points_per_task = 15; g->win_score = 50; }
    else                { g->lives = 3; g->points_per_task = 20; g->win_score = 70; }
}

/* ── PICK 3 UNIQUE RANDOM TASKS ─────────────────────────────── */
void pick_tasks(GameState *g, int *out_indices) {
    int available[MAX_TASKS], avail_count = 0;
    int i, j, picked;

    /* Collect indices not yet used */
    for (i = 0; i < MAX_TASKS; i++) {
        if (!g->used[i]) {
            available[avail_count++] = i;
        }
    }

    /* Shuffle available array (Fisher-Yates) */
    for (i = avail_count - 1; i > 0; i--) {
        j = rand() % (i + 1);
        int tmp = available[i];
        available[i] = available[j];
        available[j] = tmp;
    }

    /* Pick first CHOICES_COUNT */
    for (i = 0; i < CHOICES_COUNT && i < avail_count; i++) {
        out_indices[i] = available[i];
    }
}

/* ── SHOW HUD ────────────────────────────────────────────────── */
void show_hud(GameState *g) {
    const char *diff_names[] = { "Easy", "Medium", "Hard" };
    printf("┌─────────────────────────────────┐\n");
    printf("│  Round: %d/%-2d  Score: %-4d  Lives: %d  │\n",
           g->round, TOTAL_ROUNDS, g->score, g->lives);
    printf("│  Difficulty: %-6s              │\n", diff_names[g->difficulty]);
    printf("└─────────────────────────────────┘\n\n");
}

/* ── PLAY ONE ROUND ─────────────────────────────────────────── */
void play_round(GameState *g, const char **pool) {
    int indices[CHOICES_COUNT];
    int choice;

    g->round++;
    clear_screen();
    print_banner();
    show_hud(g);

    printf("Choose a task to complete this round:\n\n");
    pick_tasks(g, indices);

    /* Display task options */
    for (int i = 0; i < CHOICES_COUNT; i++) {
        printf("  %d) %s\n", i + 1, pool[indices[i]]);
    }

    printf("  0) Skip this round (-1 life)\n");
    printf("\nYour choice: ");
    scanf("%d", &choice);

    if (choice == 0) {
        /* Skip */
        g->lives--;
        printf("\n⚡ Round skipped! Lives remaining: %d\n", g->lives);
    } else if (choice >= 1 && choice <= CHOICES_COUNT) {
        /* Complete chosen task */
        int chosen_idx = indices[choice - 1];
        g->used[chosen_idx] = 1;
        g->used_count++;
        g->score += g->points_per_task;
        printf("\n✅ Task completed: \"%s\"\n", pool[chosen_idx]);
        printf("   +%d points! Total score: %d\n", g->points_per_task, g->score);
    } else {
        printf("\nInvalid input. Skipping round. (-1 life)\n");
        g->lives--;
    }

    printf("\nPress Enter to continue...");
    getchar(); getchar();  /* consume newline */
}

/* ── END GAME SCREEN ────────────────────────────────────────── */
void end_game(GameState *g) {
    clear_screen();
    print_banner();

    printf("════════════════════════════════════\n");
    if (g->score >= g->win_score && g->lives > 0) {
        printf("  🎉  YOU WIN!  🎉\n");
        printf("  Great job completing your tasks!\n");
    } else {
        printf("  😢  GAME OVER\n");
        printf("  You did not reach the target score.\n");
    }
    printf("════════════════════════════════════\n\n");
    printf("  Final Score  : %d (target: %d)\n", g->score, g->win_score);
    printf("  Rounds Done  : %d / %d\n", g->round, TOTAL_ROUNDS);
    printf("  Lives Left   : %d\n\n", g->lives < 0 ? 0 : g->lives);
}

/* ── MAIN ───────────────────────────────────────────────────── */
int main(void) {
    srand((unsigned int)time(NULL));

    const char **pools[] = { easy_tasks, medium_tasks, hard_tasks };

    char play_again;

    do {
        clear_screen();
        print_banner();

        int diff = choose_difficulty();

        GameState game;
        init_game(&game, diff);

        const char **pool = pools[diff];

        /* ── Game loop: 5 rounds ── */
        while (game.round < TOTAL_ROUNDS && game.lives > 0) {
            play_round(&game, pool);
        }

        end_game(&game);

        printf("Play again? (y/n): ");
        scanf(" %c", &play_again);

    } while (play_again == 'y' || play_again == 'Y');

    printf("\nThanks for playing! Goodbye 👋\n");
    return 0;
}
