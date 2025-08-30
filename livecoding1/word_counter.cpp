#include <iostream>
#include <fstream>
#include <cstring>

const int MAX_WORDS = 1024;
const int MAX_WORD_LENGTH = 1024;

int my_strcmp(const char* s1, const char* s2) {
    while (((*s1 != '\0') && (*s2 != '\0')) && ((*s1 == *s2) || (*s1 == 32 + *s2) || (*s2 == 32 + *s1))) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

void words_counter(char*& path, int& top) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int frequencies[MAX_WORDS];
    int word_count = 0;

    std::ifstream file(path);

    char word[MAX_WORD_LENGTH];
    while (file >> word) {
        bool found = false;
        for (int i = 0; i < word_count; i++) {
            if (my_strcmp(word, words[i]) == 0) {
                frequencies[i]++;
                found = true;
                break;
            }
        }
        if (!found) {
            strcpy(words[word_count], word);
            frequencies[word_count] = 1;
            word_count++;
            if (word_count == MAX_WORDS) {
                std::cerr << "Error: too many words" << std::endl;
                return;
            }
        }
    }

    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (frequencies[i] < frequencies[j]) {
                char temp[MAX_WORD_LENGTH];
                strcpy(temp, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], temp);
                int temp_freq = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp_freq;
            }
        }
    }
    
    for (int i = 0; i < top; i++) {
        if (frequencies[i] == 0) {
            continue;
        }
        std::cout << words[i] << ": " << frequencies[i] << std::endl;
    }
}
