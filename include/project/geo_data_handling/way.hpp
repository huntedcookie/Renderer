#pragma once
#include <iostream>
#include <vector>

class Way {
private:
	std::vector<int> nodes;
	std::string name = "no name set";

	void tagsToVariables(std::vector<std::string> tags) { name = tags[0]; };

public:
	Way(std::vector<std::string> tags, std::vector<int> geo_data_nodes) {
		tagsToVariables(tags);
		nodes = geo_data_nodes;
		nodes.shrink_to_fit();
	}
	std::vector<int> getNodes() { return nodes; }
	std::string getName() { return name; }
};