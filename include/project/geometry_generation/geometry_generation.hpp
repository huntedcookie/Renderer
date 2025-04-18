#pragma once
#include <tuple>
#include <vector>

#include "../geo_data_handling/node.hpp"
#include "../geo_data_handling/way.hpp"

using Vertecies = std::vector<float>;
using Indices = std::vector<unsigned size_t>;
using Mesh = std::tuple<Vertecies, Indices>;

namespace geo_generation {
	namespace plane_generation {
		//use size_t for unsigned int to ensure input is >=0
		Vertecies generatePlaneVertices(size_t rows, size_t collumns);
		Indices generatePlaneIndices(size_t rows, size_t collumns);
		Mesh generatePlane(size_t rows, size_t collumns);
	} // namespace plane_generation

	namespace geo_data_to_mesh {
		std::vector<Mesh> streetGeneration(std::vector<Node>* Nodes, std::vector<Way>* ways);
	}
} // namespace geo_generation