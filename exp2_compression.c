#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

struct Node {
    unsigned char ch;
    int freq;
    struct Node *left, *right;
};

char codes[256][256];

struct Node *newNode(unsigned char ch, int freq, struct Node *l, struct Node *r) {
    struct Node *n = malloc(sizeof(struct Node));
    if (n == NULL)
        exit(1);
    n->ch = ch;
    n->freq = freq;
    n->left = l;
    n->right = r;
    return n;
}

/* remove and return the node with the smallest frequency */
struct Node *removeMin(struct Node *list[], int *size) {
    int min = 0;
    for (int i = 1; i < *size; i++)
        if (list[i]->freq < list[min]->freq)
            min = i;
    struct Node *n = list[min];
    list[min] = list[--(*size)];
    return n;
}

void makeCodes(struct Node *root, char code[], int depth) {
    if (!root->left && !root->right) {
        if (depth == 0)
            code[depth++] = '0';
        code[depth] = '\0';
        strcpy(codes[root->ch], code);
        return;
    }
    code[depth] = '0';
    makeCodes(root->left, code, depth + 1);
    code[depth] = '1';
    makeCodes(root->right, code, depth + 1);
}

void freeTree(struct Node *root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int rleSize(const char *s) {
    int size = 0, i = 0, n = strlen(s);
    while (i < n) {
        int run = 1;
        while (i + run < n && s[i + run] == s[i] && run < 255)
            run++;
        size += 2; /* 1 byte character + 1 byte count */
        i += run;
    }
    return size;
}

int main() {
    char text[MAX], code[256];
    char bits[MAX * 16] = "";
    int freq[256] = {0}, size = 0, used = 0, pos = 0;
    struct Node *list[256];

    printf("Enter text: ");
    if (fgets(text, MAX, stdin) == NULL)
        return 1;
    text[strcspn(text, "\n")] = '\0';
    int n = strlen(text);
    if (n == 0) {
        printf("Empty input\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
        freq[(unsigned char)text[i]]++;

    for (int i = 0; i < 256; i++)
        if (freq[i]) {
            list[size++] = newNode(i, freq[i], NULL, NULL);
            used++;
        }

    while (size > 1) {
        struct Node *a = removeMin(list, &size);
        struct Node *b = removeMin(list, &size);
        list[size++] = newNode(0, a->freq + b->freq, a, b);
    }
    struct Node *root = list[0];
    makeCodes(root, code, 0);

    printf("\nHuffman codes:\n");
    for (int i = 0; i < 256; i++)
        if (freq[i])
            printf("'%c' : %s\n", i, codes[i]);

    for (int i = 0; i < n; i++) {
        const char *c = codes[(unsigned char)text[i]];
        strcpy(bits + pos, c);
        pos += strlen(c);
    }
    printf("\nCompressed bits: %s\n", bits);

    printf("Decompressed text: ");
    struct Node *p = root;
    for (int i = 0; i < pos; i++) {
        if (p->left)
            p = (bits[i] == '0') ? p->left : p->right;
        if (!p->left) {
            putchar(p->ch);
            p = root;
        }
    }
    printf("\n");

    int dataBytes = (pos + 7) / 8;
    int tableBytes = used * 5; /* 1 byte character + 4 byte frequency */
    int total = dataBytes + tableBytes;
    int rle = rleSize(text);

    printf("\nOriginal size       : %d bytes\n", n);
    printf("Huffman data only   : %d bytes (ratio %.2f)\n", dataBytes, (float)n / dataBytes);
    printf("Huffman with table  : %d bytes (ratio %.2f)\n", total, (float)n / total);
    printf("Run-length encoding : %d bytes (ratio %.2f)\n", rle, (float)n / rle);
    freeTree(root);
    return 0;
}
