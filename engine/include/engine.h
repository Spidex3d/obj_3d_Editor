// src/engine.h
#pragma once
#include "window.h"
//#include "input.h"
#include <memory>
#include <chrono>
#include <vector>

#include "../src/Camera/Camera.h" // <-- new Camera class
#include "../src/Input/EditorInput.h" // Editor input handling
// Forward-declare to avoid pulling shader header into every consumer
class Shader;

#include "entity.h" // Engine will own the Entity and the entity vector
#include "EditableMesh.h"
#include "../src/Sky/skyBox.h"
#include "../src/Effects/lighting.h"
#include <glm/gtc/matrix_inverse.hpp> // optional, glm::inverse already available via gtc/matrix_transform if included


struct EngineConfig {
    WindowConfig windowConfig;
    bool enableImGui = false;
    bool enableDocking = true;
    float clearColor[4] = { 0.12f, 0.15f, 0.18f, 1.0f };
};
const ImVec4 COLOR_LIGHTBLUE(0.43f, 0.7f, 0.89f, 1.0f);

class Engine {
public:
    

    Engine();
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    // ######################### save / load scene ##########################################
    bool SaveScene(const std::string& path);
    bool LoadScene(const std::string& path);

	void AddDefaultAmbientLight(); // helper to add a default ambient light to the scene with a visual marker entity

    bool Initialize(const EngineConfig& config);
    void Run();
    void Tick(float dt);
    void RequestExit();
    bool IsRunning() const;
    SpxWindow* GetWindow();
    void Shutdown();

    int GetSelectedEntityIndex() const { return m_selectedEntityIndex; }  // use for selecting entity in UI
    void SetSelectedEntityIndex(int idx) { m_selectedEntityIndex = idx; } // set from UI

    void AddGltf(const std::string& modelPath, const glm::vec3& pos);
	void AddObj(const std::string& modelPath, const glm::vec3& pos); // Add an obj model to the scene at the given position (default center)

	// New Action handler to it's own function for better organization removed from Initialize and added to the window and input callbacks
	void HandleActionCommand(const std::string& cmd); 
    // Access camera
    Camera& GetCamera() { return m_camera; }
	

    int m_modelObjIdx;  // obj files 
    int m_modelGltfIdx; // gltf files

private:
    //int m_score = 0; // simple score tracking for pickups, etc. in your game logic and display in UI as needed
    // All varibles with  leading m_ for member variables that I have looked at and understand what they do
    EngineConfig m_config;
    std::unique_ptr<SpxWindow> window;
    GLFWwindow* glfwwindow = nullptr;
    std::unique_ptr<EditorInput> m_input;

    // Engine-owned entity state
    std::unique_ptr<Entity> m_entity;
    std::vector<std::unique_ptr<EditorObj>> m_entities;
    int m_currentEntityIndex; //0
   
	int m_tileObjIdx;  // 0 tile object index
    int m_cubeObjIdx;  // 0 cube object index
    int m_planeObjIdx; // 0 plane object index
	int m_floorObjIdx; //0 floor object index
	int m_skyIdx;      // 0 skybox index
	int m_lightObjIdx; // 0 light object index
    

	// Engine-owned lighting state
    std::unique_ptr<LightManager> m_lightManager; //Lighting

    int m_selectedEntityIndex = -1; // -1 = none selected

    // Engine-owned shader for plane rendering
    Shader* m_planeShader = nullptr;
    Shader* m_skyShader = nullptr;

	// ################################### Skybox management new

    // Engine-owned camera (new)
    Camera m_camera = Camera(glm::vec3(0.0f, 0.0f, 5.0f));

    // Collision / pickup tuning
    float m_cameraRadius = 0.5f;   // player/camera collision radius (tune to fit scale)
    float m_pickupRadius = 1.5f;   // distance to auto-pickup health packs
	// Health pack must be a set size for pickup to work correctly 0.5 x 0.5 x 0.5 centered at origin
    // 
    
    // 
    // Collision helpers
    bool SphereIntersectsAABB_World(const glm::vec3& sphereCenterWorld, float radius,
        const glm::mat4& modelMatrix,
        const glm::vec3& aabbMinLocal,
        const glm::vec3& aabbMaxLocal,
        glm::vec3& out_penetrationWorld);

    // Called each Tick to resolve camera collisions and pickups
    void ResolveCameraCollisionsAndPickups();


    bool m_running = false; // main loop flag
    std::chrono::steady_clock::time_point m_lastTime;
    // add other managers/systems as direct members here
    float m_frameDt = 0.0f; // delta time in seconds for current frame (used by render callback)
};






