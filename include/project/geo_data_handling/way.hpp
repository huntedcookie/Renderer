#pragma once
#include <vector>

class Way {
private:
	std::vector<int> nodes;

public:
	Way(std::vector<int> geo_data_nodes) {
		nodes = geo_data_nodes;
		nodes.shrink_to_fit();
	}
	std::vector<int> getNodes() { return nodes; }
};