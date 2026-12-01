#include <stdio.h>
#include <stdlib.h>

typedef struct NODE {
    int vertex;
    struct NODE *next;
} *node;

node adj[20];
int visited[20];
int n = 0;

node createNode(int v) {
    node temp = (node)malloc(sizeof(struct NODE));
    temp->vertex = v;
    temp->next = NULL;
    return temp;
}

void createGraph() {
    int edges, u, v, i;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        adj[i] = NULL;
    }
    printf("Enter number of edges: ");
    scanf("%d", &edges);
    for (i = 0; i < edges; i++) {
        printf("Enter edge (u v): ");
        scanf("%d %d", &u, &v);
        node temp = createNode(v);
        temp->next = adj[u];
        adj[u] = temp;

        temp = createNode(u);
        temp->next = adj[v];
        adj[v] = temp;
    }
}

void dfs(int v) {
    visited[v] = 1;
    node temp = adj[v];
    while (temp != NULL) {
        if (!visited[temp->vertex]) {
            dfs(temp->vertex);
        }
        temp = temp->next;
    }
}

void checkConnected() {
    int i, count = 0;
    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }
    dfs(0);
    for (i = 0; i < n; i++) {
        if (visited[i] == 1) {
            count++;
        }
    }
    if (count == n) {
        printf("The graph is connected\n");
    } else {
        printf("The graph is not connected\n");
    }
}

int main() {
    int choice;
    while (1) {
        printf("\n1.Create\n2.Connectivity\n3.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                createGraph();
                break;
            case 2:
                if (n == 0) {
                    printf("Create graph first\n");
                } else {
                    checkConnected();
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
