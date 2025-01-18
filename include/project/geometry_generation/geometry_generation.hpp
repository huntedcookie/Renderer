#pragma once
#include <tuple>
#include <vector>

#include "../geo_data_handling/node.hpp"
#include "../geo_data_handling/way.hpp"

using Vertecies = std::vector<float>;
using Indices = std::vector<unsigned int>;

namespace geo_generation {
	namespace plane_generation {
		Vertecies generatePlaneVertices(int rows, int collumns);
		Indices generatePlaneIndices(int rows, int collumns);
		std::tuple<Vertecies, Indices> generatePlane(int rows, int collumns);
	} // namespace plane_generation

	namespace geo_data_to_mesh {
		std::tuple<Vertecies, Indices> streetGeneration(std::vector<Node> Nodes, std::vector<Way> ways);
	}
} // namespace geo_generation