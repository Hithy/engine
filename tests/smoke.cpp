#include "ecs/python_ecs.h"

#include <Python.h>
#include <PxPhysicsAPI.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <stb_image.h>
#include <iostream>

int main() {
  physx::PxDefaultAllocator allocator;
  physx::PxDefaultErrorCallback errors;
  auto* foundation = PxCreateFoundation(PX_PHYSICS_VERSION, allocator, errors);
  if (!foundation) {
    std::cerr << "PhysX initialization failed\n";
    return 1;
  }
  foundation->release();

  Assimp::Importer importer;
  auto* scene = importer.ReadFile("resource/models/ball/ball.obj", 0);
  if (!scene || !scene->HasMeshes()) {
    std::cerr << "Cannot load ball.obj: " << importer.GetErrorString() << '\n';
    return 1;
  }

  int width, height, channels;
  auto* pixels = stbi_load("resource/images/pbr/gold/albedo.png", &width, &height, &channels, 0);
  if (!pixels) {
    std::cerr << "Cannot decode albedo.png: " << stbi_failure_reason() << '\n';
    return 1;
  }
  stbi_image_free(pixels);

  ECS::InitPython();
  int result = PyRun_SimpleString(
      "import _engine, _math, script_main\n"
      "assert _engine.test_add(2, 3) == 5\n"
      "assert _math.GenRotation([0., 1., 0.], 0.) == [0., 0., 0., 1.]\n"
      "with open('shader/common.vert', 'rb') as shader:\n"
      "    assert shader.read(1)\n");
  return Py_FinalizeEx() == 0 && result == 0 ? 0 : 1;
}
