#pragma once

#include <vector>

struct NodeData {
	long id;
	double lat;
	double lon;
};

class Node {
private:
	NodeData id_and_position;
	std::vector<int> tags;

public:
	Node(NodeData in_id_and_position /*, std::vector<int> in_tags*/) {
		id_and_position = in_id_and_position;
		// tags = in_tags;
	}
	NodeData& getNodeData() noexcept { return id_and_position; };
};