#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include "mat4.h"
#include "mesh.h"
#include "shader.h"
#include "texture.h"
#include "world.h"
#include <math.h>

#define MAX_BLOCKS 500000
#define RENDER_DISTANCE 50
#define MAX_VISIBLE_BLOCKS 100000  // blocks we can render per frame
float vertices[] = {
    // ===== SIDES (DIRT: V 0.5 → 1.0) =====

    // FRONT (+Z)
    -0.5f, -0.5f, 0.5f, 0.0f, 0.5f, 0.5f, -0.5f, 0.5f, 1.0f, 0.5f, 0.5f, 0.5f,
    0.5f, 1.0f, 1.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f, -0.5f, 0.5f, 0.5f, 0.0f,
    1.0f, -0.5f, -0.5f, 0.5f, 0.0f, 0.5f,

    // BACK (-Z)
    -0.5f, -0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.5f, 0.5f,
    -0.5f, 1.0f, 1.0f, 0.5f, 0.5f, -0.5f, 1.0f, 1.0f, 0.5f, -0.5f, -0.5f, 1.0f,
    0.5f, -0.5f, -0.5f, -0.5f, 0.0f, 0.5f,

    // LEFT (-X)
    -0.5f, 0.5f, 0.5f, 1.0f, 1.0f, -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, -0.5f, -0.5f,
    -0.5f, 0.0f, 0.5f, -0.5f, -0.5f, -0.5f, 0.0f, 0.5f, -0.5f, -0.5f, 0.5f,
    1.0f, 0.5f, -0.5f, 0.5f, 0.5f, 1.0f, 1.0f,

    // RIGHT (+X)
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.5f, -0.5f, -0.5f, 1.0f, 0.5f, 0.5f, 0.5f,
    -0.5f, 1.0f, 1.0f, 0.5f, -0.5f, -0.5f, 1.0f, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f,
    1.0f, 0.5f, -0.5f, 0.5f, 0.0f, 0.5f,

    // ===== TOP (GRASS, corrected orientation) =====
    -0.5f, 0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.5f, 0.5f,
    0.5f, 1.0f, 0.0f,

    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.5f, 0.5f, -0.5f, 1.0f, 0.5f, -0.5f, 0.5f,
    -0.5f, 0.0f, 0.5f,

    -0.5f, -0.5f, -0.5f, 0.0f, 0.5f, 0.5f, -0.5f, 0.5f, 1.0f, 1.0f, -0.5f,
    -0.5f, 0.5f, 0.0f, 1.0f, 0.5f, -0.5f, 0.5f, 1.0f, 1.0f, -0.5f, -0.5f, -0.5f,
    0.0f, 0.5f, 0.5f, -0.5f, -0.5f, 1.0f, 0.5f};
static Mesh square;
static Shader shader;
static unsigned int texture;
static unsigned int instanceVBO;
static int viewLoc, projLoc;

void block_init(float HEIGHT, float WIDTH) {
  square = mesh_create(vertices, sizeof(vertices) / sizeof(vertices[0]));

  glGenBuffers(1, &instanceVBO);
  glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
  glBufferData(GL_ARRAY_BUFFER, MAX_VISIBLE_BLOCKS * sizeof(vec3), NULL,
               GL_DYNAMIC_DRAW);

  glEnableVertexAttribArray(2);
  glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(vec3), (void *)0);
  glVertexAttribDivisor(2, 1);

  char *vertexSrc = loadShaderSource("./shaders/vertex.glsl");
  char *fragmentSrc = loadShaderSource("./shaders/fragment.glsl");

  shader = create_shader(vertexSrc, fragmentSrc);
  texture = load_texture("./asset/block.png");

  shader_use(&shader);

  glUniform1i(glGetUniformLocation(shader.id, "ourTexture"), 0);
  viewLoc = glGetUniformLocation(shader.id, "view");
  projLoc = glGetUniformLocation(shader.id, "proj");

  mat4 proj = mat4_identity();
  mat4_perspective(&proj, 3.1415926f / 4.0f, WIDTH / HEIGHT, 0.1f, 100.0f);
  glUniformMatrix4fv(projLoc, 1, GL_FALSE, proj.m);
}
vec3 cubePositions[MAX_BLOCKS];
int cubeCount = 0;

// Permutation table (Ken Perlin's original)
static int permutation[] = {
    151, 160, 137, 91,  90,  15,  131, 13,  201, 95,  96,  53,  194, 233, 7,
    225, 140, 36,  103, 30,  69,  142, 8,   99,  37,  240, 21,  10,  23,  190,
    6,   148, 247, 120, 234, 75,  0,   26,  197, 62,  94,  252, 219, 203, 117,
    35,  11,  32,  57,  177, 33,  88,  237, 149, 56,  87,  174, 20,  125, 136,
    171, 168, 68,  175, 74,  165, 71,  134, 139, 48,  27,  166, 77,  146, 158,
    231, 83,  111, 229, 122, 60,  211, 133, 230, 220, 105, 92,  41,  55,  46,
    245, 40,  244, 102, 143, 54,  65,  25,  63,  161, 1,   216, 80,  73,  209,
    76,  132, 187, 208, 89,  18,  169, 200, 196, 135, 130, 116, 188, 159, 86,
    164, 100, 109, 198, 173, 186, 3,   64,  52,  217, 226, 250, 124, 123, 5,
    202, 38,  147, 118, 126, 255, 82,  85,  212, 207, 206, 59,  227, 47,  16,
    58,  17,  182, 189, 28,  42,  223, 183, 170, 213, 119, 248, 152, 2,   44,
    154, 163, 70,  221, 153, 101, 155, 167, 43,  172, 9,   129, 22,  39,  253,
    19,  98,  108, 110, 79,  113, 224, 232, 178, 185, 112, 104, 218, 246, 97,
    228, 251, 34,  242, 193, 238, 210, 144, 12,  191, 179, 162, 241, 81,  51,
    145, 235, 249, 14,  239, 107, 49,  192, 214, 31,  181, 199, 106, 157, 184,
    84,  204, 176, 115, 121, 50,  45,  127, 4,   150, 254, 138, 236, 205, 93,
    222, 114, 67,  29,  24,  72,  243, 141, 128, 195, 78,  66,  215, 61,  156,
    180};

static int p[512];

void perlin_init() {
  for (int i = 0; i < 256; i++) {
    p[256 + i] = p[i] = permutation[i];
  }
}

float fade(float t) { return t * t * t * (t * (t * 6 - 15) + 10); }

float lerp(float a, float b, float t) { return a + t * (b - a); }

float grad(int hash, float x, float y) {
  int h = hash & 7; // 8 gradient directions
  float u = h < 4 ? x : y;
  float v = h < 4 ? y : x;
  return ((h & 1) ? -u : u) + ((h & 2) ? -2.0f * v : 2.0f * v);
}

float perlin_noise(float x, float y) {
  int X = (int)floorf(x) & 255;
  int Y = (int)floorf(y) & 255;

  x -= floorf(x);
  y -= floorf(y);

  float u = fade(x);
  float v = fade(y);

  int A = p[X] + Y;
  int AA = p[A];
  int AB = p[A + 1];
  int B = p[X + 1] + Y;
  int BA = p[B];
  int BB = p[B + 1];

  float res =
      lerp(lerp(grad(p[AA], x, y), grad(p[BA], x - 1, y), u),
           lerp(grad(p[AB], x, y - 1), grad(p[BB], x - 1, y - 1), u), v);

  return res;
}
void generate_world(float camX, float camY) {
  int range = 50;
  for (int x = -range; x < range; x++) {
    for (int z = -range; z < range; z++) {

      float noise = perlin_noise(x * 0.1f, z * 0.1f);
      float height = (noise + 1.0f) * 4.0f; // scale to [0,8]

      for (int y = 0; y < (int)height; y++) {
        cubePositions[cubeCount].x = x;
        cubePositions[cubeCount].y = y;
        cubePositions[cubeCount].z = z;

        cubeCount++;
      }
    }
  }
}

void world_render(mat4 *view, float posX, float posZ) {
  shader_use(&shader);
  glUniformMatrix4fv(viewLoc, 1, GL_FALSE, view->m);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);

  /* Collect visible block positions (frustum/distance culling) */
  static vec3 visiblePositions[MAX_VISIBLE_BLOCKS];
  int visibleCount = 0;
  float maxDistSq = RENDER_DISTANCE * RENDER_DISTANCE;

  for (int i = 0; i < cubeCount && visibleCount < MAX_VISIBLE_BLOCKS; i++) {
    float dx = cubePositions[i].x - posX;
    float dz = cubePositions[i].z - posZ;
    if (dx * dx + dz * dz > maxDistSq)
      continue;

    visiblePositions[visibleCount++] = cubePositions[i];
  }

  if (visibleCount == 0)
    return;

  glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
  glBufferSubData(GL_ARRAY_BUFFER, 0, visibleCount * sizeof(vec3),
                  visiblePositions);

  mesh_draw_instanced(&square, visibleCount);
}
