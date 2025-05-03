#pragma once
#include <iostream>
#include <map>
#include <vector>

using Tags = std::map<std::string, std::string>;

class Way {
private:
	std::vector<int> nodes;
	std::string name = "no name set";
	Tags tags;

	void tagsToVariables(Tags tags) { name = tags["name"]; };

public:
	Way(Tags tags, std::vector<int> geo_data_nodes) : tags(tags), nodes(geo_data_nodes) {
		tagsToVariables(tags);
		nodes.shrink_to_fit();
	}
	std::vector<int>& getNodes() { return nodes; }
	const std::string& getName() { return name; }
	const Tags getTags() & { return tags; }
};