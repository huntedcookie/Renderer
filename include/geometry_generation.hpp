#pragma once
#include <tuple>
#include <vector>

using Vertecies = std::vector<float>;
using Indices = std::vector<unsigned int>;

namespace geo_generation {
	namespace plane_generation {
		Vertecies generatePlaneVertices(int rows, int collumns);
		Indices generatePlaneIndices(int rows, int collumns);
		std::tuple<Vertecies, Indices> generatePlane(int rows, int collumns);
	} // namespace plane_generation

	namespace geo_data_to_mesh {
		std::tuple<Vertecies, Indices> streetGeneration();
	}
} // namespace geo_generation