#pragma once
#include <string>
#include "graph/Graph.h"
#include "algo/AlgoApi.h"

struct Validator {
    static bool checkTraversal(const Graph& g, int source, const TraversalResult& r, std::string& message);
    static bool checkComponents(const Graph& g, const ComponentsResult& r, std::string& message);
    static bool checkCycle(const Graph& g, const CycleResult& r, std::string& message);
    static bool checkShortestPath(const Graph& g, int source, const PathResult& r, std::string& message);
    static bool checkTopo(const Graph& g, const TopoResult& r, std::string& message);
    static bool checkBipartite(const Graph& g, const BipartiteResult& r, std::string& message);
    static bool checkMst(const Graph& g, const MstResult& r, std::string& message);
    static bool checkBridges(const Graph& g, const BridgeResult& r, std::string& message);
    static bool checkFlow(const Graph& g, int source, int sink, const FlowResult& r, std::string& message);
};