#include <stdio.h>
#include <stdlib.h>

typedef struct NODE {
    int vertex;
    struct NODE *next;
} *node;

node adj[20];
int visited[20];
int queue[20];
int front = -1, rear = -1;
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

void enqueue(int v) {
    if (front == -1) front = 0;
    queue[++rear] = v;
}

int dequeue() {
    int v = queue[front++];
    if (front > rear) front = rear = -1;
    return v;
}

void bfs(int start) {
    int i, curr;
    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }
    front = rear = -1;
    visited[start] = 1;
    enqueue(start);

    printf("BFS Traversal: ");
    while (front != -1) {
        curr = dequeue();
        printf("%d ", curr);
        node temp = adj[curr];
        while (temp != NULL) {
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = 1;
                enqueue(temp->vertex);
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

int main() {
    int choice, start;
    while (1) {
        printf("\n1.Create\n2.BFS\n3.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                createGraph();
                break;
            case 2:
                if (n == 0) {
                    printf("Create graph first\n");
                } else {
                    printf("Enter starting vertex : ");
                    scanf("%d", &start);
                    bfs(start);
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
