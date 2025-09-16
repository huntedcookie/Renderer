#pragma once
#include <array>
#include <tuple>
#include <vector>

#include "project/geo_data_handling/geo_data_container.hpp"

using VertexPosition = std::array<float, 3>;
using Vertices = std::vector<VertexPosition>;
using Indices = std::vector<size_t>;
using Mesh = std::tuple<Vertices, Indices>;

namespace geo_generation {
	namespace plane_generation {
		Vertices generatePlaneVertices(size_t rows, size_t columns) noexcept;
		Indices generatePlaneIndices(size_t rows, size_t columns) noexcept;
		Mesh generatePlane(size_t rows, size_t columns) noexcept;
		const Mesh earClippingAlgorithm(Vertices& vertices, Indices& indices) noexcept;
	} // namespace plane_generation

	namespace geo_data_to_mesh {
		const std::vector<Mesh>
		streetGeneration(GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept;
		const std::vector<Mesh>
		buildingGeneration(GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept;
	} // namespace geo_data_to_mesh
} // namespace geo_generation