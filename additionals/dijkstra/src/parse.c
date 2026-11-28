#include "parse.h"
#include "soft_assert.h"
#include <malloc.h>
#include <stdlib.h>

Graph *createGraphFromFile(const char *filename) {
  SOFT_ASSERT(filename != NULL, NULL);

  FILE *file = fopen(filename, "r");

  SOFT_ASSERT(file != NULL, NULL);

  int num_nodes = 0;
  fscanf(file, "%d", &num_nodes);

  int start_idx = 0;
  fscanf(file, "%d", &start_idx);

  Node *nodes_array = (Node *)calloc(num_nodes, sizeof(Node));

  for (int line_idx = 0; line_idx < num_nodes; ++line_idx) {
    char *city_name = NULL;
    fscanf(file, "%ms", &city_name);

    int num_connections = 0;
    fscanf(file, "%d", &num_connections);

    Edge *edges = (Edge *)calloc(num_connections, sizeof(Edge));

    for (int edge_idx = 0; edge_idx < num_connections; ++edge_idx)
      fscanf(file, "%d %d", &(edges[edge_idx].to), &(edges[edge_idx].weight));

    nodeCtor(&nodes_array[line_idx], city_name, edges, num_connections);
  }

  fclose(file);

  Graph *graph = (Graph *)calloc(1, sizeof(Graph));
  graphCtor(graph, start_idx, nodes_array, num_nodes);

  return graph;
}
