#include <stdio.h>

void deleteElement(int arr[], int *n, int pos) {
    if (pos < 0 || pos >= *n) {
        printf("Invalid position\n");
        return;
    }
    for (int i = pos; i < *n - 1; i++)
        arr[i] = arr[i + 1];
    (*n)--;
}

int main() {
    int arr[100] = {10, 20, 30, 40, 50};
    int n = 5;
    deleteElement(arr, &n, 2); // Delete element at index 2
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    return 0;
}


#include <stdio.h>

int maxProfit(int* prices, int pricesSize) {
    int minPrice = prices[0];
    int maxProfit = 0;
    for (int i = 1; i < pricesSize; i++) {
        if (prices[i] < minPrice)
            minPrice = prices[i];
        else if (prices[i] - minPrice > maxProfit)
            maxProfit = prices[i] - minPrice;
    }
    return maxProfit;
}

int main() {
    int prices[] = {7, 1, 5, 3, 6, 4};
    int n = 6;
    printf("Max Profit: %d\n", maxProfit(prices, n));
    return 0;
}
// Output: Max Profit: 5  (buy at 1, sell at 6)