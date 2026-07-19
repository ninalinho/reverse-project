#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    char *line;
    struct Node *next;
} Node;

int main(int argc, char *argv[])
{
    FILE *input = stdin;
    FILE *output = stdout;

Node *head = NULL;

    if (argc > 3)
    {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc == 3)
    {
        if (strcmp(argv[1], argv[2]) == 0)
        {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }
    }

    if (argc >= 2)
    {
        input = fopen(argv[1], "r");

        if (input == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    if (argc == 3)
    {
        output = fopen(argv[2], "w");

        if (output == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);

            fclose(input);
            exit(1);
        }
    }

char *line = NULL;
size_t len = 0;

while (getline(&line, &len, input) != -1)
{
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        free(line);
        exit(1);
    }

    newNode->line = malloc(strlen(line) + 1);

    if (newNode->line == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        free(newNode);
        free(line);
        exit(1);
    }

    strcpy(newNode->line, line);

    newNode->next = head;
    head = newNode;
}

free(line);

Node *current = head;

while (current != NULL)
{
    fprintf(output, "%s", current->line);
    current = current->next;
}

current = head;

while (current != NULL)
{
    Node *temp = current;
    current = current->next;

    free(temp->line);
    free(temp);
}

    if (input != stdin)
        fclose(input);

    if (output != stdout)
        fclose(output);

    return 0;
}
