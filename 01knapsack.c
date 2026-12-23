#include <stdio.h>
// Function to find maximum of two values
int max(int a, int b)
{
    return (a > b) ? a : b;
}
int main()
{
    int n, W;
    printf("Enter the number of items: ");
    scanf("%d", &n);
    int wt[n], val[n];
    printf("\nEnter the weight and value of each item:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d %d", &wt[i], &val[i]);
    }
    printf("\nEnter the knapsack capacity: ");
    scanf("%d", &W);
    // Create 2D DP table
    int dp[n + 1][W + 1];
    // Fill the DP table
    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= W; w++)
        {
            if (i == 0 || w == 0)
            {
                dp[i][w] = 0;
            }
            else if (wt[i - 1] <= w)
            {
                dp[i][w] = max(dp[i - 1][w],
                               val[i - 1] + dp[i - 1][w - wt[i - 1]]);
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }
    // Display maximum value
    printf("\nMaximum value: %d\n", dp[n][W]);
    // Backtracking to find selected items
    int selected[n], count = 0;
    int w = W;
    for (int i = n; i > 0; i--)
    {
        if (dp[i][w] != dp[i - 1][w])
        {
            selected[count++] = i - 1;
            w = w - wt[i - 1];
        }
    }
    // Display selected items
    printf("\nSelected items:\n");
    printf("Item\tWeight\tValue\n");
    for (int k = count - 1; k >= 0; k--)
    {
        int i = selected[k];
        printf("%d\t%d\t%d\n",
               i + 1, wt[i], val[i]);
    }
    return 0;
}
