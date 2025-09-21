#include <stdio.h>
#include <stdlib.h>
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    char *inGCD = argv[1];
    char *outGCD = argv[2];
    FILE *input = fopen(inGCD, "r");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }
    FILE *output = fopen(outGCD, "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }
    int num1, num2;
    int count = 0;
    while (fscanf(input, "%d %d", &num1, &num2) == 2) {
        int result = gcd(num1, num2);
        fprintf(output, "The GCD of %d and %d is %d\n", num1, num2, result);
        count++;
    }
    fclose(input);
    fclose(output);
    if (count < 20) {
        fprintf(stderr, "Error: Input file must contain at least 20 pairs of numbers.\n");
        return 1;
    }
    printf("Contents of %s:\n", outGCD);
    output = fopen(outGCD, "r");
    if (!output) {
        perror("Error opening output file for reading");
        return 1;
    }
    char line[100];
    while (fgets(line, sizeof(line), output)) {
        printf("%s", line);
    }
    fclose(output);
    return 0;
}
