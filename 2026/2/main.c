#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h> // technically not needed in C23 but the import prevents a red squiggly in vscode

#define TABLE_SIZE 1000

typedef struct Entry {
    char *key;
    int value;
    struct Entry *next;
} Entry;

typedef struct {
    Entry *buckets[TABLE_SIZE];
} HashMap;

unsigned int hash(const char *key) {
    unsigned long hash = 5381;
    int c;
    while ((c = *key++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TABLE_SIZE;
}

HashMap* create_map() {
    HashMap *map = malloc(sizeof(HashMap));
    for (int i = 0; i < TABLE_SIZE; i++) {
        map->buckets[i] = NULL;
    }
    return map;
}

void map_set(HashMap *map, const char *key, int value) {
    unsigned int index = hash(key);
    Entry *curr = map->buckets[index];

    // Update value if key already exists
    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            curr->value = value;
            return;
        }
        curr = curr->next;
    }

    // Insert new entry at the head of the bucket
    Entry *new_entry = malloc(sizeof(Entry));
    new_entry->key = strdup(key);
    new_entry->value = value;
    new_entry->next = map->buckets[index];
    map->buckets[index] = new_entry;
}

void map_increment(HashMap *map, const char *key) {
    unsigned int index = hash(key);
    Entry *curr = map->buckets[index];

    // Increment value if key already exists
    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            curr->value += 1;
            return;
        }
        curr = curr->next;
    }

    // Insert new entry at the head of the bucket
    Entry *new_entry = malloc(sizeof(Entry));
    new_entry->key = strdup(key);
    new_entry->value = 1;
    new_entry->next = map->buckets[index];
    map->buckets[index] = new_entry;
}

int map_get(HashMap *map, const char *key, int *out_value) {
    unsigned int index = hash(key);
    Entry *curr = map->buckets[index];

    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            *out_value = curr->value;
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

void free_map(HashMap *map) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *curr = map->buckets[i];
        while (curr != NULL) {
            Entry *temp = curr;
            curr = curr->next;
            free(temp->key);
            free(temp);
        }
    }
    free(map);
}

int main(void)
{
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) return 1;

    char s[2048];
    if (fgets(s, sizeof(s), fp) == NULL) {
        fclose(fp);
        return 1;
    }
    fclose(fp);
    printf("Program:\n%s\n", s);

    HashMap *steps = create_map();
    const char *keys[] = { "r", "o", "y", "g", "b", "v" };
    for (int i = 0; i < 6; i++) {
        map_set(steps, keys[i], i);
    }

    int pointer = 0;
    int distance = 0;
    int index;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '\n' || s[i] == '\r') continue;

        char buf[2] = { s[i], '\0' };
        if (map_get(steps, buf, &index)) {
            if (index == pointer) {
                distance += 6;
            } else if (index < pointer) {
                distance = distance + (6 - pointer) + index;
                pointer = index;
            } else {
                distance = distance + (index - pointer);
                pointer = index;
            }
        } 
    }

    printf("Part I: %d\n", distance);

    printf("Part II: %d\n", distance);

    free_map(steps);

    return 0;
}
