#include "../include/globalVar.h"

const float TWO_PI = 6.28318530717958647692f;
const float DEFAULT_ROT_SPEED_DEG = 45.0f; // degrees per second

bool ShouldAddSkyBox = false;
bool ShouldAddTextures = false;

const int MAIN_GRID = 0; // this is for the editor grid
const int OBJ_CUBE = 1;
const int OBJ_PLANE = 2; // use ffor walls and stuff
const int OBJ_CIRCLE = 3;
const int OBJ_LINE = 4;
const int OBJ_SPHERE = 5;
const int OBJ_CYLINDER = 6; 
const int OBJ_TORUS = 7;
const int OBJ_GRID = 8;
const int OBJ_CONE = 9;
const int OBJ_PYRAMID = 10;
const int OBJ_TRIANGEL = 11;
const int OBJ_EDITABLE_CUBE = 12; // cube with extra verts for wireframe edge highlighting when selected in editor
const int OBJ_EDITABLE_PLANE = 13; // plane with extra verts for wireframe edge highlighting when selected in editor

const int OBJ_OBJ_MODEL = 15; // generic OBJ model loaded from file.
const int GLTF_OBJ_MODEL = 16; // generic GLTF model loaded from file.

const int SKY_OBJ = 30; // for skybox
//const int SKY_DOME_OBJ = 31; // reserved for special skybox objects
//const int SKY_PBR_OBJ = 32; // reserved for skybox PBR version with multiple textures (albedo, normal, roughness etc)

std::string modelPathObj = "";

const int OBJ_FLOOR = 20; // a large plane to serve as the floor.
const int OBJ_TILE = 21;  // a smaller cube to serve as a tile for floor or wall construction,
//can be repeated and textured for variety without needing large textures or UV mapping
// Lighting
const int OBJ_LIGHT = 40;
const int OBJ_LIGHT_AMBIENT = 41;
const int OBJ_LIGHT_SPOT = 42;

