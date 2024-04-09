/*******************
 * Requires Catch2 *
 *******************/

#define CATCH_CONFIG_MAIN
#include "../src/DiGraph.h"
#include "catch.hpp"

TEST_CASE("DIAGRAPH CAN DETECT EDGES PROPERLY", "[hasCycle]") {
  DiGraph g;
  g.addNode(0);
  g.addNode(1);
  g.addNode(2);
  g.addNode(3);
  g.addNode(4);

  g.addEdge(0, 1);
  REQUIRE_FALSE((g.hasCycles()));
  g.addEdge(0, 4);
  REQUIRE_FALSE((g.hasCycles()));
  g.addEdge(0, 2);
  REQUIRE_FALSE((g.hasCycles()));
  g.addEdge(1, 3);
  REQUIRE_FALSE((g.hasCycles()));
  g.addEdge(2, 3);
  REQUIRE_FALSE((g.hasCycles()));
  g.addEdge(4, 1);
  REQUIRE_FALSE((g.hasCycles()));
  g.addEdge(4, 2);
  REQUIRE_FALSE((g.hasCycles())); // No cycles up to this point
  g.addEdge(3, 0);                // this creates a cycle
  REQUIRE((g.hasCycles()));
  g.removeEdge(3, 0); // removing this edge makes the graph acylcic again
  REQUIRE_FALSE((g.hasCycles()));

  g.addEdge(3, 0);
  REQUIRE((g.hasCycles()));
  g.removeEdge(1, 3);
  g.removeEdge(2, 3);
  REQUIRE_FALSE((g.hasCycles()));

  g.addEdge(2, 0);
  REQUIRE((g.hasCycles()));

  g.removeNode(0);
  REQUIRE_FALSE((g.hasCycles()));
}
