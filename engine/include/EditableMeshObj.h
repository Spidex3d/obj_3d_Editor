#pragma once
#include "../include/entity.h"
#include "EditableMesh.h"
// cube
class EditableMeshObj : public EditorObj {
public:
    EditableMesh mesh;

    EditableMeshObj(int id, const std::string& name) {
        entId = id;
        entName = name;
        entTypeID = OBJ_EDITABLE_CUBE; // custom type id for editable mesh
        position = glm::vec3(0.0f);
        scale = glm::vec3(1.0f);
        modelMatrix = glm::mat4(1.0f);
    }

    void Upload() {
        mesh.RecomputeNormals();
        mesh.UploadToGPU();
    }

    void UpdateGPU() {
        mesh.RecomputeNormals();
        mesh.UpdateGPUData();
    }

    void Draw() {
        mesh.Draw();
    }
};
// plane
class EditablePlaneMeshObj : public EditorObj {
public:
    EditableMesh mesh;

    EditablePlaneMeshObj(int id, const std::string& name) {
        entId = id;
        entName = name;
        entTypeID = OBJ_EDITABLE_PLANE; // custom type id for editable mesh
        position = glm::vec3(0.0f);
        scale = glm::vec3(1.0f);
        modelMatrix = glm::mat4(1.0f);
    }

    void Upload() {
        mesh.RecomputeNormals();
        mesh.UploadToGPU();
    }

    void UpdateGPU() {
        mesh.RecomputeNormals();
        mesh.UpdateGPUData();
    }

    void Draw() {
        mesh.Draw();
    }
};







