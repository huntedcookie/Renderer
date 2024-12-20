#pragma once

#include <vector>

namespace noise_functions {
	float cubicInterpolation(float x, float y, float a);
	std::array<float, 2> randomizedGradient(int ix, int iy);
	float dotGridGradient(int ix, int iy, float fx, float fy);
	float perlinNoise(float x, float y);
} // namespace noise_functions

namespace geo_generation {
	std::vector<float> generatePlaneVertices(int rows, int collumns);
	std::vector<unsigned int> generatePlaneIndices(int rows, int collumns);
} // namespace geo_generation