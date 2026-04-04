#include <stdio.h>
#include <string.h>
#include <ctype.h>


int isPalindrome(char *word){
    int left = 0;
    int right = strlen(word) - 1;

    while (left < right) {
        word[left] = tolower(word[left]);
        word[right] = tolower(word[right]);
        if (word[left] != word[right]) {
            return 0;
        }
        left++;
        right--;
    }
    return 1;

}

void cleanWord(char *word){
    int i, j = 0;
    for (i = 0; word[i] != '\0'; i++) {
        if (isalpha(word[i])) {
            word[j++] = tolower(word[i]);
        }
    }
    word[j] = '\0';
}

void findPalindromes(FILE *file){
    if (file == NULL) {
        printf("Error opening the file.\n");
    }else{
        char word[11];
        while (fscanf(file, "%s", word) == 1) {
            cleanWord(word);
            int len = strlen(word);
            if (len >= 3 && len <= 10) {
                if (isPalindrome(word)) {
                    printf("%s\n", word);
                }
            }
        }
        fclose(file);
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
