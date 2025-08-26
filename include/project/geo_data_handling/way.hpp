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

	void tagsToVariables(Tags tags) { name = tags["name"]; }; // ugly solution andate for now

public:
	Way(Tags tags, std::vector<int> geo_data_nodes) : tags(tags), nodes(geo_data_nodes) {
		tagsToVariables(tags);
		nodes.shrink_to_fit();
	}
	const std::vector<int>& getNodes() const noexcept { return nodes; }
	const std::string& getName() const noexcept { return name; }
	const Tags& getTags() const noexcept { return tags; }
};