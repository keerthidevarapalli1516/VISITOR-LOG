#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct Visitor {
    int  id;
    char name[40];
    char purpose[40];
    char meet[40];
    char in_time[6];
    char out_time[6];
    int  inside;
};

struct Visitor v[MAX];
int count = 0;

const char *blocked[] = {"ravi kumar", "john doe", "unknown person"};
int blockedCount = 3;

void toLowerStr(const char *src, char *dst) {
    int i;
    for (i = 0; src[i]; i++) dst[i] = tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

int isBlocked(const char *name) {
    char low[40];
    toLowerStr(name, low);
    for (int i = 0; i < blockedCount; i++)
        if (strcmp(low, blocked[i]) == 0) return 1;
    return 0;
}

void addVisitor(void) {
    struct Visitor t;
    printf("Name: ");              scanf(" %39[^\n]", t.name);
    if (isBlocked(t.name)) {
        printf("ACCESS DENIED: %s is blocked!\n", t.name);
        return;
    }
    printf("Purpose: ");           scanf(" %39[^\n]", t.purpose);
    printf("Person to meet: ");    scanf(" %39[^\n]", t.meet);
    printf("In time (HH:MM): ");   scanf("%5s", t.in_time);
    t.id = count + 1;
    t.inside = 1;
    strcpy(t.out_time, "--:--");
    v[count++] = t;
    printf("Visitor #%d entered.\n", t.id);
}

void checkOut(void) {
    int id;
    printf("Visitor ID: "); scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (v[i].id == id && v[i].inside) {
            printf("Out time (HH:MM): "); scanf("%5s", v[i].out_time);
            v[i].inside = 0;
            printf("%s checked out.\n", v[i].name);
            return;
        }
    }
    printf("No such visitor inside.\n");
}

void showInside(void) {
    int found = 0;
    printf("\n--- Currently Inside Campus ---\n");
    for (int i = 0; i < count; i++)
        if (v[i].inside) {
            printf("#%d %s | %s | %s | %s\n",
                v[i].id, v[i].name, v[i].purpose, v[i].meet, v[i].in_time);
            found = 1;
        }
    if (!found) printf("No visitors inside.\n");
}

void saveToFile(void) {
    FILE *fp = fopen("visitors.txt", "w");
    if (fp == NULL) { printf("File error!\n"); return; }
    for (int i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%s,%s,%s,%s\n", v[i].id, v[i].name,
                v[i].purpose, v[i].meet, v[i].in_time, v[i].out_time);
    fclose(fp);
    printf("Log saved to visitors.txt\n");
}

int main(void) {
    int ch;
    do {
        printf("\n1.Add 2.Check-out 3.Inside 4.Save&Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) addVisitor();
        else if (ch == 2) checkOut();
        else if (ch == 3) showInside();
    } while (ch != 4);
    saveToFile();
    return 0;
}