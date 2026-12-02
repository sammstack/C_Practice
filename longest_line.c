#include <stdio.h>
#define MAXLINE 1000    // Maximum input line size

int get_line(char s[], int lim);
void copy(char to[], char from[]);

int main(void)
{
    int len;                // Current line length
    int max;                // Maximum length seen so far
    char line[MAXLINE];     // Current input line
    char longest[MAXLINE];  // Longest line saved here

    max = 0;
    while ((len = get_line(line, MAXLINE)) > 0) {
        if (len > max) {
            max = len;
            copy(longest, line);
        }
    }

    if (max > 0) {          // There was at least one line
        printf("\nLongest line: %s", longest);
    }

    return 0;
}

// get_line: read a line into s, return length
int get_line(char s[], int lim)
{
    int c, i;

    for (i = 0; i < lim - 1 && (c = getchar()) != EOF && c != '>
        s[i] = c;
        ++i;
    }
    s[i] = '\0';
    return i;
}

// copy: copy 'from' into 'to'
void copy(char to[], char from[])
{
    int i = 0;

    while (from[i] != '\0') {
        to[i] = from[i];
        i++;
    }
    to[i] = '\0';
}



