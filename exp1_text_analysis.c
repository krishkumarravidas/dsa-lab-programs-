#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 1009
#define LEN 50

struct Node {
    char word[LEN];
    int count;
    struct Node *next;
};

struct Node *table[SIZE];
int unique = 0;

const char *stopWords[] = {"the", "is", "and", "a", "an", "of", "to", "in",
                           "on", "for", "it", "that", "this", "are", "was", "with"};

int isStopWord(const char *w) {
    int n = sizeof(stopWords) / sizeof(stopWords[0]);
    for (int i = 0; i < n; i++)
        if (strcmp(w, stopWords[i]) == 0)
            return 1;
    return 0;
}

unsigned int hash(const char *w) {
    unsigned int h = 0;
    while (*w)
        h = h * 31 + (unsigned char)*w++;
    return h % SIZE;
}

void insert(const char *w) {
    unsigned int h = hash(w);
    for (struct Node *p = table[h]; p != NULL; p = p->next) {
        if (strcmp(p->word, w) == 0) {
            p->count++;
            return;
        }
    }
    struct Node *node = malloc(sizeof(struct Node));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    strcpy(node->word, w);
    node->count = 1;
    node->next = table[h];
    table[h] = node;
    unique++;
}

int compare(const void *a, const void *b) {
    const struct Node *x = *(struct Node *const *)a;
    const struct Node *y = *(struct Node *const *)b;
    if (x->count != y->count)
        return y->count - x->count;
    return strcmp(x->word, y->word);
}

int main() {
    char fileName[100], word[LEN];
    int c, len = 0, topN;

    printf("Enter file name: ");
    if (scanf("%99s", fileName) != 1)
        return 1;

    FILE *fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Cannot open file\n");
        return 1;
    }

    do {
        c = fgetc(fp);
        if (c != EOF && isalpha(c)) {
            if (len < LEN - 1)
                word[len++] = tolower(c);
        } else if (len > 0) {
            word[len] = '\0';
            if (!isStopWord(word))
                insert(word);
            len = 0;
        }
    } while (c != EOF);
    fclose(fp);

    if (unique == 0) {
        printf("No words found\n");
        return 0;
    }

    struct Node **list = malloc(unique * sizeof(struct Node *));
    if (list == NULL)
        return 1;
    int k = 0;
    for (int i = 0; i < SIZE; i++)
        for (struct Node *p = table[i]; p != NULL; p = p->next)
            list[k++] = p;

    qsort(list, unique, sizeof(struct Node *), compare);

    printf("How many top words: ");
    if (scanf("%d", &topN) != 1)
        return 1;

    printf("\nWord            Frequency\n");
    for (int i = 0; i < topN && i < unique; i++)
        printf("%-15s %d\n", list[i]->word, list[i]->count);

    for (int i = 0; i < unique; i++)
        free(list[i]);
    free(list);
    return 0;
}
