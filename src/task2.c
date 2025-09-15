#include <stdio.h>
#include <string.h>
#include <time.h>
#include "../include/task2.h"

#define MAX_USERS 100
#define MAX_LOGIN_LEN 7
#define MAX_CMD_LEN 256

typedef struct {
    char login[MAX_LOGIN_LEN];
    int pin;
    int sanctions;
} User;

typedef struct {
    User users[MAX_USERS];
    int user_count;
    User *current_user;
    int user_cmd_count;
} AppState;

User* find_user(AppState *state, const char *login) {
    for (int i = 0; i < state->user_count; i++) {
        if (strcmp(state->users[i].login, login) == 0) {
            return &state->users[i];
        }
    }
    return NULL;
}

void sign_up(AppState *state) {
    char login[MAX_LOGIN_LEN];
    int pin;

    printf("Enter your login (up to 6 characters, latin/digits): ");
    scanf("%6s", login);

    if (find_user(state, login)) {
        printf("This login has already been taken.\n");
        return;
    }

    printf("Enter your PIN (0-100000): ");
    scanf("%d", &pin);

    if (pin < 0 || pin > 100000) {
        printf("Invalid PIN.\n");
        return;
    }
    printf("nigga %d", state->user_count);
    strcpy(state->users[state->user_count].login, login);
    printf("here");
    state->users[state->user_count].pin = pin;
    state->users[state->user_count].sanctions = 0;
    state->user_count++;

    printf("Sign up successful!\n");
}

int sign_in(AppState *state) {
    char login[MAX_LOGIN_LEN];
    int pin;

    printf("Login: ");
    scanf("%6s", login);
    printf("PIN: ");
    scanf("%d", &pin);

    User *u = find_user(state, login);
    if (u && u->pin == pin) {
        state->current_user = u;
        state->user_cmd_count = 0;
        printf("Welcome, %s!\n", u->login);
        return 1;
    }
    printf("Invalid login or PIN.\n");
    return 0;
}

void cmd_time() {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    printf("%02d:%02d:%02d\n", tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec);
}

void cmd_date() {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    printf("%02d:%02d:%04d\n", tm_info->tm_mday, tm_info->tm_mon + 1, 1900 + tm_info->tm_year);
}

void cmd_howmuch(char *datetime, char *flag) {
    struct tm tm_input = {0};
    if (sscanf(datetime, "%d:%d:%d %d:%d:%d",
               &tm_input.tm_mday, &tm_input.tm_mon, &tm_input.tm_year,
               &tm_input.tm_hour, &tm_input.tm_min, &tm_input.tm_sec) != 6) {
        printf("Invalid DateTime format. Required format: dd:MM:yyyy hh:mm:ss\n");
        return;
    }
    tm_input.tm_mon -= 1;
    tm_input.tm_year -= 1900;

    time_t t_input = mktime(&tm_input);
    time_t t_now = time(NULL);

    if (t_input == -1) {
        printf("Unforeseen error. Please restart.\n");
        return;
    }

    double diff = difftime(t_now, t_input);

    if (strcmp(flag, "-s") == 0)        printf("%.0f seconds have passed\n", diff);
    else if (strcmp(flag, "-m") == 0)   printf("%.0f minutes have passed\n", diff / 60.0);
    else if (strcmp(flag, "-h") == 0)   printf("%.2f hours have passed\n", diff / 3600.0);
    else if (strcmp(flag, "-y") == 0)   printf("%.2f years have passed\n", diff / (3600.0 * 24 * 365));
    else                                printf("Invalid flag. Use either -s, -m, -h or -y.\n");
}

void cmd_sanctions(AppState *state, char *username) {
    User *u = find_user(state, username);
    if (!u) {
        printf("User not found.\n");
        return;
    }
    printf("Are you sure? Enter 52: ");
    int check;
    scanf("%d", &check);
    if (check == 52) {
        u->sanctions = 5;
        printf("User %s is only able to run %d commands per session.\n", u->login, u->sanctions);
    } else {
        printf("Incorrect.\n");
    }
}

void shell(AppState *state) {
    char cmd[MAX_CMD_LEN],
         username[MAX_LOGIN_LEN],
         datetime[64],
         flag[8];

    while (1) {
        if (state->current_user->sanctions > 0 && state->user_cmd_count >= state->current_user->sanctions) {
            printf("User %s is not able to run any more commands during current session.\n", state->current_user->login);
            return;
        }

        printf("[%s]$ ", state->current_user->login);
        scanf(" %[^\n]", cmd);

        if (strncmp(cmd, "Time", 4) == 0) cmd_time();

        else if (strncmp(cmd, "Date", 4) == 0)  cmd_date();

        else if (strncmp(cmd, "Howmuch", 7) == 0) {
            if (sscanf(cmd + 8, "%63[0-9: ] %7s", datetime, flag) == 2) cmd_howmuch(datetime, flag);
            else printf("Correct format: Howmuch dd:MM:yyyy hh:mm:ss -s|-m|-h|-y\n");

        } else if (strncmp(cmd, "Logout", 6) == 0) {
            printf("Exiting...\n");
            state->current_user = NULL;
            return;

        } else if (strncmp(cmd, "Sanctions", 9) == 0) {
            if (sscanf(cmd + 10, "%6s", username) == 1) cmd_sanctions(state, username);
            else printf("Correct format: Sanctions <username>\n");

        } else printf("Unknown command.\n");

        state->user_cmd_count++;
    }
}

int task2(int argc, char **argv) {
    int choice;
    AppState state;
    state.user_count = 0;
    state.user_cmd_count = 0;

    while (1) {
        printf("\nMenu\n");
        printf("1. Sign in\n");
        printf("2. Sign up\n");
        printf("0. Exit\n");
        printf("Choose option: ");

        scanf("%d", &choice);

        if (choice == 1) {
            if (sign_in(&state)) {
                shell(&state);
            }
        } else if (choice == 2) {
            sign_up(&state);
        } else if (choice == 0) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}