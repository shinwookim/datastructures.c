/*******************
 * Requires Catch2 *
 *******************/

#define CATCH_CONFIG_MAIN
#include "../src/DiGraph.h"
#include "../src/DeadlockDetector.h"
#include "catch.hpp"

TEST_CASE("DIAGRAPH WORKS", "[DiGraph]") {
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



TEST_CASE("DEADLOCK DETECTOR", "[DeadlockDetector]") {
  DeadlockDetector d;
  
  REQUIRE((d.waitFor(0, 1)));
  REQUIRE((d.waitFor(0, 2)));
  REQUIRE((d.waitFor(0, 3)));
  REQUIRE((d.waitFor(0, 4)));
  REQUIRE((d.waitFor(1, 2)));
  REQUIRE((d.waitFor(1, 3)));
  REQUIRE((d.waitFor(1, 4)));
  REQUIRE((d.waitFor(2, 3)));
  REQUIRE((d.waitFor(2, 4)));
  REQUIRE((d.waitFor(3, 4)));
  REQUIRE_FALSE((d.waitFor(4, 0))); // this creates a cycle
  REQUIRE((d.waitFor(4, 5)));
  REQUIRE((d.waitFor(4, 6)));
  REQUIRE((d.waitFor(4, 7)));
  REQUIRE((d.waitFor(4, 8)));
  REQUIRE((d.waitFor(4, 9)));
  REQUIRE((d.waitFor(4, 10)));
  REQUIRE((d.waitFor(4, 11)));
  REQUIRE((d.waitFor(4, 12)));
  REQUIRE((d.waitFor(4, 13)));
  REQUIRE((d.waitFor(4, 14)));
  REQUIRE((d.waitFor(4, 15)));
  REQUIRE((d.waitFor(4, 16)));
  REQUIRE((d.waitFor(4, 17)));
  REQUIRE((d.waitFor(4, 18)));
  REQUIRE((d.waitFor(4, 19)));
  REQUIRE((d.waitFor(4, 20)));
  REQUIRE_FALSE((d.waitFor(20, 0))); // this creates a cycle
  REQUIRE((d.waitFor(4, 21)));
  REQUIRE((d.waitFor(4, 22)));
  REQUIRE((d.waitFor(4, 23)));
  REQUIRE((d.waitFor(4, 24)));
  REQUIRE((d.waitFor(4, 25)));
  REQUIRE((d.waitFor(4, 26)));
  REQUIRE((d.waitFor(4, 27)));
  REQUIRE((d.waitFor(4, 28)));
  REQUIRE((d.waitFor(4, 29)));
  
}
