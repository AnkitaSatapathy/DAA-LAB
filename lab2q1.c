#include <stdio.h>
#include <stdlib.h>
void convert(int num, FILE *output) {
    if (num > 0) {
        convert(num / 2, output);
        fprintf(output, "%d", num % 2);
    }
}
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <n> <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    char *inDec = argv[2];
    char *outBin = argv[3];
    FILE *inputFile = fopen(inDec, "r");
    if (!inputFile) {
        perror("Error opening input file");
        return 1;
    }
    FILE *outputFile = fopen(outBin, "w");
    if (!outputFile) {
        perror("Error opening output file");
        fclose(inputFile);
        return 1;
    }
    int decimal;
    for (int i = 0; i < n; ++i) {
        if (fscanf(inputFile, "%d", &decimal) == 1) {
            fprintf(outputFile, "The binary equivalent of %d is ", decimal);
            convert(decimal, outputFile);
            fprintf(outputFile, "\n");
        } else {
            fprintf(stderr, "Not enough numbers in input file\n");
            break;
        }
    }
    fclose(inputFile);
    fclose(outputFile);
    printf("Contents of the output file is:\n");
    outputFile = fopen(outBin, "r");
    if (!outputFile) {
        perror("Error opening output file for reading");
        return 1;
    }
    char line[100];
    while (fgets(line, sizeof(line), outputFile)) {
        printf("%s", line);
    }
    fclose(outputFile);
    return 0;
}
