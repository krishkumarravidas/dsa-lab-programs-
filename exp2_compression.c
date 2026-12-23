#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node { char ch; int freq; struct Node *l, *r; };
char codes[256][50];

struct Node *newNode(char ch, int f, struct Node *l, struct Node *r) {
    struct Node *n = malloc(sizeof(struct Node));
    n->ch = ch; n->freq = f; n->l = l; n->r = r;
    return n;
}

struct Node *removeMin(struct Node *a[], int *size) {
    int m = 0;
    for (int i = 1; i < *size; i++)
        if (a[i]->freq < a[m]->freq) m = i;
    struct Node *t = a[m];
    a[m] = a[--(*size)];
    return t;
}

void makeCodes(struct Node *t, char code[], int d) {
    if (!t->l) { code[d] = '\0'; strcpy(codes[(unsigned char)t->ch], d ? code : "0"); return; }
    code[d] = '0'; makeCodes(t->l, code, d + 1);
    code[d] = '1'; makeCodes(t->r, code, d + 1);
}

int main() {
    char text[500], code[50];
    int freq[256] = {0}, size = 0, bits = 0, rle = 0;
    struct Node *a[256];
    printf("Enter text: ");
    fgets(text, 500, stdin);
    text[strcspn(text, "\n")] = '\0';
    int n = strlen(text);
    for (int i = 0; i < n; i++) freq[(unsigned char)text[i]]++;
    for (int i = 0; i < 256; i++)
        if (freq[i]) a[size++] = newNode(i, freq[i], NULL, NULL);
    while (size > 1) {
        struct Node *x = removeMin(a, &size), *y = removeMin(a, &size);
        a[size++] = newNode(0, x->freq + y->freq, x, y);
    }
    makeCodes(a[0], code, 0);
    printf("\nHuffman codes:\n");
    for (int i = 0; i < 256; i++)
        if (freq[i]) printf("'%c' : %s\n", i, codes[i]);
    printf("\nCompressed bits: ");
    for (int i = 0; i < n; i++) {
        printf("%s", codes[(unsigned char)text[i]]);
        bits += strlen(codes[(unsigned char)text[i]]);
    }
    for (int i = 0; i < n; i++)
        if (i == 0 || text[i] != text[i - 1]) rle += 2;
    int huff = (bits + 7) / 8;
    printf("\n\nOriginal size : %d bytes\n", n);
    printf("Huffman       : %d bytes (ratio %.2f)\n", huff, (float)n / huff);
    printf("Run-length    : %d bytes (ratio %.2f)\n", rle, (float)n / rle);
    return 0;
}
