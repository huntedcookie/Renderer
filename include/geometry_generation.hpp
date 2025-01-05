#pragma once
#include <vector>

namespace geo_generation {
	std::vector<float> generatePlaneVertices(int rows, int collumns);
	std::vector<unsigned int> generatePlaneIndices(int rows, int collumns);
} // namespace geo_generation