/* The same program as wordcount.kj, in C: the words are split in place, and counted in a hash
   table with open addressing whose keys point into the text. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *key;
    size_t length;
    long count;
} Entry;

static Entry *table;
static size_t capacity = 1 << 14;

static size_t hash(const char *s, size_t length) {
    size_t h = 14695981039346656037UL;
    for (size_t i = 0; i < length; i++) h = (h ^ (unsigned char)s[i]) * 1099511628211UL;
    return h;
}

static void add(const char *word, size_t length) {
    size_t i = hash(word, length) & (capacity - 1);
    while (table[i].key != NULL) {
        if (table[i].length == length && memcmp(table[i].key, word, length) == 0) {
            table[i].count += 1;
            return;
        }
        i = (i + 1) & (capacity - 1);
    }
    table[i].key = word;
    table[i].length = length;
    table[i].count = 1;
}

int main(void) {
    char vocabulary[5000][8];
    for (int i = 0; i < 5000; i++) snprintf(vocabulary[i], sizeof vocabulary[i], "w%d", i * 7919 % 10007);
    size_t size = 0, room = 1 << 24;
    char *text = malloc(room);
    long state = 42;
    for (int n = 0; n < 2000000; n++) {
        state = (state * 1103515245 + 12345) % 2147483648;
        const char *word = vocabulary[state % 5000];
        size_t length = strlen(word);
        if (size + length + 2 > room) {
            room *= 2;
            text = realloc(text, room);
        }
        if (n > 0) text[size++] = ' ';
        memcpy(text + size, word, length);
        size += length;
    }
    table = calloc(capacity, sizeof(Entry));
    size_t start = 0;
    for (size_t i = 0; i <= size; i++) {
        if (i == size || text[i] == ' ') {
            add(text + start, i - start);
            start = i + 1;
        }
    }
    long distinct = 0, most = 0, letters = 0;
    for (size_t i = 0; i < capacity; i++) {
        if (table[i].key == NULL) continue;
        distinct += 1;
        if (table[i].count > most) most = table[i].count;
        letters += (long)table[i].length * table[i].count;
    }
    printf("%ld words, the most common %ld times, %ld letters\n", distinct, most, letters);
    free(table);
    free(text);
    return 0;
}
