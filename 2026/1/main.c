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

void get_top_3(HashMap *map, const char *top_keys[3]) {
    Entry *top[3] = {NULL, NULL, NULL};

    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *curr = map->buckets[i];
        while (curr != NULL) {
            int val = curr->value;

            // Compare against current top 3 and shift down as needed
            if (top[0] == NULL || val > top[0]->value) {
                top[2] = top[1];
                top[1] = top[0];
                top[0] = curr;
            } else if (top[1] == NULL || val > top[1]->value) {
                top[2] = top[1];
                top[1] = curr;
            } else if (top[2] == NULL || val > top[2]->value) {
                top[2] = curr;
            }
            curr = curr->next;
        }
    }

    for (int i = 0; i < 3; i++) {
        top_keys[i] = (top[i] != NULL) ? top[i]->key : NULL;
    }

}

void get_bottom_3(HashMap *map, const char *bottom_keys[3]) {
    Entry *bottom[3] = {NULL, NULL, NULL};

    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *curr = map->buckets[i];
        while (curr != NULL) {
            int val = curr->value;

            // Compare against current top 3 and shift down as needed
            if (bottom[0] == NULL || val < bottom[0]->value) {
                bottom[2] = bottom[1];
                bottom[1] = bottom[0];
                bottom[0] = curr;
            } else if (bottom[1] == NULL || val < bottom[1]->value) {
                bottom[2] = bottom[1];
                bottom[1] = curr;
            } else if (bottom[2] == NULL || val < bottom[2]->value) {
                bottom[2] = curr;
            }
            curr = curr->next;
        }
    }

    for (int i = 0; i < 3; i++) {
        bottom_keys[i] = (bottom[i] != NULL) ? bottom[i]->key : NULL;
    }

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
    FILE *fp;
    char s[1024];
    HashMap *map = create_map();

    fp = fopen("input.txt", "r");

    while (fgets(s, sizeof s, fp) != NULL)
        map_increment(map, s);

    fclose(fp);

    const char *top_keys[3];
    get_top_3(map, top_keys);

    long prod = 1;
    char *endptr;
    for (int i = 0; i < 3; i++) {
        if (top_keys[i] != NULL) {
            printf("#%d: %s", i + 1, top_keys[i]);
            prod *= strtol(top_keys[i], &endptr, 10);
        }
    }
    printf("Part I: %ld\n", prod);

    const char *bottom_keys[3];
    get_bottom_3(map, bottom_keys);

    prod = 1;
    for (int i = 0; i < 3; i++) {
        if (bottom_keys[i] != NULL) {
            printf("#%d: %s", i + 1, bottom_keys[i]);
            prod *= strtol(bottom_keys[i], &endptr, 10);
        }
    }
    printf("Part II: %ld\n", prod);

    free_map(map);

    return 0;
}
