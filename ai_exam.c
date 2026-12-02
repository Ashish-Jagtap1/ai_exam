
#include <stdio.h>
#include <math.h>

#define MAX 20
#define INF 999999

int main() {
    int n = 5;
    int graph[MAX][MAX] = {0};

    float x[MAX] = {0, 2, 0, 3, 5};
    float y[MAX] = {0, 0, 3, 3, 0};

    int start, goal;

    // Creating undirected graph
    graph[0][1] = graph[1][0] = 2;
    graph[0][2] = graph[2][0] = 4;
    graph[1][3] = graph[3][1] = 5;
    graph[2][3] = graph[3][2] = 2;
    graph[1][4] = graph[4][1] = 7;
    graph[3][4] = graph[4][3] = 3;

    printf("Nodes: 0=A, 1=B, 2=C, 3=D, 4=E\n");

    printf("Enter Start Node: ");
    scanf("%d", &start);

    printf("Enter Goal Node: ");
    scanf("%d", &goal);

    if (start < 0 || start >= n || goal < 0 || goal >= n) {
        printf("Invalid node!\n");
        return 0;
    }

    float g[MAX], h[MAX], f[MAX];
    int parent[MAX];

    int open[MAX] = {0};
    int closed[MAX] = {0};

    // Initialize values
    float scale = INF;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] > 0) {
                float d = sqrt(pow(x[i] - x[j], 2) +
                               pow(y[i] - y[j], 2));

                if (d > 0 && graph[i][j] / d < scale)
                    scale = graph[i][j] / d;
            }
        }
    }

    if (scale == INF)
        scale = 0;

    for (int i = 0; i < n; i++) {
        g[i] = INF;
        h[i] = scale * sqrt(pow(x[i] - x[goal], 2) +
                            pow(y[i] - y[goal], 2));
        f[i] = INF;
        parent[i] = -1;
    }

    g[start] = 0;
    f[start] = h[start];
    open[start] = 1;

    int iteration = 1;
    int found = 0;

    // A* Search
    while (1) {
        int current = -1;
        float minF = INF;

        // Find node with minimum f value
        for (int i = 0; i < n; i++) {
            if (open[i] && f[i] < minF) {
                minF = f[i];
                current = i;
            }
        }

        if (current == -1)
            break;

        // Move current node to closed list
        open[current] = 0;
        closed[current] = 1;

        // Check goal
        if (current == goal) {
            found = 1;
        } else {

            // Explore neighbours
            for (int i = 0; i < n; i++) {
                if (graph[current][i] > 0) {

                    float newG = g[current] + graph[current][i];

                    if (newG < g[i]) {
                        g[i] = newG;
                        f[i] = g[i] + h[i];
                        parent[i] = current;

                        if (closed[i])
                            closed[i] = 0;

                        open[i] = 1;
                    }
                }
            }
        }

        // Display OPEN and CLOSED lists
        printf("\n========== ITERATION %d ==========\n", iteration++);

        printf("\nOPEN LIST:\n");
        printf("Node\tg(n)\th(n)\tf(n)\n");

        for (int i = 0; i < n; i++) {
            if (open[i]) {
                printf("%c\t%.2f\t%.2f\t%.2f\n",
                       'A' + i, g[i], h[i], f[i]);
            }
        }

        printf("\nCLOSED LIST:\n");

        for (int i = 0; i < n; i++) {
            if (closed[i])
                printf("%c ", 'A' + i);
        }

        printf("\n");

        if (found)
            break;
    }

    // Display shortest path
    if (found) {
        int path[MAX], count = 0;
        int temp = goal;

        while (temp != -1) {
            path[count++] = temp;
            temp = parent[temp];
        }

        printf("\nShortest Path: ");

        for (int i = count - 1; i >= 0; i--) {
            printf("%c", 'A' + path[i]);

            if (i > 0)
                printf(" -> ");
        }

        printf("\nTotal Travel Time: %.2f minutes\n", g[goal]);
    } else {
        printf("\nNo path found!\n");
    }

    return 0;
}
