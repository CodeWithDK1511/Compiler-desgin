#include <stdio.h>
#include <stdlib.h>

void removecomments(FILE *inputfile, FILE *outputfile)
{
    int ch1, ch2;
    int mul_comm = 0;
    int sing_comm = 0;
    int in_str = 0;
    int in_char = 0;

    ch1 = fgetc(inputfile);

    while (ch1 != EOF)
    {
        if (!mul_comm && !sing_comm)
        {
            // Only treat '/' as comment start when NOT inside string/char
            if (ch1 == '/' && !in_str && !in_char)
            {
                ch2 = fgetc(inputfile);
                if (ch2 == '*')
                {
                    mul_comm = 1;
                }
                else if (ch2 == '/')
                {
                    sing_comm = 1;
                }
                else
                {
                    fputc(ch1, outputfile);
                    ch1 = ch2;
                    continue;
                }
            }
            else
            {
                if (ch1 == '"' && !in_char)
                {
                    in_str = !in_str;
                }
                else if (ch1 == '\'' && !in_str)
                {
                    in_char = !in_char;
                }
                fputc(ch1, outputfile);
            }
        }

        else if (mul_comm)
        {
            if (ch1 == '*')
            {
                ch2 = fgetc(inputfile);
                if (ch2 == '/')
                {
                    mul_comm = 0;
                }
                else
                {
                    ch1 = ch2;
                    continue;
                }
            }
        }
        else if (sing_comm)
        {
            if (ch1 == '\n')
            {
                sing_comm = 0;
                fputc(ch1, outputfile);
            }
        }

        ch1 = fgetc(inputfile);
    }
}

int main()
{
    FILE *inputFile, *outputFile;
    char inputFileName[] = "input.c";
    char outputFileName[] = "output.c";

    inputFile = fopen(inputFileName, "r");
    if (inputFile == NULL)
    {
        printf("Error opening input file");
        return 1;
    }

    outputFile = fopen(outputFileName, "w");
    if (outputFile == NULL)
    {
        printf("Error opening output file");
        fclose(inputFile);
        return 1;
    }

    printf("Input file: %s\n", inputFileName);
    printf("Output file: %s\n", outputFileName);
    printf("\nRemoving comments...\n");

    removecomments(inputFile, outputFile);

    fclose(inputFile);
    fclose(outputFile);

    printf("Comments removed successfully. Output written to %s\n", outputFileName);

    return 0;
}
