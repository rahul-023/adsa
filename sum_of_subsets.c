#include <stdio.h>
#include <stdlib.h>

int n;               // number of elements
int targetSum;       // target sum
int set[20];         // input set
int subset[20];      // store current subset
int totalSolutions = 0; // count of valid subsets

void printSubset(int subset[], int size) {
    printf("{ ");
    for (int i = 0; i < size; i++)
        printf("%d ", subset[i]);
    printf("}\n");
}

// Backtracking function
void sumOfSubsets(int index, int currSum, int subsetSize) {
    // If current sum matches target, print the subset
    if (currSum == targetSum) {
        totalSolutions++;
        printSubset(subset, subsetSize);
        return;
    }

    // If we reach end or sum exceeds target, stop exploring
    if (index >= n || currSum > targetSum)
        return;

    // Include current element
    subset[subsetSize] = set[index];
    sumOfSubsets(index + 1, currSum + set[index], subsetSize + 1);

    // Exclude current element (backtrack)
    sumOfSubsets(index + 1, currSum, subsetSize);
}

int main() {
    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements (distinct positive integers): ");
    for (int i = 0; i < n; i++)
        scanf("%d", &set[i]);

    printf("Enter target sum: ");
    scanf("%d", &targetSum);

    printf("\nSubsets whose sum is %d:\n", targetSum);
    sumOfSubsets(0, 0, 0);

    if (totalSolutions == 0)
        printf("No subset found with sum = %d\n", targetSum);
    else
        printf("\nTotal solutions found: %d\n", totalSolutions);

    return 0;
}
