#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

int countDistinctChars(const char *str) {
    bool seen[256] = {false};
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        unsigned char val = (unsigned char)str[i];
        if ((!seen[val]) && (str[i] != '?')) {
            seen[val] = true;
            count++;
        }
    }
    return count;
}

int findMinimumMask(const char *str) {
    int min_length = countDistinctChars(str);
    if (min_length == 0) {
        return 1;
    }

    int l = min_length;
    while (true) {
        char mask[l];
        for (int m = 0; m < l; m++) {
            mask[m] = '?';
        }

        bool found = true;
        for (size_t i = 0; str[i] != '\0'; i++) {
            char ch = str[i];
            if (ch != '?') {
                if (mask[i % l] == '?' || mask[i % l] == ch) {
                    mask[i % l] = ch;
                } else {
                    found = false;
                    break;
                }
            }
        }

        if (found) {
            return l;
        }
        l++;
    }
}
    
int main() {

    int total = 0;

    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        perror("Failed to open file");
        return 1;
    }

    char b[2048];
    while (fgets(b, sizeof(b), fp)) {
        b[strcspn(b, "\r\n")] = '\0';
        total = total + findMinimumMask(b); 
    }

    printf("PART I: %i\n", total);

    fseek(fp, 0, SEEK_END);
    long len = ftell(fp);
    rewind(fp);
    char *buf = malloc(len + 1);
    fread(buf, 1, len, fp);
    fclose(fp); 

    // Strip '\r' and '\n' in-place
    char *dst = buf;
    for (long i = 0; i < len; i++) {
        if (buf[i] != '\r' && buf[i] != '\n') {
            *dst++ = buf[i];
        }
    }
    *dst = '\0';

    total = findMinimumMask(buf);
    free(buf);
    
    printf("PART II: %i\n", total);

    return 0;
}
