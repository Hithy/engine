#include "python_ecs.h"
#include "pybind/pybind.h"

#include "ecs/entity_base.h"
#include "ecs/world.h"
#include "ecs/scene.h"
#include "ecs/component_camera.h"
#include "ecs/component_model.h"
#include "ecs/component_trans.h"
#include "ecs/component_base.h"
#include "ecs/component_light.h"
#include "ecs/component_physics.h"

#include "ecs/system_camera.h"
#include "ecs/system_input.h"
#include "ecs/system_model.h"
#include "ecs/system_syncrender.h"
#include "ecs/system_scene.h"

#include "ecs/pyfunc.h"
#include "ecs/pymath.h"

#include <Python.h>
#include <vector>

namespace ECS {

static void InitInterpreter() {
  PyConfig config;
  PyConfig_InitIsolatedConfig(&config);
  auto check = [&config](PyStatus status) {
    if (PyStatus_Exception(status)) {
      PyConfig_Clear(&config);
      Py_ExitStatusException(status);
    }
  };

  // Scripts, shaders and models all resolve from the project directory.
  check(PyConfig_SetString(&config, &config.home, L"3rd/python"));
  config.module_search_paths_set = 1;
  for (auto path : {L"3rd/python/Lib", L"script", L"3rd/python/Lib/site-packages"}) {
    check(PyWideStringList_Append(&config.module_search_paths, path));
  }
  check(Py_InitializeFromConfig(&config));
  PyConfig_Clear(&config);
}

int cxx_test_add(short a, int b) {
  return a + b;
}

int cxx_test_sub_two(int a, int b, int c) {
  return a - b - c;
}

void print_list(const std::vector<int>& hello) {
  std::cout << "engine print list: ";
  for (int i = 0; i < hello.size(); i++) {
    std::cout << hello[i] << " ";
  }
  std::cout << "\n";
}

std::vector<uint64_t> get_scene_entities(Scene& scn) {
  return scn.GetEntityIds();
}

static World& GetWorldObj() {
  return World::GetInstance();
}

BIND_FUNC_DEFINE(cxx_test_add)
BIND_FUNC_DEFINE(cxx_test_sub_two)
BIND_FUNC_DEFINE(GetWorldObj)
BIND_FUNC_DEFINE(print_list)
BIND_FUNC_DEFINE(get_scene_entities)

static PyMethodDef my_methods[] = {
  {"test_add", BIND_FUNC_NAME(cxx_test_add), METH_VARARGS, NULL},
  {"test_sub2", BIND_FUNC_NAME(cxx_test_sub_two), METH_VARARGS, NULL},
  {"get_world", BIND_FUNC_NAME(GetWorldObj), METH_NOARGS, NULL},
  {"print_list", BIND_FUNC_NAME(print_list), METH_VARARGS, NULL},
  {"get_scene_entities", BIND_FUNC_NAME(get_scene_entities), METH_VARARGS, NULL},
  {nullptr, 0, 0, 0}
};

void InitPython() {
  InitInterpreter();

  auto new_module = PyImport_AddModule("_engine");
  PyModule_AddFunctions(new_module, my_methods);
  PyModule_AddType(new_module, Entity::GetPyType());
  PyModule_AddType(new_module, Scene::GetPyType());
  PyModule_AddType(new_module, World::GetPyType());
  PyModule_AddType(new_module, System::GetPyType());
  PyModule_AddType(new_module, Component::GetPyType());

  PyModule_AddType(new_module, ComponentModel::GetPyType());
  PyModule_AddType(new_module, ComponentTransform::GetPyType());
  PyModule_AddType(new_module, ComponentCamera::GetPyType());
  PyModule_AddType(new_module, ComponentLight::GetPyType());
  PyModule_AddType(new_module, ComponentPhysics::GetPyType());

  PyModule_AddType(new_module, SystemCamera::GetPyType());
  PyModule_AddType(new_module, SystemModel::GetPyType());
  PyModule_AddType(new_module, SystemSyncRender::GetPyType());
  PyModule_AddType(new_module, SystemInput::GetPyType());

  ECS::InitFuncModule(new_module);

  auto math_module = PyImport_AddModule("_math");
  ECS::InitMathModule(math_module);
}

void InitPythonPost() {
  PyRun_SimpleString(
    "import script_main\n"
    "script_main.__start__()\n"
  );
}

void TickPython()
{
  PyRun_SimpleString(
    "import script_main\n"
    "script_main.tick()\n"
  );
}

}
