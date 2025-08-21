#pragma once
#include <tuple>
#include <vector>

#include "project/geo_data_handling/node.hpp"
#include "project/geo_data_handling/way.hpp"

using Vertecies = std::vector<float>;
using Indices = std::vector<size_t>;
using Mesh = std::tuple<Vertecies, Indices>;

namespace geo_generation {
	namespace plane_generation {
		Vertecies generatePlaneVertices(size_t rows, size_t collumns) noexcept;
		Indices generatePlaneIndices(size_t rows, size_t collumns) noexcept;
		Mesh generatePlane(size_t rows, size_t collumns) noexcept;
	} // namespace plane_generation

	namespace geo_data_to_mesh {
		std::vector<Mesh> streetGeneration(std::vector<Node>& Nodes, std::vector<Way>& ways);
	}
} // namespace geo_generation