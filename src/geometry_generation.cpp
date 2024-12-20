#include "geometry_generation.hpp"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include <array>
#include <iostream>
#include <math.h>
#include <vector>

using namespace noise_functions;
using namespace geo_generation;

float noise_functions::cubicInterpolation(float x, float y, float a) {
	float g = (3.0 - a * 2.0) * a * a;
	return (y - x) * g + x;
}

std::array<float, 2> noise_functions::randomizedGradient(int ix, int iy) {
	const unsigned w = 8 * sizeof(unsigned);
	const unsigned s = w / 2;
	unsigned a = ix, b = iy;
	a *= 3284157443;
	b ^= a << s | a >> w - s;
	b *= 1911520717;
	a ^= b << s | b >> w - s;
	a *= 2048419325;
	float random = a * (3.14159265 / ~(~0u >> 1));
	;
	return {cos(random), sin(random)};
}

float noise_functions::dotGridGradient(int ix, int iy, float fx, float fy) {
	std::array<float, 2> grad = randomizedGradient(ix, iy);
	float dx = fx - (float)ix;
	float dy = fy - (float)iy;
	return fx * grad[0] + dy * grad[1];
}

float noise_functions::perlinNoise(float x, float y) {
	int x0 = (int)floor(x);
	int x1 = x0 + 1;
	int y0 = (int)floor(y);
	int y1 = y0 + 1;

	float sx = x - (float)x0;
	float sy = y - (float)y0;

	float n0, n1, ix0, ix1;
	n0 = dotGridGradient(x0, y0, x, y);
	n1 = dotGridGradient(x1, y1, x, y);
	ix0 = cubicInterpolation(n0, n1, sx);
	n0 = dotGridGradient(x0, y0, x, y);
	n1 = dotGridGradient(x1, y1, x, y);
	ix1 = cubicInterpolation(n0, n1, sx);
	return cubicInterpolation(ix0, ix1, sy);
}

std::vector<float> geo_generation::generatePlaneVertices(int rows, int collumns) {
	int vertecies_needed = (rows + 1) * (collumns + 1);
	const float scale_value = 0.2;
	std::vector<float> vertecies_generated = {};
	for (int i = 0; i < vertecies_needed; i++) {
		float vertex_x_pos = static_cast<float>(i % (rows + 1));
		float vertex_z_pos = floor(((collumns + 1) / static_cast<float>(vertecies_needed)) * static_cast<float>(i));
		float vertex_y_pos = perlinNoise(vertex_x_pos, vertex_z_pos);
		vertex_x_pos *= scale_value;
		vertex_y_pos *= scale_value;
		vertex_z_pos *= scale_value;
		vertecies_generated.insert(vertecies_generated.end(), {vertex_x_pos, vertex_y_pos, vertex_z_pos});
	}
	return vertecies_generated;
}

std::vector<unsigned int> geo_generation::generatePlaneIndices(int rows, int collumns) {
	int num_indices = rows * collumns * 2;
	std::vector<unsigned int> indices_generated = {};
	for (float i = 0.0f; i < num_indices; i++) {
		unsigned int first_indice = floor(i * 0.5f) + floor(i * (1.0f / (static_cast<float>(rows) * 2.0)));
		unsigned int second_indice = first_indice + rows + 1 + (static_cast<unsigned int>(i) % 2);
		unsigned int third_indice = second_indice + 1 - (rows + 2) * (static_cast<unsigned int>(i) % 2);
		indices_generated.insert(indices_generated.end(), {first_indice, second_indice, third_indice});
	}
	return indices_generated;
}