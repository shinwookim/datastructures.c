#include "DiGraph.h"
#include <algorithm>

DiGraph::DiGraph() { this->V = 0; }

bool DiGraph::hasNode(int V) { return (this->adj.count(V) > 0); }

void DiGraph::addNode(int V) {
  if (this->hasNode(V))
    throw "Node already exists";
  else {
    this->adj[V] = std::vector<int>();
    this->V++;
  }
}

void DiGraph::removeNode(int V) {
  if (!this->hasNode(V))
    throw "Node does not exist";
  else {
    this->adj.erase(V);
    this->V--;
  }
}

void DiGraph::addEdge(int VFrom, int VTo) {
  if (!this->hasNode(VFrom))
    throw "ADD_EDGE = Source node does not exist";
  else if (!this->hasNode(VTo))
    throw "ADD_EDGE = Destination node does not exist";
  else {
    if (std::find(this->adj[VFrom].begin(), this->adj[VFrom].end(), VTo) !=
        this->adj[VFrom].end())
      throw "Edge already exists";
    this->adj[VFrom].push_back(VTo);
  }
}

void DiGraph::removeEdge(int VFrom, int VTo) {
  if (!this->hasNode(VFrom))
    throw "REMOVE_EDGE = Source node does not exist";
  else if (!this->hasNode(VTo))
    throw "REMOVE_EDGE = Destination node does not exist";
  else {
    auto it = std::find(this->adj[VFrom].begin(), this->adj[VFrom].end(), VTo);
    if (it == this->adj[VFrom].end())
      throw "Edge does not exist";
    this->adj[VFrom].erase(it, this->adj[VFrom].end());
  }
}

bool DiGraph::DFSForCycle(int V, std::vector<bool> &visited,
                          std::vector<int> &inStack) {
  // Check if node is in recursive stack
  if (inStack[V])
    return true;

  // Check if node has already been visited
  if (visited[V])
    return false;

  // Mark node as visited & present in recursive stack
  visited[V] = true;
  inStack[V] = true;

  // Traverse all adjacent nodes
  for (auto &v : this->adj[V]) {
    // Recurse for `v`
    if (DFSForCycle(v, visited, inStack))
      return true;
  }
  inStack[V] = false;
  return false;
}

bool DiGraph::hasCycles() {
  std::vector<bool> visited(this->V, false);
  std::vector<int> inStack(this->V, false);
  for (auto &v : this->adj) {
    if (this->DFSForCycle(v.first, visited, inStack))
      return true;
  }
  return false;
}
