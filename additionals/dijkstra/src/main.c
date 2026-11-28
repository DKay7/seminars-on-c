#include "graph.h"
#include "parse.h"
#include "soft_assert.h"
#include <stdlib.h>

void usage(const char *selfname);

int main(int argc, const char **argv) {
  // 0. graph structure
  // 1. input graph (think abt format)
  // 2. run dijkstra
  // 3. dump resulting graph

  if (argc != 2) {
    usage(argv[0]);
    return EXIT_FAILURE;
  }

  Graph *graph = createGraphFromFile(argv[1]);
  SOFT_ASSERT(graph != NULL, EXIT_FAILURE);
  run_dijkstra(graph);
  dump(graph, "out.dot");

  for (int idx = 0; idx < graph->num_nodes; ++idx)
    printf("%s %d\n", graph->nodes[idx].city_name, graph->nodes[idx].distance);

  return 0;
}

void usage(const char *selfname) {
  SOFT_ASSERT(selfname != NULL, (void)0);
  printf("Usage: %s <filename -- graph>", selfname);
}
