#include "project/geometry_generation/geometry_generation.hpp"
#include <iostream>
#include <math.h>
#include <string>
#include <tuple>
#include <vector>

using namespace geo_generation;
using namespace plane_generation;

Vertecies geo_generation::plane_generation::generatePlaneVertices(size_t rows, size_t collumns) noexcept {
	int vertecies_needed = (rows + 1) * (collumns + 1);
	const float scale_value = 0.2;
	Vertecies vertecies_generated = {};
	for (int i = 0; i < vertecies_needed; i++) {
		float vertex_x_pos = static_cast<float>(i % (rows + 1));
		float vertex_z_pos = floor(((collumns + 1) / static_cast<float>(vertecies_needed)) * static_cast<float>(i));
		vertex_x_pos *= scale_value;
		float vertex_y_pos = 0.0f;
		vertex_z_pos *= scale_value;
		vertecies_generated.insert(vertecies_generated.end(), {vertex_x_pos, vertex_y_pos, vertex_z_pos});
	}
	return vertecies_generated;
}

Indices geo_generation::plane_generation::generatePlaneIndices(size_t rows, size_t collumns) noexcept {
	int num_indices = rows * collumns * 2;
	Indices indices_generated = {};
	for (float i = 0.0f; i < num_indices; i++) {
		unsigned int first_indice = floor(i * 0.5f) + floor(i * (1.0f / (static_cast<float>(rows) * 2.0)));
		unsigned int second_indice = first_indice + rows + 1 + (static_cast<unsigned int>(i) % 2);
		unsigned int third_indice = second_indice + 1 - (rows + 2) * (static_cast<unsigned int>(i) % 2);
		indices_generated.insert(indices_generated.end(), {first_indice, second_indice, third_indice});
	}
	return indices_generated;
}

Mesh geo_generation::plane_generation::generatePlane(size_t rows, size_t collumns) noexcept {
	Vertecies vertecies;
	Indices indices;
	indices = generatePlaneIndices(rows, collumns);
	vertecies = generatePlaneVertices(rows, collumns);
	indices.shrink_to_fit();
	vertecies.shrink_to_fit();
	Mesh mesh = {vertecies, indices};
	return mesh;
}

const std::vector<Mesh> geo_generation::geo_data_to_mesh::streetGeneration(
		GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept {
	std::vector<Mesh> mesh = {};
	int index_counter = 0;
	std::vector<Node>& nodes = geo_data_container.getNodes();
	std::vector<Way>& ways = geo_data_container.getWays();
	for (auto& way : ways) {
		Vertecies vertecies = {};
		Indices indices = {};
		std::vector<int> street_nodes = way.getNodes();
		for (auto& node : street_nodes) {
			for (int i = 0; i < nodes.size(); i++) {
				if (nodes.at(i).getNodeData().id == node) {
					vertecies.push_back(nodes.at(i).getNodeData().lat * 500.0 - lat_offset);
					vertecies.push_back(0.0f);
					vertecies.push_back(nodes.at(i).getNodeData().lon * 500.0 - lon_offset);
					indices.push_back(index_counter);
					index_counter++;
				}
			}
		}
		mesh.push_back({vertecies, indices});
	}
	mesh.shrink_to_fit();
	return mesh;
}

const Mesh geo_generation::plane_generation::earClippingAlgorithm(Vertecies& vertecies, Indices& indices) noexcept {
	Mesh mesh;
	unsigned int number_indices = indices.size();

	if (indices.empty()) {
		indices.resize(vertecies.size());
		for (size_t i = 0; i < number_indices; ++i)
			indices[i] = static_cast<unsigned int>(i);
	}

	while (number_indices > 3) {
		bool earFound = false;

		for (size_t i = 0; i < number_indices; ++i) {
			unsigned int prev = indices[(i + number_indices - 1) % number_indices];
			unsigned int curr = indices[i];
			unsigned int next = indices[(i + 1) & number_indices];

			const float pPrev = vertecies[prev];
		}
	}
}

const std::vector<Mesh> geo_generation::geo_data_to_mesh::buildingGeneration(
		GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept {
	std::vector<Mesh> mesh = {};
	int index_counter = 0;
	std::vector<Node>& nodes = geo_data_container.getNodes();
	std::vector<Way>& ways = geo_data_container.getWays();
	for (auto& way : ways) {
		Vertecies vertecies = {};
		Indices indices = {};
		std::vector<int> waypoints = way.getNodes();
		for (auto& waypoint : waypoints) {
			for (int i = 0; i < nodes.size(); i++) {
				if (nodes.at(i).getNodeData().id == waypoint) {
					vertecies.push_back(nodes.at(i).getNodeData().lat * 500.0 - lat_offset);
					vertecies.push_back(0.0f);
					vertecies.push_back(nodes.at(i).getNodeData().lon * 500.0 - lon_offset);
					indices.push_back(index_counter);
					index_counter++;

					vertecies.push_back(nodes.at(i).getNodeData().lat * 500.0 - lat_offset);
					vertecies.push_back(0.05f);
					vertecies.push_back(nodes.at(i).getNodeData().lon * 500.0 - lon_offset);
					indices.push_back(index_counter);
					index_counter++;
				}
			}
		}
		mesh.push_back({vertecies, indices});
	}
	mesh.shrink_to_fit();
	return mesh;
}