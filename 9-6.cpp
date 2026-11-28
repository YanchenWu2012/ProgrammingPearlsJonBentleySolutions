#include <stdio.h>

int my_isdigit(int c) {
    return (c >= '0' && c <= '9');
}

int my_isupper(int c) {
    return (c >= 'A' && c <= 'Z');
}

int my_islower(int c) {
    return (c >= 'a' && c <= 'z');
}

int main(void) {
    char test_chars[] = { '5', 'A', 'z', '@' };
    int count = sizeof(test_chars) / sizeof(test_chars[0]);

    for (int i = 0; i < count; i++) {
        char ch = test_chars[i];
        printf("Character '%c': isdigit=%d, isupper=%d, islower=%d\n",
            ch, my_isdigit(ch), my_isupper(ch), my_islower(ch));
    }

    return 0;
}
