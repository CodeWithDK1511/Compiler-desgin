#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define max 100

char macro[max][max];
int n = 0;

void check(char line[], FILE *out)
{
	int i = 0;
	while (line[i] != '\0')
	{
		if (line[i] == ' ' || line[i] == '\t')
		{
			fputc(line[i], out);
		}
		else if (line[i] == '#')
		{
			int j = i + 1;

			while (line[j] != '\0')
			{
				if (line[j] == ' ' || line[j] == '\t')
				{
					fputc(line[j], out);
				}
				else if (isalnum(line[j]))
				{
					if (line[j] == 'd')
					{
						int k = j + 1;
						while (line[k] != ' ' && line[k] != '\t')
						{
							k++;
						}

						while (line[k] == ' ' || line[k] == '\t')
						{
							k++;
						}

						int l = 0;
						while (line[k] != ' ' && line[k] != '\t')
						{
							macro[n][l++] = line[k++];
						}

						while (line[k] == ' ' || line[k] == '\t')
						{
							k++;
						}

						macro[n][l++] = ' ';

						while (line[k] != '\0')
						{
							macro[n][l++] = line[k++];
						}

						macro[n++][l] = '\0';
					}
					else if (line[j] == 'i')
					{
						while (line[j] != '\0')
						{
							fputc(line[j++], out);
						}
						return;
					}
				}
				j++;
			}

			return;
		}
		else
		{
			int is = 0;

			while (line[i] != '\0')
			{
				char word[max];
				int k = 0;

				if (isalnum(line[i]) || line[i] == '_')
				{
					while (isalnum(line[i]) || line[i] == '_')
					{
						word[k++] = line[i++];
					}
					word[k] = '\0';

					int l = 0;
					while (l < n)
					{
						int len = 0;
						while (macro[l][len] != ' ')
						{
							len++;
						}

						char substr[max];
						strncpy(substr, macro[l], len);
						substr[len] = '\0';

						len++;
						if (strcmp(word, substr) == 0)
						{
							while (macro[l][len] != '\0')
							{
								fputc(macro[l][len++], out);
							}
							is = 1;
							break;
						}

						l++;
					}

					if (!is)
					{
						int t = 0;
						while (word[t] != '\0')
						{
							fputc(word[t++], out);
						}
					}
				}
				else
				{
					fputc(line[i], out);
				}
			}
		}

		i++;
	}
}

int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		perror("error: file name is not given\n");
		return 1;
	}

	FILE *file = fopen(argv[1], "r");

	if (file == NULL)
	{
		perror("Error: cannot open file\n");
		return 1;
	}

	FILE *out = fopen("output.c", "w");

	int c;
	char line[max];

	while ((c = fgetc(file)) != EOF)
	{
		fseek(file, -1, SEEK_CUR);

		fgets(line, max, file);

		int len = strlen(line);
		if (len > 0 && line[len - 1] == '\n')
		{
			line[len - 1] = '\0';
		}

		check(line, out);
		fputc('\n', out);
	}

	fclose(file);
	fclose(out);

	return 0;
}
