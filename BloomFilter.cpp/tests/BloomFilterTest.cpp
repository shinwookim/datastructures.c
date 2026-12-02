#include "../src/BloomFilter.h"
/*******************
 * Requires Catch2 *
 *******************/
#define CATCH_CONFIG_MAIN
#include "catch.hpp"

// TEST_CASE("Factorials are computed", "[factorial]") {
//   BloomFilter bf;
//   bf.add(1);
//   bf.add(5);
//   bf.add(10);
//   bf.add(15);
//   bf.add(20);
//   bf.add(25);

//   REQUIRE(bf.contains(1));
//   REQUIRE(bf.contains(5));
//   REQUIRE(bf.contains(10));
//   REQUIRE(bf.contains(15));
//   REQUIRE(bf.contains(20));
//   REQUIRE(bf.contains(25));

//   REQUIRE_FALSE(bf.contains(2));
// }

TEST_CASE("Dumping and loading bloom filter works", "[LOAD_DUMP]") {
  BloomFilter bf;
  bf.add(1);
  bf.add(5);
  bf.add(10);
  bf.add(15);
  bf.add(20);
  bf.add(25);
  REQUIRE(bf.contains(1));
  REQUIRE(bf.contains(5));
  REQUIRE(bf.contains(10));
  REQUIRE(bf.contains(15));
  REQUIRE(bf.contains(20));
  REQUIRE(bf.contains(25));

  bf.dump("table");

  // // Load the bloom filter from the file
  BloomFilter bf2 = BloomFilter("table");

  REQUIRE(bf2.contains(1));
  REQUIRE(bf2.contains(5));
  REQUIRE(bf2.contains(10));
  REQUIRE(bf2.contains(15));
  REQUIRE(bf2.contains(20));
  REQUIRE(bf2.contains(25));
}