#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX 256
#define MAX_IDENTIFIERS 512
#define MAX_USAGE_LINES 256

// keywords to ignore
const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if", "inline",
    "int", "long", "register", "restrict", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while", "_Bool", "_Complex", "_Imaginary", "FILE", "bool"};
int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

typedef struct
{
    char name[MAX];
    int defined_line;
    int used_lines[MAX_USAGE_LINES];
    int use_count;
} Identifier;

Identifier identifiers[MAX_IDENTIFIERS];
int id_count = 0;

//  Check if a word is a keyword
bool isKeyword(const char *word)
{
    for (int i = 0; i < keyword_count; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return true;
    }
    return false;
}

// Check if a word is already stored
int findIdentifier(const char *word)
{
    for (int i = 0; i < id_count; i++)
    {
        if (strcmp(identifiers[i].name, word) == 0)
            return i;
    }
    return -1;
}

//  Add a new identifier
void addIdentifier(const char *word, int line)
{
    int idx = findIdentifier(word);
    if (idx == -1)
    {
        strcpy(identifiers[id_count].name, word);
        identifiers[id_count].defined_line = line;
        identifiers[id_count].use_count = 0;
        id_count++;
    }
}

//  Add usage line number
void addUsage(const char *word, int line)
{
    int idx = findIdentifier(word);
    if (idx != -1)
    {
        // avoid duplicate line numbers
        if (identifiers[idx].use_count == 0 ||
            identifiers[idx].used_lines[identifiers[idx].use_count - 1] != line)
        {
            identifiers[idx].used_lines[identifiers[idx].use_count++] = line;
        }
    }
}

// Check if valid identifier name
bool isIdentifierChar(char c)
{
    return (isalnum(c) || c == '_');
}

int main()
{
    char filename[MAX];
    printf("Enter C program filename to analyze: ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error: Cannot open file %s\n", filename);
        return 1;
    }

    char word[MAX];
    int c, i = 0;
    int line_no = 1;
    bool definition_mode = false;
    char prev_word[MAX] = "";

    while ((c = fgetc(fp)) != EOF)
    {
        // Count line numbers
        if (c == '\n')
        {
            line_no++;
        }

        // Build a word
        if (isIdentifierChar(c))
        {
            word[i++] = c;
        }
        else
        {
            if (i > 0)
            {
                word[i] = '\0';
                i = 0;

                // Skip keywords
                if (isKeyword(word))
                {
                    strcpy(prev_word, word);
                    definition_mode = true; // keyword seen
                }
                else
                {

                    if (definition_mode && isalpha(word[0]))
                    {
                        addIdentifier(word, line_no);
                        definition_mode = false;
                    }
                    else
                    {

                        addUsage(word, line_no);
                    }
                    strcpy(prev_word, word);
                }
            }

            if (c == ';' || c == '{' || c == '}')
                definition_mode = false;
        }
    }

    fclose(fp);

    printf("\n---------------------------------------------\n");
    printf("%-20s %-10s %-20s\n", "Identifier", "Defined", "Used (Lines)");
    printf("---------------------------------------------\n");

    for (int j = 0; j < id_count; j++)
    {
        printf("%-20s %-10d ", identifiers[j].name, identifiers[j].defined_line);
        if (identifiers[j].use_count == 0)
        {
            printf("-");
        }
        else
        {
            for (int k = 0; k < identifiers[j].use_count; k++)
            {
                printf("%d ", identifiers[j].used_lines[k]);
            }
        }
        printf("\n");
    }

    printf("---------------------------------------------\n");
    printf("Total identifiers: %d\n", id_count);

    return 0;
}
