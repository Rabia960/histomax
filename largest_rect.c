#include <stdio.h>
#define MAX 100

int stack[MAX];
int top = -1;

// Push an index onto the stack
void push(int value) {
    stack[++top] = value;
}

// Pop an index from the stack
int pop() {
    return stack[top--];
}

// Calculate the largest rectangle
void largestRectangle(int heights[], int n) {
    int maxArea = 0;
    int maxHeight = 0;
    int maxWidth = 0;
    int start = -1, end = -1;

    top = -1;

    for (int i = 0; i <= n; i++) {
        int currentHeight = (i == n) ? 0 : heights[i];

        while (top != -1 && heights[stack[top]] > currentHeight) {
            int height = heights[pop()];

            int width;
            int left;

            if (top == -1) {
                left = 0;
            } else {
                left = stack[top] + 1;
            }

            width = i - left;
            int area = height * width;

            if (area > maxArea) {
                maxArea = area;
                maxHeight = height;
                maxWidth = width;
                start = left;
                end = i - 1;
            }
        }

        push(i);
    }

    printf("\n----- RESULT -----\n");
    printf("Maximum Rectangle Area: %d\n", maxArea);
    printf("Rectangle Height: %d\n", maxHeight);
    printf("Rectangle Width: %d\n", maxWidth);
    printf("Starting Index: %d\n", start);
    printf("Ending Index: %d\n", end);
}

int main() {
    int n, heights[MAX];

    printf("Enter number of histogram bars: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of bars.\n");
        return 0;
    }

    printf("Enter heights of histogram bars:\n");

    for (int i = 0; i < n; i++) {
        scanf("%d", &heights[i]);

        if (heights[i] < 0) {
            printf("Heights cannot be negative.\n");
            return 0;
        }
    }

    largestRectangle(heights, n);

    return 0;
}
