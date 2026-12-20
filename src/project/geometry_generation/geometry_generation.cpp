#include "project/geometry_generation/geometry_generation.hpp"
#include <iostream>
#include <math.h>
#include <string>
#include <tuple>
#include <vector>

using namespace geo_generation;
using namespace plane_generation;

void const geo_generation::createVertex(Vertices& vertices, Indices& indices, VertexPosition vertex_position) noexcept {
	vertices.push_back(vertex_position);
	indices.push_back(vertices.size());
}

void const geo_generation::createTriangle(
		Vertices& vertices, Indices& indices, VertexPosition& pos_A, VertexPosition& pos_B,
		VertexPosition& pos_C) noexcept {

	const auto base_index = static_cast<Index>(vertices.size());

	vertices.insert(vertices.end(), {pos_A, pos_B, pos_C});
	indices.insert(indices.end(), {base_index, base_index + 1, base_index + 2});
}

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
	return {generatePlaneVertices(rows, columns), generatePlaneIndices(rows, columns)};
}

const std::vector<Mesh> geo_generation::geo_data_to_mesh::streetGeneration(
		GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept {
	std::vector<Mesh> mesh = {};
	int index_counter = 0;
	std::vector<Node>& nodes = geo_data_container.getNodes();
	std::vector<Way>& ways = geo_data_container.getWays();
	for (auto& way : ways) {
		Vertices vertices = {};
		VertexPosition vertex = {};
		Indices indices = {};
		std::vector<int> street_nodes = way.getNodes();
		for (auto& node : street_nodes) {
			for (int i = 0; i < nodes.size(); i++) {
				if (nodes.at(i).getNodeData().id == node) {
					float x_pos = nodes.at(i).getNodeData().lat - lat_offset;
					constexpr float y_pos_bot = 0.0f;
					float z_pos = nodes.at(i).getNodeData().lon - lon_offset;
					geo_generation::createVertex(vertices, indices, {x_pos, y_pos_bot, z_pos});
				}
			}
		}
		mesh.push_back({vertices, indices});
	}
	return mesh;
}

float geo_generation::getTriangleArea(VertexPosition pos_A, VertexPosition pos_B, VertexPosition pos_C) noexcept {
	float area = pos_A[0] * (pos_B[2] - pos_C[2]);
	area += pos_B[0] * (pos_C[2] - pos_A[2]);
	area += pos_C[0] * (pos_A[2] - pos_B[2]);
	area /= 2.0;

	return area;
}

bool geo_generation::checkIsInTriangle(
		VertexPosition pos_A, VertexPosition pos_B, VertexPosition pos_C, VertexPosition pos_test) noexcept {
	float area_original = abs(geo_generation::getTriangleArea(pos_A, pos_B, pos_C));
	bool is_inside = false;
	float area_ABtest = abs(geo_generation::getTriangleArea(pos_A, pos_B, pos_test));
	float area_BCtest = abs(geo_generation::getTriangleArea(pos_B, pos_C, pos_test));
	float area_CAtest = abs(geo_generation::getTriangleArea(pos_C, pos_A, pos_test));
	float area_comb = area_ABtest + area_BCtest + area_CAtest;
	if (area_original >= area_comb) {
		is_inside = true;
	}

	return is_inside;
}

const void geo_generation::plane_generation::earClippingAlgorithm(Vertices& vertices, Indices& indices) noexcept {
	std::vector<std::tuple<Index, VertexPosition>> available_corners;

	for (size_t i = 0; i < indices.size(); ++i) {
		available_corners.emplace_back(indices[i], vertices[i]);
	}

	indices.clear();
	vertices.clear();

	unsigned int index = 1;
	while (available_corners.size() > 3) {
		bool has_intersection = false;
		auto& [index_A, pos_A] = available_corners[index - 1];
		auto& [index_B, pos_B] = available_corners[index];
		auto& [indexLC, pos_C] = available_corners[index + 1];

		for (size_t i = 0; i < available_corners.size(); ++i) {
			if (i == index - 1 || i == index || i == index + 1) {
				continue;
			}

			VertexPosition pos_to_test = std::get<1>(available_corners[i]);
			has_intersection = geo_generation::checkIsInTriangle(pos_A, pos_B, pos_C, pos_to_test);
			if (!has_intersection) {
				break;
			}
		}
		if (!has_intersection) {
			geo_generation::createTriangle(vertices, indices, pos_A, pos_B, pos_C);
			available_corners.erase(available_corners.begin() + index);
		} else {
			index++;
		}
	}
	auto& [index_A, pos_A] = available_corners[0];
	auto& [index_B, pos_B] = available_corners[1];
	auto& [indexLC, pos_C] = available_corners[2];
	geo_generation::createTriangle(vertices, indices, pos_A, pos_B, pos_C);
}

void geo_generation::generateWalls(
		std::vector<int>& waypoints, Vertices& vertices, Indices& indices, Vertices& vertices_roof,
		Indices& indices_roof, std::vector<Node>& nodes, double lat_offset, double lon_offset) noexcept {
	float x_pos = 0.0;
	float z_pos = 0.0;
	float x_pos_prev = 0.0;
	float z_pos_prev = 0.0;
	constexpr float y_pos_bot = 0.0f;
	constexpr float y_pos_top = 0.5f;
	for (unsigned int index = 0; index < waypoints.size() - 1; index++) {
		auto waypoint = waypoints[index];
		auto next_waypoint = waypoints[index + 1];
		for (int i = 0; i < nodes.size(); i++) {
			if (nodes.at(i).getNodeData().id == waypoint) {
				x_pos = nodes.at(i).getNodeData().lat - lat_offset;
				x_pos *= 0.1;
				std::cout << "position x: " << nodes.at(i).getNodeData().lat << "  :  " << x_pos << "\n";
				z_pos = nodes.at(i).getNodeData().lon - lon_offset;
				z_pos *= 0.1;
				std::cout << "position y: " << nodes.at(i).getNodeData().lon << "  :  " << z_pos << "\n";
			}
			if (nodes.at(i).getNodeData().id == next_waypoint) {
				x_pos_prev = nodes.at(i).getNodeData().lat - lat_offset;
				x_pos_prev *= 0.1;
				z_pos_prev = nodes.at(i).getNodeData().lon - lon_offset;
				z_pos_prev *= 0.1;
			}
		}
		VertexPosition pos_A = {x_pos_prev, y_pos_bot, z_pos_prev};
		VertexPosition pos_B = {x_pos, y_pos_bot, z_pos};
		VertexPosition pos_C = {x_pos_prev, y_pos_top, z_pos_prev};
		VertexPosition pos_D = {x_pos, y_pos_top, z_pos};
		geo_generation::createTriangle(vertices, indices, pos_A, pos_B, pos_C);
		geo_generation::createTriangle(vertices, indices, pos_B, pos_D, pos_C);
		geo_generation::createVertex(vertices_roof, indices_roof, {x_pos, y_pos_top, z_pos});
	}
}

const std::vector<Mesh> geo_generation::geo_data_to_mesh::buildingGeneration(
		GeoDataContainer& geo_data_container, double lat_offset, double lon_offset) noexcept {
	std::vector<Mesh> mesh = {};
	std::vector<Way>& buildings = geo_data_container.getWays();
	std::vector<Node>& nodes = geo_data_container.getNodes();
	for (auto& single_building : buildings) {
		Vertices vertices = {};
		Indices indices = {};
		Vertices vertices_roof = {};
		Indices indices_roof = {};
		std::vector<int> waypoints = single_building.getNodes();
		geo_generation::generateWalls(
				waypoints, vertices, indices, vertices_roof, indices_roof, nodes, lat_offset, lon_offset);
		geo_generation::plane_generation::earClippingAlgorithm(vertices_roof, indices_roof);
		vertices.insert(std::end(vertices), std::begin(vertices_roof), std::end(vertices_roof));
		indices.insert(std::end(indices), std::begin(indices_roof), std::end(indices_roof));
		mesh.push_back({vertices, indices});
	}
	return mesh;
}