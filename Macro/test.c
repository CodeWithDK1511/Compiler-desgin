#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char macroNames[MAX][MAX];
char macroValues[MAX][MAX];
int n = 0;

void processLine(char line[], FILE *out)
{
    if (strncmp(line, "#define", 7) == 0)
    {
        char name[MAX], value[MAX];
        sscanf(line + 8, "%s %[^\n]", name, value);  // extract macro name and value
        strcpy(macroNames[n], name);
        strcpy(macroValues[n], value);
        n++;
        return;
    }

    // Expand macros in this line
    char word[MAX];
    int i = 0;

    while (line[i] != '\0')
    {
        if (isalnum(line[i]) || line[i] == '_')
        {
            int j = 0;
            while (isalnum(line[i]) || line[i] == '_')
                word[j++] = line[i++];
            word[j] = '\0';

            int found = 0;
            for (int k = 0; k < n; k++)
            {
                if (strcmp(word, macroNames[k]) == 0)
                {
                    fprintf(out, "%s", macroValues[k]);
                    found = 1;
                    break;
                }
            }
            if (!found)
                fprintf(out, "%s", word);
        }
        else
        {
            fputc(line[i], out);
            i++;
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }

    FILE *in = fopen(argv[1], "r");
    if (!in)
    {
        perror("Error opening input file");
        return 1;
    }

    FILE *out = fopen("output.c", "w");
    if (!out)
    {
        perror("Error creating output file");
        return 1;
    }

    char line[MAX];
    while (fgets(line, MAX, in))
    {
        processLine(line, out);
        fputc('\n', out);
    }

    fclose(in);
    fclose(out);
    printf("Macro expansion complete! Output saved in output.c\n");
    return 0;
}
