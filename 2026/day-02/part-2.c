#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

#define INSTRUCTIONS_SIZE 6

int calc_correction(int counts[INSTRUCTIONS_SIZE]) {
    int correction = 0;
    int i = 6;
    // basically, the order is now r v b g y o
    // i.e., 'r' has been placed last
    for (int j = i - 1; j > 0; j--) {
        if (counts[i % INSTRUCTIONS_SIZE] && counts[j]) {
            correction += (i - j);
            i = j;
            continue;
        };
    }

    return correction;
}

int main(int argc, char **argv)
{
    int next_field;
    // r o y g b v
    int counts[INSTRUCTIONS_SIZE] = {0};

    FILE *f = fopen(argv[1], "rt");

    if (f == NULL)
        return 1;

    while ((next_field = fgetc(f)) != EOF) {
        // stupid newline getting added to the end
        if (isspace(next_field))
            continue;

        switch(next_field) {
        case 'r':
            counts[0]++;
            break;
        case 'o':
            counts[1]++;
            break;
        case 'y':
            counts[2]++;
            break;
        case 'g':
            counts[3]++;
            break;
        case 'b':
            counts[4]++;
            break;
        case 'v':
            counts[5]++;
            break;
        default:
            exit(1);
        }
    }

    int uncorrected_steps = 6 * (counts[0] + counts[1] + counts[2] + counts[3] + counts[4] + counts[5]);
    // there has to be a closed form solution that I'm too stupid to come up with
    int correction_factor = calc_correction(counts);

    printf("The robot walked for %d steps\n", uncorrected_steps - correction_factor);

    fclose(f);

    return 0;
}
