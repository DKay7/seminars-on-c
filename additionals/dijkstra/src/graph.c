#include "graph.h"
#include "soft_assert.h"
#include <limits.h>

void nodeCtor(Node *node, char *city_name, Edge *edges, int num_edges) {
  SOFT_ASSERT(node != NULL, (void)0); SOFT_ASSERT(city_name != NULL, (void)0);
  SOFT_ASSERT(edges != NULL || num_edges == 0, (void)0);

  node->city_name = city_name;
  node->edges = edges;
  node->num_edges = num_edges;
  node->distance = INT_MAX;
  node->visited = false;
}

void graphCtor(Graph *graph, int start_idx, Node *nodes_array, int num_nodes) {
  SOFT_ASSERT(graph != NULL, (void)0);
  SOFT_ASSERT(nodes_array != NULL, (void)0);
  SOFT_ASSERT(num_nodes != 0, (void)0);

  graph->start_idx = start_idx;
  graph->num_nodes = num_nodes;
  graph->nodes = nodes_array;
}

static int find_min_idx(const Node *nodes, int num_nodes) {
  SOFT_ASSERT(nodes != NULL, -1);

  int min_idx = -1;

  for (int idx = 0; idx < num_nodes; ++idx) {
    if (!nodes[idx].visited && nodes[idx].distance != INT_MAX &&
        (min_idx == -1 || nodes[idx].distance < nodes[min_idx].distance))
      min_idx = idx;
  }

  return min_idx;
}

void run_dijkstra(Graph *graph) {
  SOFT_ASSERT(graph != NULL, (void)0);
  SOFT_ASSERT(graph->nodes != NULL, (void)0);
  SOFT_ASSERT(graph->start_idx >= 0 && graph->start_idx < graph->num_nodes,
              (void)0);

  for (int idx = 0; idx < graph->num_nodes; ++idx) {
    Node *node = &graph->nodes[idx];
    node->distance = INT_MAX;
    node->visited = false;

#ifndef _NDEBUG
    for (int edge_idx = 0; edge_idx < node->num_edges; ++edge_idx) {
      Edge edge = node->edges[edge_idx];
      SOFT_ASSERT(edge.to >= 0 && edge.to < graph->num_nodes, (void)0);
      SOFT_ASSERT(edge.weight >= 0, (void)0);
    }
#endif
  }

  graph->nodes[graph->start_idx].distance = 0;

  for (int step = 0; step < graph->num_nodes; ++step) {
    int min_idx = find_min_idx(graph->nodes, graph->num_nodes);

    if (min_idx == -1)
      break;

    Node *node = &graph->nodes[min_idx];
    node->visited = true;

    for (int edge_idx = 0; edge_idx < node->num_edges; ++edge_idx) {
      Edge edge = node->edges[edge_idx];
      Node *next = &graph->nodes[edge.to];

      if (!next->visited && edge.weight <= INT_MAX - node->distance &&
          node->distance + edge.weight < next->distance)
        next->distance = node->distance + edge.weight;
    }
  }
}

void dump(Graph *graph, const char *out_filename) {
  SOFT_ASSERT(graph != NULL, (void)0);
  SOFT_ASSERT(out_filename != NULL, (void)0);

  FILE *file = fopen(out_filename, "w");
  SOFT_ASSERT(file, (void)0);

  fprintf(file, "digraph {\n");

  for (int idx = 0; idx < graph->num_nodes; ++idx) {
    Node cur = graph->nodes[idx];
    fprintf(file, " %s -> {", cur.city_name);

    for (int edge_idx = 0; edge_idx < cur.num_edges; ++edge_idx) {
      int next_idx = cur.edges[edge_idx].to;
      Node next = graph->nodes[next_idx];
      fprintf(file, " %s ", next.city_name);
    }

    fprintf(file, "};\n");
  }

  fprintf(file, "}\n");
  fclose(file);
}
