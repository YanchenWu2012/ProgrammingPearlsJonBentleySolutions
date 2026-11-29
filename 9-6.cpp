#include <stdio.h>
#include <iostream>

bool Uppertable[] =
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1
};

bool Digittable[] =
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1
};

bool Lowertable[] =
{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1
};

#define is_digit(c) (Digittable[c])
#define is_upper(c) (Uppertable[c])
#define is_lower(c) (Lowertable[c])

int main(void) {
    char test_chars[] = { '2', 'A', 'b', '@' };
    int count = sizeof(test_chars) / sizeof(test_chars[0]);

    for (int i = 0; i < count; i++) {
        char ch = test_chars[i];
        printf("Character '%c': isdigit=%d, isupper=%d, islower=%d\n",
            ch, is_digit(ch), is_upper(ch), is_lower(ch));
    }

    return 0;
}
