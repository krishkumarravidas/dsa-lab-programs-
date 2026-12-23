#include <stdio.h>
#include <string.h>
#include <ctype.h>

char words[500][30];
int count[500], n = 0;
char *stop[] = {"the","is","and","a","an","of","to","in","on","for","it","that","this","are","was","with"};

int isStop(char *w) {
    for (int i = 0; i < 16; i++)
        if (strcmp(w, stop[i]) == 0) return 1;
    return 0;
}

void add(char *w) {
    for (int i = 0; i < n; i++)
        if (strcmp(words[i], w) == 0) { count[i]++; return; }
    strcpy(words[n], w);
    count[n++] = 1;
}

int main() {
    char file[50], w[30];
    int top;
    printf("Enter file name: ");
    scanf("%s", file);
    FILE *fp = fopen(file, "r");
    if (fp == NULL) { printf("Cannot open file\n"); return 1; }
    while (fscanf(fp, "%29s", w) == 1) {
        int k = 0;
        for (int i = 0; w[i]; i++)
            if (isalpha(w[i])) w[k++] = tolower(w[i]);
        w[k] = '\0';
        if (k > 0 && !isStop(w)) add(w);
    }
    fclose(fp);
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (count[j] > count[i]) {
                int t = count[i]; count[i] = count[j]; count[j] = t;
                char s[30]; strcpy(s, words[i]); strcpy(words[i], words[j]); strcpy(words[j], s);
            }
    printf("How many top words: ");
    scanf("%d", &top);
    printf("\nWord            Frequency\n");
    for (int i = 0; i < top && i < n; i++)
        printf("%-15s %d\n", words[i], count[i]);
    return 0;
}
