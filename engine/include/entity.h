#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp> // <- required for glm::translate
#include <string>
#include <vector>
#include <memory>
#include "../include/log.h"
#include "window.h"
#include "../include/globalVar.h"
#include "../include/shader.h"
#include "../src/Camera/Camera.h"
#include "../src/Effects/lighting.h"

// Forward-declare Shader to avoid including its header here
class Shader;
class LightManager; // forward declare LightManager to avoid including its header here
enum class LightType : int;
struct EditorObj { // Any Editor object name change from gameObj

    virtual ~EditorObj() = default; // make polymorphic for safe dynamic_cast

    EditorObj()
        : entId(-1),
        entTypeID(-1),
        entObjectIndex(-1),
        entName(),
        position(0.0f),
        scale(1.0f),
        rotation(0.0f),
        modelMatrix(1.0f),
		isRotateY(false),
        isVisible(true),
        tex_ID(0),
        texPath(""),
        //entType(""),
		assetPath("")
    {    }

    int entId;          // individual entity ID
    int entTypeID;      // type of entity ie; plane, cube, npc, pickup etc
    int entObjectIndex; // index to the model object in the model manager Ie; how many objects of this type exist
    std::string entName;

    glm::vec3 position;     // Position of the object
    glm::vec3 scale;        // Scale of the object
    glm::vec3 rotation;     // Rotation of the object
    glm::mat4 modelMatrix;  // Model matrix for transformations

	bool isRotateY;          // whether the entity should rotate around the Y-axis (for simple animation)
    bool isVisible;         // Render or not
	// Textures for game objects like cubes and planes,
    unsigned int tex_ID;
	std::string texPath; // path to the texture file, used for loading and debugging, not used at runtime after texture is loaded
    // used for complex models that have their own materials/textures (like gltf/obj models) but can be applied to them as a single texture
    // if desired (e.g. for quick testing or if the model is untextured)
    
    //std::string entType;    // e.g. "Cube", "Plane", "Floor", "Obj", "Gltf", "Skybox"
    std::string assetPath;  // optional: path to model  "Obj", "Gltf", "Skybox" file used to create this entity

};

class Entity // Give this more thought !!
{
public:
    Entity();
    ~Entity();

    void loadShader(Shader* shader, const glm::mat4& view, const glm::mat4& projection);

    // #############################  New Grid  #########################################
	void CreateMainGrid(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
		int& gridObjIdx, float size = 10.0f, int divisions = 10);
	 // ############################   SKY BOX  #########################################
    void CreateSkyBox(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
        int& skyObjIdx, const std::string& folderPath, const glm::vec3& position = glm::vec3(0.0f));

    void RenderSkyBox(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
        std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& skyIdx, int& selectedEntityId);

	// This is are Editable Mesh system functions, which for now just support a single cube mesh and a plane
    // that can be modified in the editor, but we can expand it later as needed.
    void CreateEditableCube(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
        int& EditableCubeObjIdx, const glm::vec3& position = glm::vec3(0.0f),
        const std::string& texturePath = "");

    void RenderEditableMeshes(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
        std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& selectedEntityId);

    void CreateEditablePlane(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
        int& EditablePlaneObjIdx, const glm::vec3& position = glm::vec3(0.0f), 
        const std::string& texturePath = "");

    void RenderEditablePlane(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
        std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& EditablePlaneObjIdx, int& selectedEntityId);

	// ################################################# End Editable Mesh system functions #############################################
   
	// Gltf Model files
    void CreateGltfFromFile(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
        int& m_modelGltfIdx, const std::string& modelPath, const glm::vec3& position = glm::vec3(0.0f));
    void RenderGltfModel(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
        std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& m_modelGltfIdx, int& selectedEntityId);

    // Obj Model files
    void CreateObjFromFile(std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex,
        int& m_modelObjIdx, const std::string& modelPath, const glm::vec3& position = glm::vec3(0.0f));
    void RenderObjModel(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
        std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& m_modelObjIdx, int& selectedEntityId);
    
    // ############################   LIGHTING #######################################
    void CreateLightSprite(std::vector<std::unique_ptr<EditorObj>>& entVector,
        int& currentIndex, int& LightIdx, const glm::vec3& position, LightType type,
        const std::string& texFilename = "");

    void RenderLightSprite(Shader* shader, const glm::mat4& view, const glm::mat4& projection,
        std::vector<std::unique_ptr<EditorObj>>& entVector, int& currentIndex, int& LightIdx,
        int& selectedEntityId, LightManager* lm = nullptr);

    // ############################   END LIGHTING #######################################


    bool SetTextureForEditorObj(EditorObj* obj, const std::string& path);
    // Name change SetTextureForEditorObj and EditorObj

private:
   
    
};

// ################################################ Class Entity Ends #####################################################
class MainGrid : public EditorObj {

public:
    GLuint GridVAO, GridVBO;
    std::vector<float> gridVertices;

    MainGrid(int gridObjIdx, const std::string& name, float size, int divisions) {
        entId = gridObjIdx;
        entName = name;
        //entObjectIndex = gridObjIdx;
        entTypeID = MAIN_GRID; // from globalVar.h = 2

        // default transform
        position = glm::vec3(0.0f);
        scale = glm::vec3(1.0f);
        rotation = glm::vec3(0.0f);
        modelMatrix = glm::mat4(1.0f);
        gridVertices = createGridVertices(size, divisions);
        SetUp();
    }

    std::vector<float> createGridVertices(float size, int divisions) {
        std::vector<float> vertices;
        float step = size / divisions;
        float halfSize = size / 2.0f;

        for (int i = 0; i <= divisions; ++i) {
            float coord = -halfSize + i * step;
            // Vertical lines
            vertices.push_back(coord);
            vertices.push_back(0.0f);
            vertices.push_back(-halfSize);
            vertices.push_back(coord);
            vertices.push_back(0.0f);
            vertices.push_back(halfSize);
            // Horizontal lines
            vertices.push_back(-halfSize);
            vertices.push_back(0.0f);
            vertices.push_back(coord);
            vertices.push_back(halfSize);
            vertices.push_back(0.0f);
            vertices.push_back(coord);
        }
        return vertices;
    }

    void SetUp() {
        glGenVertexArrays(1, &GridVAO);
        glGenBuffers(1, &GridVBO);

        glBindVertexArray(GridVAO);
        glBindBuffer(GL_ARRAY_BUFFER, GridVBO);
        glBufferData(GL_ARRAY_BUFFER, gridVertices.size() * sizeof(float), gridVertices.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
    }

    //void DrawGrid() const override {
    void DrawGrid() {
        glBindVertexArray(GridVAO);
        glDrawArrays(GL_LINES, 0, gridVertices.size() / 3);
        glBindVertexArray(0);
    }

};




// #################################################### End Grid ##########################################################
class CubeModel : public EditorObj {
public:
    GLuint CVAO, CVBO;

    CubeModel(int idx, const std::string& name, int Cubeobjidx) {
        entId = idx;
        entName = name;
        entObjectIndex = Cubeobjidx;
        entTypeID = OBJ_CUBE; // from globalVar.h = 2

        // default transform
        position = glm::vec3(0.0f);
        scale = glm::vec3(1.0f);
        rotation = glm::vec3(0.0f);
        modelMatrix = glm::mat4(1.0f);


        GLfloat vertices[] = { //  Normal         Tex cords
       -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f,
       -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 1.0f,
       -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f,

       -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 1.0f, 1.0f,
       -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 1.0f,
       -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.0f, 0.0f,

       -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
       -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
       -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
       -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
       -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
       -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,

        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f,

       -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 0.0f,
       -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 0.0f,
       -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 1.0f,

       -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,0.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,1.0f, 0.0f,
       -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,0.0f, 0.0f,
       -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,0.0f, 1.0f

        };
        		

        glGenVertexArrays(1, &CVAO);
        glGenBuffers(1, &CVBO);

        glBindVertexArray(CVAO);
        // vertices
        glBindBuffer(GL_ARRAY_BUFFER, CVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
		// vertices position
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        // Normal attribute
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        // Texture location 1
        //glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)3);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        glEnableVertexAttribArray(0);
    }

    ~CubeModel() {
        glDeleteVertexArrays(1, &CVAO);
        glDeleteBuffers(1, &CVBO);
    }

    void DrawCube() {

        glBindVertexArray(CVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
    }
private:
};

// Draw the light sprite (a simple plane that always faces the camera, used to represent
// point lights in the scene for visualization/debugging purposes)
class LightSprite : public EditorObj {

public:
    GLuint VAO = 0, VBO = 0, EBO = 0;

    LightSprite(int idx, const std::string& name, int LightIdx) {
        entId = idx;
        entName = name;
        entObjectIndex = LightIdx;
        entTypeID = OBJ_LIGHT; // from globalVar.h = 40

        // default transform
        position = glm::vec3(0.0f);
        scale = glm::vec3(1.0f);
        rotation = glm::vec3(0.0f);
        modelMatrix = glm::mat4(1.0f);


        float vertices[] = {
            //Positions          Normals          Tex coords
             0.5f,  0.5f, 0.0f,  0.0f,0.0f,1.0f,  1.0f, 1.0f,
             0.5f, -0.5f, 0.0f,  0.0f,0.0f,1.0f,  1.0f, 0.0f,
            -0.5f, -0.5f, 0.0f,  0.0f,0.0f,1.0f,  0.0f, 0.0f,
            -0.5f,  0.5f, 0.0f,  0.0f,0.0f,1.0f,  0.0f, 1.0f
        };
        unsigned int indices[] = {
            0, 1, 3,
            1, 2, 3
        };

        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);

        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
        // Vertex positions
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        // Normal attribute
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        // Texture coordinates
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    ~LightSprite() {
        if (VAO) { glDeleteVertexArrays(1, &VAO); VAO = 0; }
        if (VBO) { glDeleteBuffers(1, &VBO); VBO = 0; }
        if (EBO) { glDeleteBuffers(1, &EBO); EBO = 0; }
    }

    void DrawLight() {
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0); // using indices
        glBindVertexArray(0);
    }

private:

};
