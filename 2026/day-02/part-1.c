#include <stdio.h>
#include <ctype.h>

#define FIELD_SIZE 48

int field[FIELD_SIZE] = {
    'r', 'o', 'y', 'g', 'b', 'v',
    'r', 'o', 'y', 'g', 'b', 'v',
    'r', 'o', 'y', 'g', 'b', 'v',
    'r', 'o', 'y', 'g', 'b', 'v',
    'r', 'o', 'y', 'g', 'b', 'v',
    'r', 'o', 'y', 'g', 'b', 'v',
    'r', 'o', 'y', 'g', 'b', 'v',
    'r', 'o', 'y', 'g', 'b', 'v'
};

int main(int argc, char **argv)
{
    int steps = 0;
    int field_index = 0;
    int next_field;

    FILE *f = fopen(argv[1], "rt");

    if (f == NULL)
        return 1;

    while ((next_field = fgetc(f)) != EOF) {
        // stupid newline getting added to the end
        if (isspace(next_field))
            continue;
        int sub_steps = 0;
        while (field[field_index] != next_field || sub_steps == 0) {
            field_index++;
            sub_steps++;
            field_index = field_index % FIELD_SIZE;
        }
        steps += sub_steps;
    }

    printf("The robot walked for %d steps\n", steps);

    fclose(f);

    return 0;
}
