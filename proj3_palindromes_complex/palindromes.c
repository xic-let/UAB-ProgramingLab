#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    const char *accented;
    char plain;
} AccentMap;

AccentMap table[] = {
    {"à", 'a'}, {"á", 'a'}, {"â", 'a'}, {"ã", 'a'},
    {"è", 'e'}, {"é", 'e'}, {"ê", 'e'},
    {"ì", 'i'}, {"í", 'i'}, {"î", 'i'},
    {"ò", 'o'}, {"ó", 'o'}, {"ô", 'o'}, {"õ", 'o'},
    {"ù", 'u'}, {"ú", 'u'}, {"û", 'u'},
    {"ç", 'c'},
    {"À", 'a'}, {"Á", 'a'}, {"Â", 'a'}, {"Ã", 'a'},
    {"È", 'e'}, {"É", 'e'}, {"Ê", 'e'},
    {"Ì", 'i'}, {"Í", 'i'}, {"Î", 'i'},
    {"Ò", 'o'}, {"Ó", 'o'}, {"Ô", 'o'}, {"Õ", 'o'},
    {"Ù", 'u'}, {"Ú", 'u'}, {"Û", 'u'},
    {"Ç", 'c'},
    {NULL, 0}
};

typedef struct {
    int start;
    int end;
} Palindrome;


void cleanText(char *original, char *clean, int *map) {
    int i, j = 0;
    for (i = 0; original[i] != '\0'; i++) {
        if (isalpha((unsigned char)original[i])) {
            clean[j] = tolower(original[i]);
            map[j] = i;
            j++;
        } else {
            int k = 0;
            while (table[k].accented != NULL) {
                int len = strlen(table[k].accented);
                if (strncmp(&original[i], table[k].accented, len) == 0) {
                    clean[j] = table[k].plain;
                    map[j] = i;
                    j++;
                    i += len - 1;
                    break;
                }
                k++;
            }
        }
    }
    clean[j] = '\0';
}

void expandFromCenter(char *clean, int left, int right, int *start, int *end){
    int len =strlen(clean);
    while (left >= 0 && right < len && clean[left] == clean[right]) {
        left--;
        right++;
    }
    *start = left +1;
    *end = right -1;
}

int isContained(Palindrome *found, int count, int i) {
    for (int j = 0; j < count; j++) {
        if (i == j) continue;
        if (found[i].start >= found[j].start && 
            found[i].end <= found[j].end &&
            !(found[i].start == found[j].start && 
              found[i].end == found[j].end)) {
            return 1;
        }
    }
    return 0;
}

void findPalindromes(FILE *file){
    if (file == NULL) {
        printf("Error opening the file.\n");
        return;
    }

    char original[10001];
    int totalText = 0;
    totalText = fread(original, 1, 10000, file);
    original[totalText] = '\0';
    fclose(file);

    char clean[10001];
    int map[10001];
    cleanText(original, clean, map);

    Palindrome found[1000];
    int count = 0;


    for (int i = 0; clean [i] != '\0'; i++){
        int start, end, len;

        //uneven lenght
        expandFromCenter(clean, i, i, &start, &end);
        len = end - start +1;
        if (len >= 3){
            found[count].start = start;
            found[count].end = end;
            count++;
        }

        //even lenght
        expandFromCenter(clean, i, i+1, &start, &end);
        len = end - start +1;
        if (len >= 3){
            found[count].start = start;
            found[count].end = end;
            count++;
        }

    }

    for (int i = 0; i < count; i++){
        if (!isContained(found, count, i)) {
            int origStart = map[found[i].start];
            int origEnd = map[found[i].end];
            printf("%.*s\n", origEnd - origStart + 1, original + origStart);
        }
    }
}

int main(int argc, char *argv[]){
    if (argc < 2) {
        printf("Please verify the file you want to read.\n");
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    findPalindromes(file);
    return 0;
}
