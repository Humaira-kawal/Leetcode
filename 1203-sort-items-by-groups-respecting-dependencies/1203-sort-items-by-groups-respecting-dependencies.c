
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
    int capacity;
} Vector;

void addEdge(Vector *graph, int u, int v) {
    if (graph[u].size == graph[u].capacity) {
        graph[u].capacity =
            graph[u].capacity == 0 ? 4 : graph[u].capacity * 2;

        graph[u].data = realloc(
            graph[u].data,
            graph[u].capacity * sizeof(int)
        );
    }

    graph[u].data[graph[u].size++] = v;
}

int* topoSort(Vector *graph, int *indegree,
              int count, int *resultSize) {

    int *queue = malloc(count * sizeof(int));
    int *result = malloc(count * sizeof(int));

    int front = 0, rear = 0, k = 0;

    for (int i = 0; i < count; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    while (front < rear) {
        int u = queue[front++];
        result[k++] = u;

        for (int j = 0; j < graph[u].size; j++) {
            int v = graph[u].data[j];

            indegree[v]--;

            if (indegree[v] == 0)
                queue[rear++] = v;
        }
    }

    free(queue);

    *resultSize = k;

    if (k != count) {
        free(result);
        return NULL;
    }

    return result;
}

int* sortItems(int n, int m, int* group, int groupSize,
               int** beforeItems, int beforeItemsSize,
               int* beforeItemsColSize, int* returnSize) {

    *returnSize = 0;

    // Step 1: Assign unique groups to ungrouped items
    int groups = m;

    for (int i = 0; i < n; i++) {
        if (group[i] == -1)
            group[i] = groups++;
    }

    // Step 2: Create graphs
    Vector *itemGraph = calloc(n, sizeof(Vector));
    Vector *groupGraph = calloc(groups, sizeof(Vector));

    int *itemIndegree = calloc(n, sizeof(int));
    int *groupIndegree = calloc(groups, sizeof(int));

    // Step 3: Build both graphs
    for (int v = 0; v < n; v++) {

        for (int j = 0; j < beforeItemsColSize[v]; j++) {

            int u = beforeItems[v][j];

            // Item dependency
            addEdge(itemGraph, u, v);
            itemIndegree[v]++;

            // Group dependency
            if (group[u] != group[v]) {
                addEdge(groupGraph, group[u], group[v]);
                groupIndegree[group[v]]++;
            }
        }
    }

    // Step 4: Topological sort of groups
    int groupOrderSize;

    int *groupOrder = topoSort(
        groupGraph, groupIndegree,
        groups, &groupOrderSize
    );

    if (groupOrder == NULL)
        goto failure;

    // Step 5: Topological sort of items
    int itemOrderSize;

    int *itemOrder = topoSort(
        itemGraph, itemIndegree,
        n, &itemOrderSize
    );

    if (itemOrder == NULL) {
        free(groupOrder);
        goto failure;
    }

    // Step 6: Collect items group-wise
    Vector *bucket = calloc(groups, sizeof(Vector));

    for (int i = 0; i < n; i++) {
        int item = itemOrder[i];
        addEdge(bucket, group[item], item);
    }

    // Step 7: Construct final answer
    int *answer = malloc(n * sizeof(int));
    int k = 0;

    for (int i = 0; i < groupOrderSize; i++) {
        int g = groupOrder[i];

        for (int j = 0; j < bucket[g].size; j++) {
            answer[k++] = bucket[g].data[j];
        }
    }

    *returnSize = k;

    // Free allocated memory
    for (int i = 0; i < n; i++) {
        free(itemGraph[i].data);
    }

    for (int i = 0; i < groups; i++) {
        free(groupGraph[i].data);
        free(bucket[i].data);
    }

    free(itemGraph);
    free(groupGraph);
    free(bucket);
    free(itemIndegree);
    free(groupIndegree);
    free(groupOrder);
    free(itemOrder);

    return answer;

failure:

    for (int i = 0; i < n; i++)
        free(itemGraph[i].data);

    for (int i = 0; i < groups; i++)
        free(groupGraph[i].data);

    free(itemGraph);
    free(groupGraph);
    free(itemIndegree);
    free(groupIndegree);

    return NULL;
}
