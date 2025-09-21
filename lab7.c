#include <stdio.h>
#include <string.h>
void lcs(char *str1, char *str2, char *lcsStr) {
    int m = strlen(str1);
    int n = strlen(str2);
    int dp[m + 1][n + 1];
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                dp[i][j] = 0; 
            } else if (str1[i - 1] == str2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1; 
            } else {
                dp[i][j] = (dp[i - 1][j] > dp[i][j - 1]) ? dp[i - 1][j] : dp[i][j - 1]; 
            }
        }
    }
    int length = dp[m][n];
    int index = length - 1;
    lcsStr[length] = '\0'; 
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (str1[i - 1] == str2[j - 1]) {
            lcsStr[index] = str1[i - 1]; 
            index--;
            i--;
            j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--; 
        } else {
            j--;
        }
    }
    printf("LCS: %s\n", lcsStr);
    printf("LCS Length: %d\n", length);
}
int main() {
    char str1[100], str2[100], lcsStr[100];
    printf("Enter the first string into an array: ");
    scanf("%s", str1);
    printf("Enter the second string into an array: ");
    scanf("%s", str2);
    lcs(str1, str2, lcsStr);
    return 0;
}