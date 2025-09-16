#include "project/geometry_generation/geometry_generation.hpp"
#include <iostream>
#include <math.h>
#include <string>
#include <tuple>
#include <vector>

using namespace geo_generation;
using namespace plane_generation;

Vertices geo_generation::plane_generation::generatePlaneVertices(size_t rows, size_t columns) noexcept {
	int vertices_needed = (rows + 1) * (columns + 1);
	const float scale_value = 0.2;
	Vertices vertices_generated = {};
	for (int i = 0; i < vertices_needed; i++) {
		float vertex_x_pos = static_cast<float>(i % (rows + 1));
		float vertex_z_pos = floor(((columns + 1) / static_cast<float>(vertices_needed)) * static_cast<float>(i));
		vertex_x_pos *= scale_value;
		float vertex_y_pos = 0.0f;
		vertex_z_pos *= scale_value;
		vertices_generated.insert(vertices_generated.end(), {vertex_x_pos, vertex_y_pos, vertex_z_pos});
	}
	return vertices_generated;
}

Indices geo_generation::plane_generation::generatePlaneIndices(size_t rows, size_t columns) noexcept {
	int num_indices = rows * columns * 2;
	Indices indices_generated = {};
	for (float i = 0.0f; i < num_indices; i++) {
		unsigned int first_indice = floor(i * 0.5f) + floor(i * (1.0f / (static_cast<float>(rows) * 2.0)));
		unsigned int second_indice = first_indice + rows + 1 + (static_cast<unsigned int>(i) % 2);
		unsigned int third_indice = second_indice + 1 - (rows + 2) * (static_cast<unsigned int>(i) % 2);
		indices_generated.insert(indices_generated.end(), {first_indice, second_indice, third_indice});
	}
	return indices_generated;
}

Mesh geo_generation::plane_generation::generatePlane(size_t rows, size_t columns) noexcept {
	Vertices vertices;
	Indices indices;
	indices = generatePlaneIndices(rows, columns);
	vertices = generatePlaneVertices(rows, columns);
	indices.shrink_to_fit();
	vertices.shrink_to_fit();
	Mesh mesh = {vertices, indices};
	return mesh;
}

const std::vector<Mesh> geo_generation::geo_data_to_mesh::streetGeneration(
		GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept {
	std::vector<Mesh> mesh = {};
	int index_counter = 0;
	std::vector<Node>& nodes = geo_data_container.getNodes();
	std::vector<Way>& ways = geo_data_container.getWays();
	Vertices vertices = {};
	for (auto& way : ways) {
		VertexPosition vertex = {};
		Indices indices = {};
		std::vector<int> street_nodes = way.getNodes();
		for (auto& node : street_nodes) {
			for (int i = 0; i < nodes.size(); i++) {
				if (nodes.at(i).getNodeData().id == node) {
					vertex[0] = nodes.at(i).getNodeData().lat * 500.0 - lat_offset;
					vertex[1] = 0.0f;
					vertex[2] = nodes.at(i).getNodeData().lon * 500.0 - lon_offset;
					vertices.push_back(vertex);
					indices.push_back(index_counter);
					index_counter++;
				}
			}
		}
		mesh.push_back({vertices, indices});
	}
	mesh.shrink_to_fit();
	return mesh;
}

const Mesh geo_generation::plane_generation::earClippingAlgorithm(Vertices& vertices, Indices& indices) noexcept {
	Mesh mesh;
	unsigned int number_indices = indices.size();

	if (indices.empty()) {
		indices.resize(vertices.size());
		for (size_t i = 0; i < number_indices; ++i)
			indices[i] = static_cast<unsigned int>(i);
	}

	while (number_indices > 3) {
		bool earFound = false;

		for (size_t i = 0; i < number_indices; ++i) {
			unsigned int prev = indices[(i + number_indices - 1) % number_indices];
			unsigned int curr = indices[i];
			unsigned int next = indices[(i + 1) & number_indices];

			// const float pPrev = vertices[prev];
		}
	}
}

const std::vector<Mesh> geo_generation::geo_data_to_mesh::buildingGeneration(
		GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept {
	std::vector<Mesh> mesh = {};
	int index_counter = 0;
	std::vector<Node>& nodes = geo_data_container.getNodes();
	std::vector<Way>& ways = geo_data_container.getWays();
	VertexPosition vertex = {};
	for (auto& way : ways) {
		Vertices vertices = {};
		Indices indices = {};
		std::vector<int> waypoints = way.getNodes();
		for (auto& waypoint : waypoints) {
			for (int i = 0; i < nodes.size(); i++) {
				if (nodes.at(i).getNodeData().id == waypoint) {
					vertex[0] = nodes.at(i).getNodeData().lat * 500.0 - lat_offset;
					vertex[1] = 0.0f;
					vertex[2] = nodes.at(i).getNodeData().lon * 500.0 - lon_offset;
					vertices.push_back(vertex);
					indices.push_back(index_counter);
					index_counter++;

					vertex[0] = nodes.at(i).getNodeData().lat * 500.0 - lat_offset;
					vertex[1] = 0.5f;
					vertex[2] = nodes.at(i).getNodeData().lon * 500.0 - lon_offset;
					vertices.push_back(vertex);
					indices.push_back(index_counter);
					index_counter++;
				}
			}
		}
		mesh.push_back({vertices, indices});
	}
	mesh.shrink_to_fit();
	return mesh;
}