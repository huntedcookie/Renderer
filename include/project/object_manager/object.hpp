#pragma once

#include <string>

#include "project/rendering/mesh_object.hpp"

enum class ObjectType { TriangleObject, LineObject, Unknown };

class Object {
private:
	std::string name;
	MeshObject mesh;
	Tags tags;

public:
	Object(std::string name, MeshObject mesh, Tags tags) : name(name), mesh(mesh), tags(tags) {
		this->mesh.generateRenderingBuffers();
	}
	virtual ~Object() = default;
	virtual ObjectType type() const noexcept { return ObjectType::Unknown; }
	const MeshObject& getMeshRef() const noexcept { return mesh; }
	const Tags& getTags() const noexcept { return tags; }
};

class TriangleObject : public Object {
public:
	using Object::Object;
	ObjectType type() const noexcept override { return ObjectType::TriangleObject; }
};
class LineObject : public Object {
public:
	using Object::Object;
	ObjectType type() const noexcept override { return ObjectType::LineObject; }
};