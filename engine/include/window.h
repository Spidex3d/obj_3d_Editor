#pragma once
#include <glad/glad.h> // for GLuint & GL calls used by framebuffer helpers
#include <functional>
#include <string>
#include <imgui\ImGuiAF.h>
#include <imgui\imgui.h>
#include <imgui\imgui_internal.h>
#include "../src/Textures/textures.h"

// Ensure GLFW doesn't include OpenGL headers (safe when glad is used to load GL)
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>


struct WindowConfig {
    int width = 1280;
    int height = 720;
    const char* title = "SPXEngine";
    bool resizable = true;
    bool vsync = true;
};

//class Engine; // forward declaration
class LightManager;

class SpxWindow {
public:
    using ResizeCallback = std::function<void(int width, int height)>;
    using RenderCallback = std::function<void()>; // called while FBO is bound so Engine can render into it
    using ActionCallback = std::function<void(const std::string&)>; // called when UI requests an action

    explicit SpxWindow(const WindowConfig& config);
    ~SpxWindow();

    // Non-copyable
    SpxWindow(const SpxWindow&) = delete;
    SpxWindow& operator=(const SpxWindow&) = delete;

    void SetIcon(GLFWwindow* window); // set window icon from image file

    // #### ImGui integration requires access to the GLFWwindow* ####
    void SetUpImGui(GLFWwindow* window);
    void NewImguiFrame(GLFWwindow* window);

    // Docking control
    void SetEnableDocking(bool enabled);
    bool GetEnableDocking() const;
    void MainDockSpace(bool* p_open); // docking space

    // Main scene window + framebuffer helpers
    void MainSceneWindow(GLFWwindow* window); // drawing UI window that will display the FBO
	void MainScreenMenu(GLFWwindow* window); // main glfw menu bar
	void EnvironmentExplorer(GLFWwindow* window); // environment explorer window Sky and lighting fog particals
	void HelpAbout(GLFWwindow* window); // help and about dialog works on a button 
   
    
    void Creat_FrameBuffer();                 // create or recreate the framebuffer using current size
    void Bind_Framebuffer();                  // bind the offscreen FBO for rendering
    void Unbinde_Frambuffer();                // unbind (return to default framebuffer)
    void Rescale_frambuffer(float width, float height); // recreate at given pixel size

    
    // Render callback management
    void SetRenderCallback(RenderCallback cb);
    // Framebuffer info accessors (pixel size and color texture id)
    int GetFramebufferWidth() const;
    int GetFramebufferHeight() const;
    GLuint GetFramebufferColorTexture() const; 
    // ##################################################### Picking ########################################################
    ImVec2 GetSceneViewportPos() const { return m_sceneViewportPos; }
    ImVec2 GetSceneViewportSize() const { return m_sceneViewportSize; }

    // Scene-hover accessor (true while the "Main scene" window is hovered)
    bool IsSceneWindowHovered() const { return m_sceneWindowHovered; }


	void RenderImGui(GLFWwindow* window); // finish ImGui frame and render
    void ImGuiShutdown();

    bool IsValid() const;
    bool ShouldClose() const;
    void PollEvents();     // calls glfwPollEvents()
    void SwapBuffers();    // swaps this window's buffers

    int GetWidth() const;
    int GetHeight() const;

    void SetVSync(bool enabled);
    void SetResizeCallback(ResizeCallback cb);
    // Action callback management (UI -> engine commands)
    void SetActionCallback(ActionCallback cb);

    // Return opaque native window pointer (GLFWwindow*)
    void* GetNativeWindow() const;

    std::string openFileDialog();

    std::string openSaveFileDialog(const char* defaultExt = "spxscene", const char* filter = "Scene Files\0*.spx\0All Files\0*.*\0\0");

    std::string openFolderDialog();

    void SetShowSkyWindow(bool show) { showSkyWindow = show; }
    bool IsSkyWindowVisible() const { return showSkyWindow; }

    // Lighting
    void SetLightManager(LightManager* lm) { m_lightManager = lm; }

    
private:
    // add to private members:
    int m_EditMode = 0;
	int m_AddObjects = 0;
	bool showSkyWindow = false; // whether to show the skybox in the scene (toggled by checkbox in Environment Explorer)
    bool showWindow = false; // whether to show the Help/About dialog (toggled by clicking the Help button in the toolbar or menu)
    // callback
    static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);

    // glfw window + config
    GLFWwindow* window = nullptr;
    WindowConfig m_config;
    ResizeCallback m_resizeCallback = nullptr;

	std::vector<TexTexture> m_texTextures; // keep track of loaded textures for cleanup (if needed)

    // Framebuffer resources for the main scene view
    GLuint m_fbo = 0;
	GLuint m_fboColor = 0; // color texture
    GLuint m_fboDepth = 0;
    int m_fbWidth = 0;
    int m_fbHeight = 0;

    // Render callback called while FBO is bound
    RenderCallback m_renderCallback = nullptr;
    // Action callback called when UI triggers actions (AddPlane, etc.)
    ActionCallback m_actionCallback = nullptr;
    // Simple refcount so multiple SpxWindow instances don't re-init/terminate GLFW
    static int s_glfwRefCount; // static member declaration

    bool m_enableDocking = true;

    // ##################################################### Picking ########################################################
    ImVec2 m_sceneViewportPos = ImVec2(0, 0);
    ImVec2 m_sceneViewportSize = ImVec2(0, 0);

    // tracks whether the Main scene window is hovered (updated each frame in MainSceneWindow)
    bool m_sceneWindowHovered = false;
	// Buttons for toolbar (using my icons)
    int iconW = 0, iconH = 0;
    GLuint m_playIconTex = 0;
    // Lighting
    LightManager* m_lightManager = nullptr;

};

enum FontIndex : int {
    REG_FONT_INDEX = 0,
    SMALL_FONT_INDEX,
    TINY_FONT_INDEX,
};
#define ICON_MIN_FA 0xe005
#define ICON_MAX_16_FA 0xf8ff
#define ICON_MAX_FA 0xf8ff


//onst float FONT_SIZE = 26.0f; // comic
const float FONT_SIZE = 12.0f; // comic
const float SMALL_FONT_SIZE = 13.0f;
const float TINY_FONT_SIZE = 10.0f;

constexpr const char* FONT_PATH_MAIN_REL = "assets/fonts/comic.ttf";

//constexpr const char* FONT_PATH_MAIN =  "C:/Users/marty/Desktop/SPXEngine/SPXEngine/SpxEngine/engine/assets/fonts/comic.ttf";
constexpr const char* FONT_PATH_MAIN = "assets/fonts/comic.ttf";

constexpr const char* ROBOTO_REG_PATH = "assets/fonts/Roboto-Regular.ttf";
constexpr const char* FA_REG_PATH = "assets/fonts/FA-Regular-400.otf";
constexpr const char* FA_SOLID_PATH = "assets/fonts/FA-Solid-900.otf";

const float MY_FONT_SIZE = 18.0f; // my font
constexpr const char* MY_SOLID_PATH = "vendors/Fonts/MyIconDemo-Regular.ttf"; // my fonts





constexpr const char* EDIT_TYPE_PATH = "assets/textures/texture/"; // Icon for window
constexpr const char* ICON_PATH = "assets/textures/icons/icon.png"; // Icon for window
constexpr const char* ICON_PLAY_BUTTON = "assets/textures/icons/Play.png"; // Icon path for window and toolbar buttons (can be used for any ImageButton in ImGui)
constexpr const char* OBJ_PATH = "assets/Models/objModels/";
constexpr const char* GLTF_PATH = "assets/Models/gltfModels/";
