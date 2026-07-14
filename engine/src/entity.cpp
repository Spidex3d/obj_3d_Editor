#include "entity.h"
#include "stb/stb_image.h"
#include "../include/asset_path.h"
#include "../include/log.h"

#include <engine.h>
#include "../src/Textures/textures.h"
#include "../include/shader.h"
#include "../Shaders/ShaderManager.h"
#include "../src/Model_loaders/objLoader.h"
#include "../src/Model_loaders/gltf.h"
#include "../src/Sky/skyBox.h"
#include <memory>
#include <EditableMeshObj.h>

// This is my games engine start date 01/01/2026
// Spidex Engine 
// I hate Programing
// I hate Programing
// I hate Programing
// <It works.>
// I Love Programing



// Note: Entity no longer owns or creates shaders. It receives a Shader* from Engine when rendering.

Entity::Entity() {}
Entity::~Entity() {}
// helper function to set common shader uniforms for all entity types; called by each RenderX function before drawing

void Entity::loadShader(Shader* shader, const glm::mat4& view, const glm::mat4& projection)
{
    shader->Use();
    shader->SetUniformInt("myTexture", 0); // ensure sampler unit 0
    shader->setVec3("u_albedo", glm::vec3(1.0f, 1.0f, 1.0f)); // fallback color
    shader->setVec3("u_lightDir", glm::vec3(0.5f, 1.0f, 0.3f)); // optional
    shader->setVec3("u_lightColor", glm::vec3(1.0f));
    // end new
    shader->setMat4("projection", projection);
    shader->setMat4("view", view);
}


// construct a skybox entity from a file path (for now, we can just set up the cube geometry and load a cubemap texture;
// the actual shader and rendering will be handled in RenderSkyBox)

//void Entity::CreateSkyBox(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
//    int& skyObjIdx, const std::string& folderPath, const glm::vec3& position)
    void Entity::CreateSkyBox(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
        int& skyObjIdx, const std::string& folderPath, const glm::vec3& position)


{
    if (folderPath.empty()) {
        LOG_WARNING("CreateSkyBox: empty folderPath");
        return;
    }

   // std::string name = "Skybox_" + std::to_string(skyObjIdx);
    std::string name = "Skybox";
    auto sky = std::make_unique<LoadSkybox>(currentIndex, name, skyObjIdx);

    // create geometry
    sky->SkyBox();

    // load cubemap images from folder (expects 1 or more matched images)
    //if (!sky->LoadFromFolder(folderPath)) {
    if (!sky->LoadFromFolder(folderPath)) {
    //if (!sky->LoadFromFolder(folderPath)) {
        LOG_WARNING("CreateSkyBox: failed to load textures from " << folderPath);
        // still can push sky (empty) if you want; here we abort
        return;
    }
    // this where we need to set assetPath
    sky->assetPath = folderPath; // store the path in the loader for reference (not used at runtime after loading)
    // set transform
    sky->position = position;
    sky->modelMatrix = glm::translate(glm::mat4(1.0f), sky->position);
    sky->modelMatrix = glm::scale(sky->modelMatrix, sky->scale);

    entVector.push_back(std::move(sky));
    ++currentIndex;
    ++skyObjIdx;
    LOG_INFO("CreateSkyBox: added skybox from " << folderPath);
}
// add a sky to the scene
void Entity::RenderSkyBox(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
    std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& m_SkyIdx, int& selectedEntityId)
{
	// Render the sky box with the given shader, view, and projection matrices.
    // The skybox should ignore the camera's translation to always appear at the same position relative to the camera.
    if (!shader) {
        LOG_WARNING("Entity::RenderSkyBox called without shader; skipping draw.");
        return;
    }

    // Use the shader (should be the skybox shader)
    shader->Use();

    // Render all skybox GameObjs (there will usually be one)
    for (const auto& model : entVector) {
        if (!model) continue;
        if (!model->isVisible) continue;

        if (auto* sky = dynamic_cast<LoadSkybox*>(model.get())) {
            // SkyBox::DrawSkyBox sets view/projection/uniforms and binds cubemap
            sky->DrawSkyBox(shader, view, projection);
        }
    }

}

void Entity::CreateEditableCube(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
    int& EditableCubeObjIdx, const glm::vec3& position, const std::string& texturePath)
{
    stbi_set_flip_vertically_on_load(true);

    auto ed = std::make_unique<EditableMeshObj>(currentIndex, "Editable Cube");

    // convenience lambda to add vertex with uv
    auto addV = [&](const glm::vec3& p, const glm::vec2& uv) {
        return ed->mesh.AddVertex(p, glm::vec3(0.0f), uv);
    };

    // +Z face (front)
    int v0 = addV({ -0.5f, -0.5f,  0.5f }, { 0.0f, 0.0f });
    int v1 = addV({ 0.5f, -0.5f,  0.5f }, { 1.0f, 0.0f });
    int v2 = addV({ 0.5f,  0.5f,  0.5f }, { 1.0f, 1.0f });
    int v3 = addV({ -0.5f,  0.5f,  0.5f }, { 0.0f, 1.0f });
    ed->mesh.AddTriangle(v0, v1, v2);
    ed->mesh.AddTriangle(v0, v2, v3);

    // -Z face (back)
    int v4 = addV({ 0.5f, -0.5f, -0.5f }, { 0.0f, 0.0f });
    int v5 = addV({ -0.5f, -0.5f, -0.5f }, { 1.0f, 0.0f });
    int v6 = addV({ -0.5f,  0.5f, -0.5f }, { 1.0f, 1.0f });
    int v7 = addV({ 0.5f,  0.5f, -0.5f }, { 0.0f, 1.0f });
    ed->mesh.AddTriangle(v4, v5, v6);
    ed->mesh.AddTriangle(v4, v6, v7);

    // +Y face (top)
    int v8 = addV({ -0.5f,  0.5f,  0.5f }, { 0.0f, 0.0f });
    int v9 = addV({ 0.5f,  0.5f,  0.5f }, { 1.0f, 0.0f });
    int v10 = addV({ 0.5f,  0.5f, -0.5f }, { 1.0f, 1.0f });
    int v11 = addV({ -0.5f,  0.5f, -0.5f }, { 0.0f, 1.0f });
    ed->mesh.AddTriangle(v8, v9, v10);
    ed->mesh.AddTriangle(v8, v10, v11);

    // -Y face (bottom)
    int v12 = addV({ -0.5f, -0.5f, -0.5f }, { 0.0f, 0.0f });
    int v13 = addV({ 0.5f, -0.5f, -0.5f }, { 1.0f, 0.0f });
    int v14 = addV({ 0.5f, -0.5f,  0.5f }, { 1.0f, 1.0f });
    int v15 = addV({ -0.5f, -0.5f,  0.5f }, { 0.0f, 1.0f });
    ed->mesh.AddTriangle(v12, v13, v14);
    ed->mesh.AddTriangle(v12, v14, v15);

    // +X face (right)
    int v16 = addV({ 0.5f, -0.5f,  0.5f }, { 0.0f, 0.0f });
    int v17 = addV({ 0.5f, -0.5f, -0.5f }, { 1.0f, 0.0f });
    int v18 = addV({ 0.5f,  0.5f, -0.5f }, { 1.0f, 1.0f });
    int v19 = addV({ 0.5f,  0.5f,  0.5f }, { 0.0f, 1.0f });
    ed->mesh.AddTriangle(v16, v17, v18);
    ed->mesh.AddTriangle(v16, v18, v19);

    // -X face (left)
    int v20 = addV({ -0.5f, -0.5f, -0.5f }, { 0.0f, 0.0f });
    int v21 = addV({ -0.5f, -0.5f,  0.5f }, { 1.0f, 0.0f });
    int v22 = addV({ -0.5f,  0.5f,  0.5f }, { 1.0f, 1.0f });
    int v23 = addV({ -0.5f,  0.5f, -0.5f }, { 0.0f, 1.0f });
    ed->mesh.AddTriangle(v20, v21, v22);
    ed->mesh.AddTriangle(v20, v22, v23);

    // compute normals and upload to GPU
    ed->mesh.RecomputeNormals();
    ed->mesh.UploadToGPU();

    // set transform
    ed->position = position;
    ed->scale = glm::vec3(1.0f);
    ed->modelMatrix = glm::translate(glm::mat4(1.0f), ed->position);
    ed->modelMatrix = glm::scale(ed->modelMatrix, ed->scale);

    // assign texture if provided
    if (!texturePath.empty()) {
        if (!SetTextureForEditorObj(ed.get(), texturePath)) {
            LOG_WARNING("CreateEditableCube: failed to set texture " << texturePath);
        }
    }

    // push and increment
    entVector.push_back(std::move(ed));
    ++currentIndex;
    ++EditableCubeObjIdx;
    LOG_INFO("CreateEditableCube: added editable cube");
}
void Entity::RenderEditableMeshes(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
    std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& selectedEntityId)
{
    if (!shader) {
        LOG_WARNING("Entity::RenderEditableMeshes called without shader; skipping draw.");
        return;
    }

    loadShader(shader, view, projection);

    for (const auto& model : entVector) {
        if (!model) continue;
        if (!model->isVisible) continue;

        if (auto* ed = dynamic_cast<EditableMeshObj*>(model.get())) {
            // per-object model matrix
            shader->setMat4("model", ed->modelMatrix);

            // selection highlight
            int isSelected = (ed->entId == selectedEntityId) ? 1 : 0;
            shader->SetUniformInt("u_selected", isSelected);
            shader->setVec3("u_highlightColor", glm::vec3(0.2f, 0.2f, 0.8f));

            // Does this object have a texture?
            bool hasTex = (ed->tex_ID != 0);
            shader->SetUniformInt("u_useTexture", hasTex ? 1 : 0);

            if (hasTex) {
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, ed->tex_ID);
            }
            else {
                // optionally give each object an albedo color (fallback)
                // you can expose a per-object color in EditorObj, for now use white
                shader->setVec3("u_albedo", glm::vec3(1.0f, 1.0f, 1.0f));
            }

            ed->Draw();

            // cleanup: unbind only if we bound a texture
            if (hasTex) {
                glBindTexture(GL_TEXTURE_2D, 0);
            }
        }
    }

    // reset selection uniform (optional)
    shader->SetUniformInt("u_selected", 0);

}
void Entity::CreateEditablePlane(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
    int& EditablePlaneObjIdx, const glm::vec3& position, const std::string& texturePath)
{
    stbi_set_flip_vertically_on_load(true);

    auto ed = std::make_unique<EditablePlaneMeshObj>(currentIndex, "Editable Plane");

    // convenience lambda to add vertex with uv
    auto addV = [&](const glm::vec3& p, const glm::vec2& uv) {
        return ed->mesh.AddVertex(p, glm::vec3(0.0f), uv);
    };

    
    // -Y face (bottom)
    int v12 = addV({ -0.5f, -0.5f, -0.5f }, { 0.0f, 0.0f });
    int v13 = addV({ 0.5f, -0.5f, -0.5f }, { 1.0f, 0.0f });
    int v14 = addV({ 0.5f, -0.5f,  0.5f }, { 1.0f, 1.0f });
    int v15 = addV({ -0.5f, -0.5f,  0.5f }, { 0.0f, 1.0f });
    ed->mesh.AddTriangle(v12, v13, v14);
    ed->mesh.AddTriangle(v12, v14, v15);

    // compute normals and upload to GPU
    ed->mesh.RecomputeNormals();
    ed->mesh.UploadToGPU();

    // set transform
    ed->position = position;
    ed->scale = glm::vec3(1.0f);
    ed->modelMatrix = glm::translate(glm::mat4(1.0f), ed->position);
    ed->modelMatrix = glm::scale(ed->modelMatrix, ed->scale);

    // assign texture if provided
    if (!texturePath.empty()) {
        if (!SetTextureForEditorObj(ed.get(), texturePath)) {
            LOG_WARNING("CreateEditableCube: failed to set texture " << texturePath);
        }
    }

    // push and increment
    entVector.push_back(std::move(ed));
    ++currentIndex;
    ++EditablePlaneObjIdx;
    LOG_INFO("CreateEditableCube: added editable cube");
}

void Entity::RenderEditablePlane(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
    std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& EditablePlaneObjIdx, int& selectedEntityId)
{
    if (!shader) {
        LOG_WARNING("Entity::RenderEditableMeshes called without shader; skipping draw.");
        return;
    }

    loadShader(shader, view, projection);

    for (const auto& model : entVector) {
        if (!model) continue;
        if (!model->isVisible) continue;

        if (auto* ed = dynamic_cast<EditablePlaneMeshObj*>(model.get())) {
            // per-object model matrix
            shader->setMat4("model", ed->modelMatrix);

            // selection highlight
            int isSelected = (ed->entId == selectedEntityId) ? 1 : 0;
            shader->SetUniformInt("u_selected", isSelected);
            shader->setVec3("u_highlightColor", glm::vec3(0.2f, 0.2f, 0.8f));

            // Does this object have a texture?
            bool hasTex = (ed->tex_ID != 0);
            shader->SetUniformInt("u_useTexture", hasTex ? 1 : 0);

            if (hasTex) {
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, ed->tex_ID);
            }
            else {
                // optionally give each object an albedo color (fallback)
                // you can expose a per-object color in EditorObj, for now use white
                shader->setVec3("u_albedo", glm::vec3(1.0f, 1.0f, 1.0f));
            }

            ed->Draw();

            // cleanup: unbind only if we bound a texture
            if (hasTex) {
                glBindTexture(GL_TEXTURE_2D, 0);
            }
        }
    }

    // reset selection uniform (optional)
    shader->SetUniformInt("u_selected", 0);

}





void Entity::CreateGltfFromFile(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
    int& m_modelGltfIdx, const std::string& modelPath, const glm::vec3& position)
{
    if (modelPath.empty()) {
        LOG_WARNING("CreateGltfFromFile: empty modelPath");
        return;
    }

    LOG_INFO("CreateGltfFromFile: loading " << modelPath);

    // Derive a friendly base name for the object
    size_t p = modelPath.find_last_of("/\\");
    std::string baseName = (p == std::string::npos) ? modelPath : modelPath.substr(p + 1);

    // Determine binary buffer path (for .gltf JSON files that reference a .bin)
    std::string binPath;
    std::string ext;
    {
        size_t dot = modelPath.find_last_of('.');
        if (dot != std::string::npos) ext = modelPath.substr(dot);
        for (auto& c : ext) c = (char)std::tolower((unsigned char)c);
    }

    if (ext == ".gltf") {
        // Parse the JSON to find the first buffer uri if present
        try {
            std::ifstream f(modelPath);
            if (f) {
                json j = json::parse(std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>()));
                if (j.contains("buffers") && j["buffers"].is_array() && !j["buffers"].empty()) {
                    const auto& buf = j["buffers"][0];
                    if (buf.contains("uri") && buf["uri"].is_string()) {
                        std::string uri = buf["uri"].get<std::string>();
                        // ignore data: URIs (embedded)
                        if (!uri.rfind("data:", 0) == 0) {
                            std::string baseDir = modelPath.substr(0, modelPath.find_last_of("/\\") + 1);
                            binPath = baseDir + uri;
                        }
                    }
                }
            }
        }
        catch (const std::exception& e) {
            LOG_WARNING("CreateGltfFromFile: failed parsing gltf JSON to find bin: " << e.what());
            binPath.clear();
        }
    }
    else if (ext == ".glb") {
        // For now, pass empty binPath; your gltf::LoadGLTF may not support .glb parsing.
        binPath = "";
    }
    else {
        // Not a glTF; bail.
        LOG_WARNING("CreateGltfFromFile: unsupported extension: " << ext);
        return;
    }

    // Create loader instance (gltf derives from EditorObj)
    auto loader = std::make_unique<gltf>(currentIndex, baseName, m_modelGltfIdx);

    // Try to load (LoadGLTF returns bool)
    bool ok = loader->LoadGLTF(modelPath, binPath);

    // this is where we need to set assetPath
    loader->assetPath = modelPath, binPath; // store the path in the loader for reference (not used at runtime after loading)


    if (!ok || !loader->IsLoaded()) {
        LOG_WARNING("CreateGltfFromFile: gltf loader failed for " << modelPath << " - adding fallback cube");

        auto fallback = std::make_unique<CubeModel>(currentIndex, baseName + "_fallback", m_modelGltfIdx);
        fallback->position = position;
        fallback->modelMatrix = glm::translate(glm::mat4(1.0f), fallback->position);
        fallback->modelMatrix = glm::scale(fallback->modelMatrix, fallback->scale);
        entVector.push_back(std::move(fallback));
        ++currentIndex;
        ++m_modelGltfIdx;
        return;
    }

    // Set transform on loader and push into engine entity vector
    loader->position = position;
    loader->scale = glm::vec3(1.0f);
    loader->modelMatrix = glm::translate(glm::mat4(1.0f), loader->position);
    loader->modelMatrix = glm::scale(loader->modelMatrix, loader->scale);

    // IMPORTANT: LoadGLTF already created VAO/VBO/EBO & textures inside loader (LoadGLTFMesh).
    // Push into the main entity list so Engine will render it.
    entVector.push_back(std::move(loader));

    ++currentIndex;
    ++m_modelGltfIdx;
}
void Entity::RenderGltfModel(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
    std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& m_modelGltfIdx, int& selectedEntityId)
{
    if (!shader) {
        LOG_WARNING("Entity::RenderGltfModel called without shader; skipping draw.");
        return;
    }

    // Setup shared shader uniforms (projection/view etc.)
    loadShader(shader, view, projection);

    // derive camera world position from view matrix: inverse(view) * (0,0,0,1)
    glm::mat4 invView = glm::inverse(view);
    glm::vec3 viewPos = glm::vec3(invView * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
    shader->setVec3("u_viewPos", viewPos);

    for (const auto& model : entVector) {
        if (!model) continue;
        if (!model->isVisible) continue;

        if (auto* gltfModel = dynamic_cast<gltf*>(model.get())) {
            // set model matrix (same for all submeshes)
            shader->setMat4("model", gltfModel->modelMatrix);

            // selection highlight (per-model)
            int isSelected = (gltfModel->entId == selectedEntityId) ? 1 : 0;
            shader->SetUniformInt("u_selected", isSelected);
            shader->setVec3("u_highlightColor", glm::vec3(0.2f, 0.2f, 0.8f));

            // For each submesh set per-material uniforms and draw
            for (const auto& sub : gltfModel->m_mesh.submeshes) {
                // baseColor texture presence?
                bool hasTex = (sub.textures.find("baseColor") != sub.textures.end() && sub.textures.at("baseColor") != 0);
                shader->SetUniformInt("u_useTexture", hasTex ? 1 : 0);

                // set albedo (baseColorFactor) as fallback
                shader->setVec3("u_albedo", sub.baseColorFactor);

                // set shininess & specular color
                // NOTE: use your Shader float setter if named differently
                shader->SetUniformFloat("u_shininess", sub.shininess);
                shader->setVec3("u_specularColor", sub.specularFactor);

                // bind baseColor to texture unit 0 if present
                if (hasTex) {
                    GLuint tex = sub.textures.at("baseColor");
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D, tex);
                }

               
                // draw submesh
                if (sub.vao != 0 && sub.indexCount > 0) {
                    glBindVertexArray(sub.vao);
                    glDrawElements(GL_TRIANGLES, (GLsizei)sub.indexCount, GL_UNSIGNED_INT, 0);
                    glBindVertexArray(0);
                }

                // unbind texture if bound
                if (hasTex) {
                    glBindTexture(GL_TEXTURE_2D, 0);
                }
            }

            // reset active texture
            glActiveTexture(GL_TEXTURE0);
        }
    }

    // reset selection uniform (optional)
    shader->SetUniformInt("u_selected", 0);

}


void Entity::CreateObjFromFile(std::vector<std::unique_ptr<EditorObj>>& entVector,
    int& currentIndex, int& modelObjIdx, const std::string& modelPath, const glm::vec3& position)
{
    if (modelPath.empty()) {
        LOG_WARNING("CreateObjFromFile: empty modelPath");
        return;
    }

    LOG_INFO("CreateObjFromFile: loading " << modelPath);

    stbi_set_flip_vertically_on_load(true);

    // Derive a short name from the filename for the loader's name param
    size_t p = modelPath.find_last_of("/\\");
    std::string baseName = (p == std::string::npos) ? modelPath : modelPath.substr(p + 1);

    // Construct loader (objLoader inherits EditorObj)
    auto loader = std::make_unique<objLoader>(currentIndex, baseName, modelObjIdx);

    // Try to load the OBJ file
    bool ok = loader->Loadobj(modelPath);

    // this where we need to set assetPath
	loader->assetPath = modelPath; // store the path in the loader for reference (not used at runtime after loading)



    if (!ok) {
        LOG_WARNING("CreateObjFromFile: objLoader failed to load " << modelPath << " - adding fallback cube");
        // Fallback: create a CubeModel so something appears
        auto fallback = std::make_unique<CubeModel>(currentIndex, baseName + "_fallback", modelObjIdx);
        fallback->position = position;
        fallback->modelMatrix = glm::translate(glm::mat4(1.0f), fallback->position);
        fallback->modelMatrix = glm::scale(fallback->modelMatrix, fallback->scale);
        entVector.push_back(std::move(fallback));
        ++currentIndex;
        ++modelObjIdx;
        return;
    }

    // Prepare GPU buffers (VAO/VBO) from loaded vertex data
    loader->objModels();

    // Set transform and other properties
    loader->position = position;
    loader->scale = glm::vec3(1.0f);
    loader->modelMatrix = glm::translate(glm::mat4(1.0f), loader->position);
    loader->modelMatrix = glm::scale(loader->modelMatrix, loader->scale);

    // If you want to set a texture path on the EditorObj wrapper, use loader->texPath / loader->tex_ID accordingly.
    // Push into the entity vector (Engine will own and render it)
    entVector.push_back(std::move(loader));

    ++currentIndex;
    ++modelObjIdx;
}

void Entity::RenderObjModel(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
    std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& /*unused*/, int& selectedEntityId)
{
    if (!shader) {
        LOG_WARNING("Entity::RenderObjModel called without shader; skipping draw.");
        return;
    }
	loadShader(shader, view, projection);
    
    for (const auto& model : entVector) {
        if (!model) continue;
        if (!model->isVisible) continue;

        // objLoader derives from EditorObj; render only those
        if (auto* objmodel = dynamic_cast<objLoader*>(model.get())) {
            
            // new
            // texture usage: ask the loader whether it has a diffuse texture
            bool hasTex = objmodel->HasDiffuseTexture();
            shader->SetUniformInt("u_useTexture", hasTex ? 1 : 0);
            // end new

            shader->setMat4("model", objmodel->modelMatrix);

            int isSelected = (objmodel->entId == selectedEntityId) ? 1 : 0;
            shader->SetUniformInt("u_selected", isSelected);
            shader->setVec3("u_highlightColor", glm::vec3(0.2f, 0.2f, 0.8f));

            if (hasTex) {
                GLuint tex = objmodel->GetFirstDiffuseTexture();
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, tex);
            }

            // Let the loader draw its VAO and bind textures as implemented in objDrawModels()
            objmodel->objDrawModels();

            // Unbind textures (objDrawModels already does this), but keep shader state consistent
            if (hasTex) {
                glBindTexture(GL_TEXTURE_2D, 0);
            }
        }
    }

    shader->SetUniformInt("u_selected", 0);
}

void Entity::CreateLightSprite(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& LightIdx,
    const glm::vec3& position, LightType type, const std::string& texFilename)
{
    stbi_set_flip_vertically_on_load(true);
    
        // Choose a friendly name depending on type
        std::string name;
        std::string texFile;
        switch (type) {
        case LightType::Ambient:
            name = "Ambient Light";
            texFile = texFilename.empty() ? "sun_01.png" : texFilename;
            break;
        case LightType::Spot:
            name = "Spot Light";
            texFile = texFilename.empty() ? "Spot_01.png" : texFilename;
            break;
        default:
            name = "Light";
            texFile = texFilename.empty() ? "sun_01.png" : texFilename;
            break;
        }
    
        auto newLight = std::make_unique<LightSprite>(currentIndex, name, LightIdx);
    
        newLight->position = position;
        newLight->scale = glm::vec3(1.0f);
    
        // Build TRS: translate * scale
        newLight->modelMatrix = glm::translate(glm::mat4(1.0f), newLight->position);
        newLight->modelMatrix = glm::scale(newLight->modelMatrix, newLight->scale);
    
        // Load texture via SetTextureForEditorObj using a path from your assets (TEXTURE_PATH / LIGHT_PATH)
        std::string texPath = GetAssetPath(LIGHT_PATH); // LIGHT_PATH constant you used earlier
        std::string full = texPath + texFile;
    
        if (!SetTextureForEditorObj(newLight.get(), full)) {
            LOG_WARNING("CreateLightSprite: Failed to set texture: " << full);
        }
        else {
            LOG_INFO("CreateLightSprite: texture loaded tex_ID=" << newLight->tex_ID << " path=" << newLight->texPath);
        }
    
        // Optionally store type on the EditorObj (add a small int field if you want). For now, entName differentiates.
        entVector.push_back(std::move(newLight));
        ++currentIndex;
        ++LightIdx;
}


void Entity::RenderLightSprite(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
    std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& LightIdx, int& selectedEntityId, LightManager* lm)
{
    if (!shader) {
        shader = ShaderManager::Sprite();
    }
    if (!shader) {
        LOG_WARNING("Entity::RenderLightSprite: no sprite shader available; skipping");
        return;
    }

    shader->Use();
    // set common uniforms (myTexture/unit 0, projection/view)
    loadShader(shader, view, projection);

    // If sprite shader needs specific uniforms: lightPos and scale are defined in sprite.vert
    // We'll set them per-sprite below before drawing each sprite.

    for (const auto& model : entVector) {
        if (!model) continue;
        if (!model->isVisible) continue;
        if (auto* light = dynamic_cast<LightSprite*>(model.get())) {
            // compute world-space position (stored in model->position)
            shader->setMat4("model", light->modelMatrix);

            // for the sprite.vert inputs:
            // set the lightPos uniform (vec3)
            shader->setVec3("lightPos", light->position);
            // set the scale uniform (float)
            shader->SetUniformFloat("scale", light->scale.x); // assuming uniform scale.x

            shader->SetUniformInt("u_useTexture", light->tex_ID ? 1 : 0);
            if (light->tex_ID) {
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, light->tex_ID);
                // Ensure sprite shader samples the uniform name used in fragment: 'spriteTexture'
                // your Shader class SetUniformInt("spriteTexture", 0) might be necessary once - loadShader currently sets "myTexture". If sprite shader uses 'spriteTexture', set it here:
                shader->SetUniformInt("spriteTexture", 0);
            }

            light->DrawLight();

            if (light->tex_ID) glBindTexture(GL_TEXTURE_2D, 0);
        }
    }


}


// ############################################## End Light Sprite ##############################################

bool Entity::SetTextureForEditorObj(EditorObj* obj, const std::string& path)
{
    if (!obj) return false;

    // If same path, nothing to do
    if (!path.empty() && path == obj->texPath) return true;

    // Unload old texture (by path if available, fallback to ID)
    if (!obj->texPath.empty()) {
        TextureManager::Unload(obj->texPath);
        obj->texPath.clear();
    }
    else if (obj->tex_ID != 0) {
        // manager supports unloading by ID too
        TextureManager::Unload(obj->tex_ID);
    }
    obj->tex_ID = 0;

    if (!path.empty()) {
        GLuint tex = TextureManager::Load(path);
        if (tex == 0) {
            LOG_ERROR("SetTextureForEditorObj: Failed to load " << path.c_str());
            return false;
        }
        obj->tex_ID = tex;
        obj->texPath = path;
    }
    return true;
}
