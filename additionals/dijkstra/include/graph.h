#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

typedef struct {
  int to;
  int weight;
} Edge;

typedef struct {
  char *city_name;

  int num_edges;
  int distance;
  bool visited;

  // adjastency list
  Edge *edges;
} Node;

typedef struct {
  // idx of start
  int start_idx;

  int num_nodes;

  // array Nodes
  Node *nodes;
} Graph;

void nodeCtor(Node *node, char *city_name, Edge *edges, int num_edges);
void graphCtor(Graph *graph, int start_idx, Node *nodes_array, int num_nodes);
void run_dijkstra(Graph *graph);
void dump(Graph *graph, const char *out_filename);

#endif
