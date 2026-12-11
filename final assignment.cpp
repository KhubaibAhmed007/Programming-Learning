#include <stdio.h>
#include <stdlib.h>
struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};
struct Book *allocateBooks(int n) {
    struct Book *books;
    books = (struct Book*)malloc(n * sizeof(struct Book));
    return books;
}
void inputBooks(struct Book *books, int n) {
    int i;
    for(i = 0; i < n; i++) {
        printf("\nBook %d\n", i + 1);
        printf("Enter ID: ");
        scanf("%d", &books[i].id);
        printf("Enter Title: ");
        scanf(" %99[^\n]", books[i].title);
        printf("Enter Price: ");
        scanf("%f", &books[i].price);
        printf("Enter Quantity: ");
        scanf("%d", &books[i].quantity);
    }}
void displayBooks(struct Book *books, int n) {
    int i;
    printf("\nID\tTitle\t\t\tPrice\t\tQty\n");
    for(i = 0; i < n; i++) {
        printf("%d\t%-24s %.2f\t\t%d\n",
        books[i].id, books[i].title,
        books[i].price, books[i].quantity);
    }}
float calculateTotalValue(struct Book *books, int n) {
    int i;
    float total = 0;
    for(i = 0; i < n; i++) {
        total = total + books[i].price * books[i].quantity;
    }
    return total;
}
int findMostExpensive(struct Book *books, int n) {
    int i, max = 0;
    for(i = 1; i < n; i++) {
        if(books[i].price > books[max].price) {
            max = i;
    }}
    return max;
}
float calculateMedianPrice(struct Book *books, int n) {
    int i, j;
    float *prices;
    float temp, median;
    prices = (float*)malloc(n * sizeof(float));
    if(prices == NULL) {
        return -1;
    }
    for(i = 0; i < n; i++) {
        prices[i] = books[i].price;
    }
    for(i = 0; i < n - 1; i++) {
        for(j = 0; j < n - i - 1; j++) {
            if(prices[j] > prices[j + 1]) {
                temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }}}
    if(n % 2 != 0) {
        median = prices[n / 2];
    }
    else {
        median = (prices[n / 2] + prices[n / 2 - 1]) / 2;
    }
    free(prices);
    return median;
}
float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    int i, order;
    float totalCost = 0, cost;
    *reorderCount = 0;
    printf("\nReorder Report (Stock below 5, restock to 10 copies):\n");
    for(i = 0; i < n; i++) {
        if(books[i].quantity < 5) {
            order = 10 - books[i].quantity;
            cost = order * books[i].price * 0.80;
            printf("%s - order %d copies - Rs. %.2f\n",
            books[i].title, order, cost);

            totalCost = totalCost + cost;
            (*reorderCount)++;
        }}
    if(*reorderCount == 0) {
        printf("No books need to be reordered.\n");
    }
    return totalCost;
}
int main() {
    int n, index, reorderCount;
    float total, median, reorderCost;
    do {
        printf("Number of books: ");
        scanf("%d", &n);
        if(n <= 0) {
            printf("Invalid number. Enter again.\n");
        }
    } while(n <= 0);
    struct Book *books = allocateBooks(n);
    if(books == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    inputBooks(books, n);
    displayBooks(books, n);
    total = calculateTotalValue(books, n);
    printf("\nTotal inventory value: Rs. %.2f\n", total);
    index = findMostExpensive(books, n);
    printf("Most expensive book: %s (Rs. %.2f)\n",
    books[index].title, books[index].price);
    median = calculateMedianPrice(books, n);
    if(median == -1) {
        printf("Memory allocation failed for median.\n");
    }
    else {
        printf("Median price: Rs. %.2f\n", median);
    }
    reorderCost = calculateReorderCost(books, n, &reorderCount);
    printf("Books to reorder: %d\n", reorderCount);
    printf("Total reorder cost: Rs. %.2f\n", reorderCost);
    free(books);
    return 0;
}
