#pragma once
#include "glm/gtc/matrix_transform.hpp"
#include <array>
#include <tuple>
#include <vector>

#include "project/geo_data_handling/geo_data_container.hpp"

using Index = size_t;
using VertexPosition = std::array<float, 3>;
using Vertices = std::vector<VertexPosition>;
using Indices = std::vector<Index>;
using Mesh = std::tuple<Vertices, Indices>;

namespace geo_generation {
	float getTriangleArea(VertexPosition pos_A, VertexPosition pos_B, VertexPosition pos_C) noexcept;
	bool checkIsInTriangle(
			VertexPosition pos_A, VertexPosition pos_B, VertexPosition pos_C, VertexPosition pos_test) noexcept;
	void const createVertex(Vertices& vertices, Indices& indices, VertexPosition vertex_position) noexcept;
	void const createTriangle(
			Vertices& vertices, Indices& indices, VertexPosition& pos_A, VertexPosition& pos_B,
			VertexPosition& pos_C) noexcept;
	namespace plane_generation {
		Vertices generatePlaneVertices(size_t rows, size_t columns) noexcept;
		Indices generatePlaneIndices(size_t rows, size_t columns) noexcept;
		Mesh generatePlane(size_t rows, size_t columns) noexcept;
		const void earClippingAlgorithm(Vertices& vertices, Indices& indices) noexcept;
	} // namespace plane_generation

	void generateWalls(
			std::vector<int>& waypoints, Vertices& vertices, Indices& indices, Vertices& vertices_roof,
			Indices& indices_roof, std::vector<Node>& nodes, double lat_offset, double lon_offset) noexcept;
	namespace geo_data_to_mesh {
		const std::vector<Mesh>
		streetGeneration(GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept;
		const std::vector<Mesh>
		buildingGeneration(GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept;
	} // namespace geo_data_to_mesh
} // namespace geo_generation