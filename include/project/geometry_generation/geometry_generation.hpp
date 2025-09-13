#pragma once
#include <tuple>
#include <vector>

#include "project/geo_data_handling/geo_data_container.hpp"

using Vertecies = std::vector<float>; // need to check if this should be none plural
using Indices = std::vector<size_t>;
using Mesh = std::tuple<Vertecies, Indices>;

namespace geo_generation {
	namespace plane_generation {
		Vertecies generatePlaneVertices(size_t rows, size_t collumns) noexcept;
		Indices generatePlaneIndices(size_t rows, size_t collumns) noexcept;
		Mesh generatePlane(size_t rows, size_t collumns) noexcept;
		const Mesh earClippingAlgorithm(Vertecies& vertecies, Indices& indices) noexcept;
	} // namespace plane_generation

	namespace geo_data_to_mesh {
		const std::vector<Mesh>
		streetGeneration(GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept;
		const std::vector<Mesh>
		buildingGeneration(GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept;
	} // namespace geo_data_to_mesh
} // namespace geo_generation